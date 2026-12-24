# Orientation Predicate (Qt 6.8.3, C++17)

A minimal Qt Widgets application that calculates the orientation of three
2D points `A`, `B`, and `P` using an exact arbitrary-precision determinant and
compares the result with a calculation using `double`.

## Build in Qt Creator (WSL)

1. Extract the archive inside the WSL Linux filesystem.
2. In Qt Creator, choose **File -> Open File or Project**.
3. Open `CMakeLists.txt` from this folder.
4. Select the kit that uses **Qt 6.8.3 (gcc_64)** and **GCC 14**.
5. Configure the project and press **Run**.

The project uses Qt Widgets and the C++ standard library only. It does not
require Boost or an external big-number library.

## What the program calculates

The exact orientation is the sign of the determinant

```text
(Bx - Ax) * (Py - Ay) - (By - Ay) * (Px - Ax)
```

- Positive: `P` is to the left of directed line `A -> B` (counterclockwise).
- Negative: `P` is to the right (clockwise).
- Zero: the three points are collinear.

`BigInt` is implemented in this project. It stores a sign and base-10^9
limbs, and implements signed addition, subtraction, and multiplication.
There is no fixed 64-bit or 70-digit limit; the practical limit is available
memory and time.

Coordinates may be signed integers or finite decimal numbers. Decimal inputs
are converted exactly to integers with a shared power-of-ten scale before the
determinant is evaluated. For example, `1.000...0001` is not rounded during
the exact calculation.

## Demonstration that double can be wrong

The application starts with this example already filled in:

```text
A = (0, 0)
B = (10000000000000000, 10000000000000000)
P = (10000000000000001, 10000000000000000)
```

The exact determinant is `-10000000000000000`, so the turn is clockwise.
`double` rounds `10000000000000001` to `10000000000000000`, calculates a zero
determinant, and incorrectly reports collinear. Edit the fields and press
**Calculate** to test other coordinates.

## 70-digit test

Let `N` be `1` followed by 69 zeroes (70 digits), then enter:

```text
A = (0, 0)
B = (N, N)
P = (N + 1, N)
```

The exact determinant is `-N`. The `double` calculation loses the final `+1`
and reports the points as collinear.

## Input safety

A coordinate may contain an optional sign and digits, with at most one `.` or
`,` decimal separator. Empty input, malformed numbers, and unsupported
characters are reported in the window; they do not terminate the application.
