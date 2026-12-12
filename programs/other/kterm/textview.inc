; Copyright (C) KolibriOS team 2025-2026. All rights reserved.
; Distributed under terms of the GNU General Public License
;
; GNU GENERAL PUBLIC LICENSE
; Version 2, June 1991

BUF_SIZE = 4096
FRM_WIDTH = 1
MARGIN = 1
TV_FLAG_AUTOSCROLL = 1
TV_FLAG_SELECTABLE = 2
TV_NO_LINE = -1

struct  TEXT_VIEW
        left        dd ?
        top         dd ?
        width       dd ?
        height      dd ?

        bg_color     dd ?
        fg_color     dd ?
        text_color   dd ?
        hover_color  dd ?
        select_color dd ?

        buf_data    dd ?
        buf_size    dd ?
        data_size   dd ?

        total_lines dd ?
        curr_line   dd ?
        max_length  dd ? ; length of the longest string

        rows        dd ?
        cols        dd ?

        flags         dd ?
        hover_line    dd ? ; index of the hovered line, or TV_NO_LINE
        sel_line      dd ? ; index of the selected line, or TV_NO_LINE
        mb_state      dd ? ; mouse button state
ends

proc text_view_init stdcall, text_view:dword, flags:dword
        mov     ecx, [text_view]
        xor     eax, eax
        mov     [ecx + TEXT_VIEW.buf_data], eax
        mov     [ecx + TEXT_VIEW.buf_size], eax
        mov     [ecx + TEXT_VIEW.data_size], eax
        mov     [ecx + TEXT_VIEW.total_lines], eax
        mov     [ecx + TEXT_VIEW.curr_line], eax
        mov     [ecx + TEXT_VIEW.max_length], eax
        mov     [ecx + TEXT_VIEW.mb_state], eax
        mov     eax, [flags]
        mov     [ecx + TEXT_VIEW.flags], eax
        mov     eax, TV_NO_LINE
        mov     [ecx + TEXT_VIEW.hover_line], eax
        mov     [ecx + TEXT_VIEW.sel_line], eax
        ret
endp

proc text_view_draw stdcall uses ebx esi edi, text_view:dword
        mov     esi, [text_view]
        call    tv.draw_frame_and_bg
        call    tv.calc_rows_and_cols

        mov     eax, [esi + TEXT_VIEW.curr_line]
        mov     ebx, [esi + TEXT_VIEW.total_lines]
        sub     ebx, eax
        cmp     ebx, [esi + TEXT_VIEW.rows]
        jbe     @f
        mov     ebx, [esi + TEXT_VIEW.rows]
    @@:
        mov     edi, [esi + TEXT_VIEW.buf_data]
        call    tv.goto_curr_line
        mov     ecx, ebx ; ecx = count lines
        xor     eax, eax ; eax = index from 0

    .draw_lines:
        cmp     eax, ecx
        jae     .draw_lines_end
        push    eax ecx
        call    tv.draw_row
        ; move edi pointer to the next string
        add     edi, eax
        inc     edi
        pop     ecx eax
        inc     eax ; next line num
        jmp     .draw_lines
    .draw_lines_end:
        ret
endp

proc text_view_append_line stdcall uses ebx esi edi, text_view:dword, \
                           string:dword
        mov     esi, [string]
        call    strlen
        inc     eax ; include \0
        mov     esi, [text_view]
        mov     edi, eax
        add     eax, [esi + TEXT_VIEW.data_size]
        cmp     eax, [esi + TEXT_VIEW.buf_size]
        jbe     .noalloc

        and     eax, not (BUF_SIZE - 1)
        add     eax, BUF_SIZE
        mov     ecx, eax
        mov     edx, [esi + TEXT_VIEW.buf_data]
        mcall   SF_SYS_MISC, SSF_MEM_REALLOC
        test    eax, eax
        jz      .exit

        mov     [esi + TEXT_VIEW.buf_data], eax
        mov     [esi + TEXT_VIEW.buf_size], ecx
    .noalloc:
        inc     [esi + TEXT_VIEW.total_lines]
        mov     eax, edi
        cmp     eax, [esi + TEXT_VIEW.max_length]
        jbe     .short

        mov     [esi + TEXT_VIEW.max_length], eax
    .short:
        mov     ecx, edi
        mov     edi, [esi + TEXT_VIEW.buf_data]
        add     edi, [esi + TEXT_VIEW.data_size]
        add     [esi + TEXT_VIEW.data_size], ecx
        push    esi
        mov     esi, [string]
        cld
        rep     movsb
        pop     esi
        mov     eax, [esi + TEXT_VIEW.flags]
        test    eax, TV_FLAG_AUTOSCROLL
        jz      .exit
        mov     eax, [esi + TEXT_VIEW.total_lines]
        sub     eax, [esi + TEXT_VIEW.rows]
        jl      .exit
        mov     [esi + TEXT_VIEW.curr_line], eax
    .exit:
        ret
endp

