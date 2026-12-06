# Changelog

## v1.6.0

New features:

- Add `toolTipMatchesTheme` property (default `true`): tooltips now follow the Qlementine theme. Apps can go back to the previous behavior by setting it to `false`.
- Add `LoadingRing` widget, a modern alternative to `LoadingSpinner` that supports both indeterminate and determinate progress.
- Add `NavigationSidebar` control, a vertical version of `NavigationBar`.
- Add `NavigationView` control, a combination of `NavigationSidebar` and `QStackedWidget` for page management, providing easy navigation and view layout.
- Add `PillButton` control for softer buttons.
- Add `GroupBox` control with a `description` parameter.
- Add `RankingControl` widget, a row of stars to rank something with optional half steps.
- Add `PageDots` widget, a row of dots showing the current page among a number of pages.
- Add `IconSelector` widget, a `PopoverButton` that opens a searchable grid of SVG icons (the 16px qlementine-icons by default) and stores the selected icon as its resource path.
- Add `TextRole::Subtitle`, the regular font and size with the dimmed color of `TextRole::Caption`.
- Add `EmptyState` widget, a placeholder for when there is no content, with an icon, a title, a description and optional child widgets such as buttons.
- Add `Sheet` widget, a modal dialog without title bar that looks like a `Popover` and dims and blurs its parent window, with a title, a content widget and primary, secondary and close buttons. `Sheet::showMessage()` shows a message in a sheet, like `QMessageBox`.
- Add `FlowLayout`, a layout that wraps its items to the next row when the width is exceeded.
- Add `TitleBar` widget, a themed title bar that is part of the window content. It draws the minimize, maximize, close and menu caption buttons when the platform doesn't provide them, and hosts an optional content widget (menu bar, search field, etc.).
- Add `TitleBar::setHitTestVisible()` to choose which child widgets are interactive and which can drag the window. Display-only widgets and plain containers are draggable by default. `QTabBar`, `QMenuBar`, `QToolBar`, `NavigationBar` and `SegmentedControl` are draggable only in their empty space.
- Add `UnifiedWindow` widget, a top-level window whose content extends into the title bar area. It owns a `TitleBar` and a central widget, set with `setCentralWidget()`.
- Add optional Qt DBus support on Linux, used to read the window button layout. It degrades gracefully when absent.
- Add `LegacyDark` theme, the less-blue focus theme from previous versions.
- Add `QlementineStyle::setThemeJsonString()` and `Theme::fromJsonString()` to apply a theme from a JSON string.
- Add `Theme::withAccentColor()`, which derives the primary, alternative, foreground and focus colors from a single accent color.
- Add `ThemeManager::useSystemAccentColor`, an opt-in that overrides the current theme's primary colors with the system accent color (`QPalette::Accent`).
- Add `ThemeManager::systemColorSchemeChanged` signal and `ThemeManager::systemColorScheme()` to let applications watch for system theme changes.
- Add `titleBarForegroundColor`, `titleBarBorderColor`, `titleBarHeight` and `iconBoldness` to `Theme`, with values in the light and dark themes and entries in the theme editor.
- Add a `boldness` parameter to the icon loading functions in `IconUtils`.
- Add support for West, East and South tabs.
- Add support for triangular tab styles.
- Add support for Qt6's `QStyleOptionTab::Moving`.
- Add support for vertical `QSlider` and `QProgressBar`.
- Add support for `QSlider`'s inverted appearance.
- Add `QCalendarWidget` styling, including the calendar popup of `QDateEdit` and `QDateTimeEdit`.
- Improve blur and drop shadow algorithms.
- Improve `QGroupBox` and buttons contrast.

Bugfixes:

- Fix `Popover` background and border colors not following theme changes. They now default to the theme's menu background and border colors.
- Fix `Popover` printing a warning on every animation frame on Wayland, which doesn't support window opacity: the opacity animation is disabled there.
- Fix `Popover` drop shadow having a hard edge on macOS: it is now drawn by Qlementine on every platform, instead of by the system.
- Fix `NotificationBadge` not rendering correctly in a toolbar.
- Fix a crash in `LineEditButtonEventFilter` when switching from Qlementine to a non-Qlementine style.
- Fix a crash when switching from Qlementine to a non-Qlementine style while a combo box popup's delegate outlived the style.
- Fix unpolishing a widget not restoring its original styles.
- Fix `QFocusFrame` around a `QSlider` being clipped at the start and end.
- Fix a crash when a widget with a `QFocusFrame` leaves its parent window and is shown fullscreen.
- Fix `QPushButton` text disappearing when the button is narrower than its ideal width: padding now shrinks first so the text stays visible.
- Fix `QComboBox` popup width.
- Fix `ColorEditor`'s `QLineEdit` width.

## v1.5.2

Bugfixes:

