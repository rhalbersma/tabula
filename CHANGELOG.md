# Changelog

Each release of tabula, newest first. A version is a tag `vX.Y.Z` matching `project(VERSION)` in
[CMakeLists.txt](CMakeLists.txt); an entry is written from the pull requests merged since the previous tag, grouped
by what a user of the library meets. The numbers are this repository's pull requests.

## Unreleased

### Game layer

- A `node` is built as `node(state, action, parent, step_cost)`, in the order and types of its members and its
  accessors `state()`, `action()`, `parent()`, `ply()` and `path_cost()`; the root is the default, with no action and a
  null parent.
- `node::depth()` is `ply()`, the plies from the root, as chess engines count them; a depth is what remains
  to search, as `perft` takes it.
- `node::history()` is the node and its ancestors, newest first, down to the root: a sized, common, borrowed forward
  view through `history_view` and `history_iterator`, which steps to the parent. `solution()` takes the actions of
  all but the root and reverses them.

## 0.4.0 (2026-12-17)

A game layer that names what a game engine provides, and the bitboard renamed after xstd-bits' containers.

### Game layer

- A game layer, in `<tabula/game/...>` and on the standard library alone. The concepts `state` and `action` ask for a
  regular type strongly ordered by `<=>`, and a state for whose turn it is; `transition` for `generate`, `size`, `empty` and
  `apply`, with `transition_traits` naming its state and action types; and `game` for its `transition()`, `initial()`,
  `is_terminal` and `utility`. `node` and `expand` build search trees, and `perft` and `divide` count them (#94).

### Bitboards

- **Breaking:** the bitboard is `bit_board`, after xstd-bits' `bit_` containers. The type is `tabula::bit_board<E>` and
  its concept `bit_board_type`, in `<tabula/bit_board.hpp>`; the CMake target is `tabula::bit_board`, and the option
  that builds it `TABULA_BIT_BOARD` (#93).

### Project

- `tabula::bit_board` needs xstd-bits 0.2.0, and fetches it at its v0.2.0 tag. The consumption check installs xstd-ints
  and xstd-misc at their v0.4.0 and v0.3.0 tags, which xstd-bits 0.2.0 requires (#93).

## 0.3.0 (2026-12-16)

Movement named in fairy chess's verbs, a hop beside the step and the slide, and fixtures for the classic board games
beyond the chequered ones.

### Bitboards

- `fill` is renamed `slide`, after the movement it computes; it is still an occluded fill (#91).
- `hop_from<D>(over, onto)` and `hop_over<D>(over, onto)` give the squares a hop along `D` starts from and the squares
  it passes over: one step onto a member of `over` and a second onto a member of `onto`. What the sets hold, and whether
  a square hopped over is captured, is the game's to say (#91).

### Labels

- `labels::othello`, `to_othello` and `from_othello` name squares as Othello does, a lowercase column from the left and
  a row from the top, as in `c4`; `<tabula/labels.hpp>` exports them and `std::formatter` takes `o` (#90).

### Test fixtures

- Morris boards, among them the Sesotho morabaraba, alquerque, xiangqi, janggi and Stratego's 10x8 travel board (#89).
- Othello, and Connect Four with John Tromp's Fhourstones bitboard as `embedded_7x7` (#90).
- The shogi fixture counts from the top right and the Battleship fixture from the top left, the corners they name
  first (#90).

### Project

- Apple Clang runs on the weekly canary and by hand, and is not a required check (#89).

## 0.2.0 (2026-12-11)

Embeddings read in the board's frame, and an optional bitboard over xstd-bits. The representation layer is designed in
[doc/representations.md](doc/representations.md).

### Embeddings

- An embedding records its `orientation` and keeps the board's own by default; `least(board, padded)` picks the
  orientation with the fewest bits. Directions, ranks and squares stay in the board's frame whatever the orientation.
- `E[sq]` gives a played square's index and `E[i]` the square at an index, both unchecked; `at` throws
  `std::out_of_range`, and `contains` is total. Holes and padding have coordinates but are not squares.
- `tabula::index<E>` is a strong index, explicit from `std::size_t` and from `square` and back.
- `step<D, N>` moves a square or an index `N` steps along compass direction `D`.
- `symmetries(board)` lists the dihedral elements that map the board onto itself.
- `index(board, sq)` is renamed `ordinal(board, sq)`.
- The checkers and Italian embeddings differ, as each keeps its own orientation.

### Bitboards

- `tabula::bitboard`, an optional target that `TABULA_BITBOARD` turns on, stores squares as an xstd-bits fixed set
  indexed by the embedding: one block up to 64 bits, an array of 64-bit words beyond.
- `step<D, N>` on a bitboard is one shift, masked only where the padding cannot absorb the wrap; `fill`, `ray`,
  `nearest` and `farthest` build on it.
- `squares<E>()`, `squares<E>(rect)`, `rank<E>` and `file<E>` give a board's squares, a zone, a rank and a file.

### Project

- The bitboard target fetches xstd-bits at its v0.1.1 tag, and the consumption check xstd-ints and xstd-misc at their
  v0.2.4 and v0.2.2 tags (#87).
- `tabula::bitboard` needs no Boost: xstd-bits 0.1.1 holds a fixed set without Boost.Container, so the vcpkg manifest
  drops its `bitboard` feature (#87).
- A weekly report reads back how the canary's run ended, in one issue labelled `canary` kept open while any of its
  legs fails (#87).
- CI runs on rhalbersma/cpp-ci v0.18.0 (#87).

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
