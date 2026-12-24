# PolygonOperationsQt

A small Qt Widgets application for Boolean operations on two arbitrary polygon figures.
It is configured for the same environment as the previous project: Qt 6.8.3, GCC 14,
C++17, CMake and Ninja (the CMake project uses the Qt 6 Widgets module).

## Interface

The window contains one drawing area and five buttons:

- `close contour` — finish the contour currently being drawn.
- `second figure` — finish figure A and start entering figure B.
- `A ∩ B` — intersection.
- `A ∪ B` — union.
- `A \\ B` — A minus B.

## Drawing polygons and holes

1. Left-click to add vertices of the outer contour of figure A.
2. Press `close contour` after the contour is complete.
3. To add a hole, click its vertices inside the existing figure and press `close contour` again.
   Further contours are handled the same way. The fill rule is even-odd: a contour nested
   inside a filled region cuts a hole; a contour nested inside a hole creates a filled island.
4. Press `second figure` and draw figure B in the same way, including any holes.
5. Press one of the three Boolean-operation buttons.

Every vertex is draggable. After an operation has been selected, moving any vertex or adding
vertices to figure B updates the result while keeping the A and B fills visible. The result
is drawn with a brighter yellow fill. The program operates on the entered contours directly;
it does not compute convex hulls.

Each contour should have at least three vertices. A contour is automatically closed for the
fill when it has three or more points; `close contour` tells the application that the next
click starts a new contour (for example, a hole).

## Build

Open `CMakeLists.txt` in Qt Creator and select the existing Qt 6.8.3 / GCC 14 kit.
Then configure and build the CMake project.
