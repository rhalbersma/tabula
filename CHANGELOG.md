# Changelog

Each release of tabula, newest first. A version is a tag `vX.Y.Z` matching `project(VERSION)` in
[CMakeLists.txt](CMakeLists.txt); an entry is written from the pull requests merged since the previous tag, grouped
by what a user of the library meets. The numbers are this repository's pull requests.

## 0.1.0 (2026-12-09)

The first release: board-game geometry as values. A board is a plain struct, such as a 10x10 draughts board or a
Stratego board with its lakes cut out, and its embedding, rays and notation follow from it at compile time.

### Boards

- A board is a value struct per game, with a `region`, the colour it is `played` on, an `origin` and its `labels`; it
  models the `tabula::board` concept (#81, #82, #84).
- A region is an expression of rects, such as `rect(10, 10) - rect("c5", "d6") - rect("g5", "h6")`, evaluated once into
  a bit set over its bounding rect (#81, #84).
- Squares are named in a fixed frame, `{file, rank}` from a1. Algebraic, numeric, shogi and Battleship labels convert
  squares to and from notation, the numbered ones counting from the board's origin (#80, #83, #84).
- `std::formatter` renders a board rank by rank in its own notation or in another (#83).

### Embeddings and rays

- `embedding(board, padded)` places a board in a padded grid. The orientation is chosen over the dihedral group to
  use the fewest bits, so every 8x8 chequer shares one embedding whatever its played colour or numbering corner (#75,
  #84).
- On a chequer, an even padded width is rejected, as only an odd one gives every rank the same strides (#84).
- `rays<E>` holds, for each compass direction and starting square, the embedded bits a slider passes (#77).

### Utilities

- `<tabula/tuple.hpp>`: compile-time constants and algorithms over tuples, among them `transform_to_array` (#74, #76).

### Platforms

GCC 15, 16 and trunk; Clang 22, 23 and trunk, with libstdc++ and with libc++; Apple Clang from Xcode 16.4 and 26.6;
MSVC and clang-cl on Visual Studio 2022, 2026 and 2026 Preview; MinGW 15, 16 and trunk. CI runs on rhalbersma/cpp-ci
v0.17.0 (#84).