proc text_view_clear stdcall uses ebx, text_view:dword
        mov     edx, [text_view]
        mov     ecx, [edx + TEXT_VIEW.buf_data]
        test    ecx, ecx
        jz      @f
        mcall   SF_SYS_MISC, SSF_MEM_FREE
    @@:
        xor     eax, eax
        mov     [edx + TEXT_VIEW.buf_data], eax
        mov     [edx + TEXT_VIEW.buf_size], eax
        mov     [edx + TEXT_VIEW.data_size], eax
        mov     [edx + TEXT_VIEW.total_lines], eax
        mov     [edx + TEXT_VIEW.curr_line], eax
        mov     [edx + TEXT_VIEW.max_length], eax
        mov     eax, TV_NO_LINE
        mov     [edx + TEXT_VIEW.hover_line], eax
        mov     [edx + TEXT_VIEW.sel_line], eax
        ret
endp

proc text_view_deinit stdcall uses ebx, text_view:dword
        mov     edx, [text_view]
        mov     ecx, [edx + TEXT_VIEW.buf_data]
        test    ecx, ecx
        jz      @f
        mcall   SF_SYS_MISC, SSF_MEM_FREE
    @@:
        ret
endp

proc tv.draw_frame_and_bg
; esi = text_view
        mov     ebx, [esi + TEXT_VIEW.left]
        shl     ebx, 16
        add     ebx, [esi + TEXT_VIEW.width]
        mov     ecx, [esi + TEXT_VIEW.top]
        shl     ecx, 16
        add     ecx, [esi + TEXT_VIEW.height]
        mov     edx, [esi + TEXT_VIEW.fg_color]
        call    tv.draw_frame
        add     ebx, 1 shl 16
        sub     ebx, 2
        add     ecx, 1 shl 16
        sub     ecx, 2
        mov     edx, [esi + TEXT_VIEW.bg_color]
        mcall   SF_DRAW_RECT
        ret
endp

proc tv.calc_rows_and_cols
; esi = text_view
        mov     eax, [esi + TEXT_VIEW.width]
        sub     eax, (FRM_WIDTH + MARGIN) * 2
        shr     eax, 3 ; assume that font width is 8 px
        mov     [esi + TEXT_VIEW.cols], eax
        xor     edx, edx
        mov     eax, [esi + TEXT_VIEW.height]
        sub     eax, MARGIN * 2
        mov     ebx, FONT_HEIGHT + MARGIN
        div     ebx
        mov     [esi + TEXT_VIEW.rows], eax
        ret
endp

proc tv.draw_row uses ebx esi
; eax = on-screen row index
; esi = text_view
; edi = pointer to the line's text
; return: eax = length of the string drawn
        imul    ebx, eax, FONT_HEIGHT + MARGIN
        add     ebx, [esi + TEXT_VIEW.top]
        add     ebx, MARGIN + FRM_WIDTH
        ; ebx = row's inner top Y (unshifted)

        mov     edx, eax
        add     edx, [esi + TEXT_VIEW.curr_line]
        ; edx = absolute line index
        mov     eax, [esi + TEXT_VIEW.flags]
        test    eax, TV_FLAG_SELECTABLE
        jz      .normal
        cmp     edx, [esi + TEXT_VIEW.sel_line]
        je      .sel
        cmp     edx, [esi + TEXT_VIEW.hover_line]
        je      .hover
    .normal:
        mov     edx, [esi + TEXT_VIEW.bg_color]
        jmp     .fill
    .sel:
        mov     edx, [esi + TEXT_VIEW.select_color]
        jmp     .fill
    .hover:
        mov     edx, [esi + TEXT_VIEW.hover_color]
    .fill:
        push    ebx
        mov     ecx, ebx
        shl     ecx, 16
        add     ecx, FONT_HEIGHT + MARGIN
        mov     ebx, [esi + TEXT_VIEW.left]
        add     ebx, FRM_WIDTH
        shl     ebx, 16
        add     ebx, [esi + TEXT_VIEW.width]
        sub     ebx, FRM_WIDTH * 2
        mcall   SF_DRAW_RECT
        pop     ebx

        mov     eax, [esi + TEXT_VIEW.left]
        add     eax, MARGIN + FRM_WIDTH
        shl     eax, 16
        add     ebx, eax

        mov     ecx, 0x10000000
        or      ecx, [esi + TEXT_VIEW.text_color]
        push    esi
        mov     esi, edi
        call    strlen
        pop     esi
        push    eax
        cmp     eax, [esi + TEXT_VIEW.cols]
        jbe     .len_ok
        mov     eax, [esi + TEXT_VIEW.cols]
    .len_ok:
        mov     esi, eax
        mov     edx, edi
        mcall   SF_DRAW_TEXT
        pop     eax
        ret
endp