- Fix potential crash with `QFocusFrame` when reparenting a widget (by @tlambert03).

## v1.5.1

Bugfixes:

- Fix tooltip foreground color.

## v1.5.0

New features:

- Add support for `QListView::IconMode` (by @gjaegy).
- Add Qt style plugin (by @BLumia).
- Add support for static and shared library (by @kangie).
- Add `widgetStatus` property support: allows to color icons based on the widget's status (warning, error, ...) (by @tlambert03).

Bugfixes:

- Fix event filters added multiple times to the same widget (#165 by @gjaegy).
- Fix `QComboBox` maximum height based on available screen space (by @tlambert03).
- Fix black rectangles when using QFocusFrame on Windows (#139 by @gjaegy).
- Fix ThemeManager constructor and style getter (#148 by @tlambert03).
- Fix missing `TextHideMnemonic` flag to `drawComplexControl` for `CC_GroupBox` (#147 by @tlambert03).
- Fix `Expander::setExpanded` with no content (#145 by @tlambert03).

## v1.4.2

- Set menu item flash count to 1 like macOS.
- Don't exceed the screen height when expanding a tree view.

## v1.4.1

Bugfixes:

- Fix `QCommandLinkbutton` icon size.
- Fix typo in docs (#124).
- Handle correctly right-to-left in `LineEditButtonEventFilter`.

## v1.4.0

New features:

- Add tristate mode to `Switch` (#93).

Bugfixes:

- Fix antialiased carret in text fields. It is now always aligned to pixel grid (by @anydream).
- Fix memory leak for the `FlashActionHelper` (by @thierryba).
- Fix `QTabBar` scroll buttons enabled state (by @christophe-thiery-fw).

## v1.3.0

New features:

- Add `NotificationBadge` widget (#109).
- Switch to Ninja as the default CMake generator on macOS instead of Xcode.
- Replace `emit` by `Q_EMIT`for better compatibility.

Bugfixes:

- Fix `Popover`'s drop shadow and position pixel ratios on high-DPI screens.
- Fix returned `QAction` by `QMenu::exec` (by @thierryba).
- Fix missing border positions for `QToolBar` (by Иванов Павел Геннадьевич).
- Fix loss `Popover` binding on multiscreen (by @polamedev).
- Fix loop animation restart when it is stopped (by @polamedev).

## v1.2.2

- Fix installing includes with double-slashes

## v1.2.1

- Fix the drop shadows: they now use correctly the device pixel ratio.
- Delay even more the creation of `QFocusFrame`.
- Add methods to customize `AboutDialog`.

## v1.2.0

The lib is now used by two more apps: Solarus Launcher and Solarus Editor!

- Fix tab bar scroll buttons enabled state.
- Improve Popover widget.
- Fix Font not found "InterDisplay" (#96).
- Fix Warning about negative minimum sizes (0,-1) (#98).
- Add missing widgets in docs (#95).
- Fix QLineEdit position in editable QComboBox (#63).
- Make clang-analyzer happy.
- Fix LoadingSpinner when not visible.
- QSplitter: don't draw too large lines in splitters
- Add support for QLineEdit without borders.
- Add new Qt6 PixelMetric sizes.
- Fix flat QPushButton background color.
- Improve QTableView/QTreeView headers aesthetics.
- Fix QToolButton icon size: it now uses the set size.
- Fix forwarding the AutoIconColor property to QMenu's child menus.
- Customize QPlainTextEdit's standard context menu icons.
- Fix compressed QCheckBox in QFormLayout.
- Fix huge fonts on Windows.

## v1.1.2

- Fix compilation on Windows.

## v1.1.1

- Fix click on website link in `AboutDialog`.

## v1.1.0

- Add `LoadingSpinner` widget (#27).
- Add `AboutDialog` widget (#90).
- Showcase app uses Qlementine Icons 1.7.0.

## v1.0.3

- Git tagging issue.

## v1.0.2

- Fix relative path in CMake.
- Update Inter fonts to v4.1.

## v1.0.1

- The lib can now be installed properly!
- Lots of bugfixes not necessarily listed as issues on Github.
- Fix treeview QComboBox highlight visual glitch (#72).
- Fix Sonarcube warnings (#70).
- Fix misaligned and cut-off text in context QMenu (#71).
- Fix QComboBox popup thats stays too small when items are added (#75).
- Fix memory leak of FlashActionHelper (#83).
- Fix unscrollable QComboBox when a lot of items (#76).
- Fix popup QMenu QAction triggered when the menu appears (#77).
- Obsolete resources removed: abandonned CSD files, and Windows Inter fonts(#82).

Thanks to @christophe-thiery-fw, @nlogozzo, @thierryba and @Pieter-Dewachter.

## v1.0.0

- Initial release. Enjoy!
