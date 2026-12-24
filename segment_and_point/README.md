# Segment and Point (Qt Widgets)

A small Qt Widgets project with a custom `DrawWidget` canvas.

## Features

- Left-click on empty canvas to create points in order: `A`, `B`, then `P`.
- The segment `AB` is drawn as soon as both `A` and `B` exist.
- All created points can be dragged with the left mouse button.
- The segment is redrawn automatically when `A` or `B` moves.
- The cursor changes to an open hand when it is over a point and to a closed hand while dragging.
- Supports Qt 5 and Qt 6 mouse-position APIs.

This version implements point creation, drawing, and dragging. It does not yet calculate the `-1 / 0 / 1` position of `P` relative to segment `AB`.

## Build in Qt Creator

1. Open this folder in Qt Creator using **File → Open File or Project...** and select `CMakeLists.txt`.
2. Select a Desktop kit with Qt Widgets (Qt 5 or Qt 6).
3. Let Qt Creator configure CMake.
4. Build and run `segment_and_point`.

## Usage

1. Click once on the canvas to create `A`.
2. Click again to create `B`; the segment `AB` appears.
3. Click a third time to create `P`.
4. Drag any point by holding the left mouse button over it and moving the mouse.

Clicking empty space after all three points have been created does nothing.