proc tv.redraw_line
; esi = text_view
; eax = absolute line index to redraw
        sub     eax, [esi + TEXT_VIEW.curr_line]
        jl      .exit
        cmp     eax, [esi + TEXT_VIEW.rows]
        jae     .exit

        push    eax
        add     eax, [esi + TEXT_VIEW.curr_line]
        mov     edi, [esi + TEXT_VIEW.buf_data]
        call    tv.goto_curr_line ; edi = pointer to the line's text
        pop     eax

        call    tv.draw_row
    .exit:
        ret
endp

proc text_view_mouse stdcall uses ebx esi edi, text_view:dword
; return: eax = 1 if a line was just selected, else 0
        mov     esi, [text_view]
        xor     ebx, ebx
        test    [esi + TEXT_VIEW.flags], TV_FLAG_SELECTABLE
        jz      .done

        push    ebx
        mcall   SF_MOUSE_GET, SSF_WINDOW_POSITION
        pop     ebx
        mov     ecx, eax
        shr     ecx, 16     ; x
        and     eax, 0xffff ; y

        mov     edx, [esi + TEXT_VIEW.left]
        add     edx, FRM_WIDTH + MARGIN
        cmp     ecx, edx
        jb      .outside
        mov     edx, [esi + TEXT_VIEW.left]
        add     edx, [esi + TEXT_VIEW.width]
        sub     edx, FRM_WIDTH + MARGIN
        cmp     ecx, edx
        jae     .outside

        mov     edx, [esi + TEXT_VIEW.top]
        add     edx, MARGIN + FRM_WIDTH
        cmp     eax, edx
        jb      .outside
        sub     eax, edx
        xor     edx, edx
        mov     ecx, FONT_HEIGHT + MARGIN
        div     ecx ; eax = on-screen row index

        cmp     eax, [esi + TEXT_VIEW.rows]
        jae     .outside
        add     eax, [esi + TEXT_VIEW.curr_line]
        cmp     eax, [esi + TEXT_VIEW.total_lines]
        jae     .outside

        cmp     eax, [esi + TEXT_VIEW.hover_line]
        je      .same_hover

        push    eax ; eax = newly hovered line
        mov     edx, [esi + TEXT_VIEW.hover_line]
        mov     [esi + TEXT_VIEW.hover_line], eax
        cmp     edx, TV_NO_LINE
        je      @f
        mov     eax, edx
        call    tv.redraw_line
    @@:
        pop     eax
        call    tv.redraw_line
        mov     eax, [esi + TEXT_VIEW.hover_line]

    .same_hover:
        push    eax ebx
        mcall   SF_MOUSE_GET, SSF_BUTTON
        and     eax, 1
        cmp     eax, [esi + TEXT_VIEW.mb_state]
        mov     [esi + TEXT_VIEW.mb_state], eax
        pop     ebx edx
        je      .done
        test    eax, eax
        jz      .done
        cmp     edx, [esi + TEXT_VIEW.sel_line]
        je      .done

        push    edx ; edx = newly selected line
        mov     eax, [esi + TEXT_VIEW.sel_line]
        mov     [esi + TEXT_VIEW.sel_line], edx
        cmp     eax, TV_NO_LINE
        je      @f
        call    tv.redraw_line
    @@:
        pop     eax
        call    tv.redraw_line
        mov     ebx, 1
        jmp     .done

    .outside:
        cmp     [esi + TEXT_VIEW.hover_line], TV_NO_LINE
        je      .done
        mov     eax, [esi + TEXT_VIEW.hover_line]
        mov     [esi + TEXT_VIEW.hover_line], TV_NO_LINE
        call    tv.redraw_line

    .done:
        mov     eax, ebx
        ret
endp

proc tv.goto_curr_line uses ebx esi
; eax = curr line index
; edi = buf
        mov     ebx, eax
        xor     ecx, ecx
        mov     esi, edi
        cld
    .scan:
        cmp     ecx, ebx
        je      .exit
        lodsb
        test    al, al
        jnz     .scan
        inc     ecx
        jmp     .scan
    .exit:
        mov     eax, ebx
        mov     edi, esi
        ret
endp

proc tv.draw_frame
; ebx = left << 16 + width
; ecx = top << 16 + height
; edx = color
        push    ebx ecx
        mov     eax, ebx
        shr     eax, 16
        add     ebx, eax
        dec     ebx
        mov     eax, ecx
        shr     eax, 16
        add     ecx, eax
        dec     ecx
        push    ecx
        push    ecx
        mov     eax, ecx
        shr     eax, 16
        mov     cx, ax
        mcall   SF_DRAW_LINE
        pop     ecx
        mov     eax, ecx
        shl     ecx, 16
        mov     cx, ax
        mcall   SF_DRAW_LINE
        pop     ecx
        push    ebx
        mov     eax, ebx
        shr     eax, 16
        mov     bx, ax
        mcall   SF_DRAW_LINE
        pop     ebx
        mov     eax, ebx
        shl     ebx, 16
        mov     bx, ax
        mcall   SF_DRAW_LINE
        pop     ecx ebx
        ret
endp
