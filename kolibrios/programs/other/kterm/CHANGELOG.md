# Changelog

## [Unreleased]

### Fixed
- Getting system colors for a textview

## [0.3.0] - 2026-08-12

### Added
- Button and popup menu to select serial ports in settings dialog

## [0.2.2] - 2026-06-07

### Fixed
- Use ICONS18 via @reshare instead of obsolete hardcoded file
- Improve grammar in some error strings

## [0.2.1] - 2026-06-06

### Fixed
- Change include paths to match new monorepo structure
- Remove duplicate proc text_view_deinit
- Set escape_chars length before calling it

## [0.2.0] - 2025-05-25

### Added
- Option to append LF or CRLF when sending data
- Option to configure data bits

### Fixed
- Properly handle port disconnection

### Changed
- Check serial driver version at startup
- Increase UI margins for better appearance with wide-border skins
- Use system `icons16` instead of embedded icons

## [0.1.1] - 2025-05-12

### Fixed
- Prevent window resize below minimum size
- Don't send message timestamps

## [0.1.0] - 2025-05-11

- First release
