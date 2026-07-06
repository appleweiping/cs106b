# Vendored Stanford C++ Library subset (non-graphical)

The official [Stanford C++ Library](https://github.com/zelenski/stanford-cpp-library)
that CS106B ships with is **Qt-based**: its collection classes, `error()`,
`SimpleTest` harness, and the graphical `GWindow`/console are all wired
through a Qt application. Building that stack on this Windows / MSYS2 GCC
machine is not feasible without a full Qt install and the Qt Creator project
files the course distributes.

Rather than fake anything, this directory contains a **clean-room,
non-graphical re-implementation** of exactly the public surface the CS106B
*algorithmic* solutions depend on:

| Header | Provides |
|---|---|
| `error.h` | `error()`, `ErrorException` |
| `vector.h` | `Vector<T>` |
| `grid.h`, `gridlocation.h` | `Grid<T>`, `GridLocation` |
| `map.h`, `set.h` | `Map<K,V>`, `Set<T>` (sorted iteration) |
| `hashmap.h`, `hashset.h` | `HashMap<K,V>`, `HashSet<T>` |
| `stack.h`, `queue.h` | `Stack<T>`, `Queue<T>` |
| `priorityqueue.h` | `PriorityQueue<T>` (min-PQ, FIFO tie-break) |
| `bits.h` | `Bit` (the 0/1 type used by Huffman coding) |
| `strlib.h` | `toUpperCase`, `stringSplit`, `stringToInteger`, ... |
| `lexicon.h` | `Lexicon` (word + prefix lookup) |
| `simpio.h` | console input helpers |

These are **not** the original Stanford sources — they are independent
implementations backed by the C++ standard library, written to match the
documented behaviour (e.g. `Map`/`Set` iterate in sorted key order like the
real tree-backed containers; `PriorityQueue` is a min-queue with FIFO tie
breaking). They exist so the recursion, backtracking, ADT, hashing, tree,
linked-list and Huffman algorithms can be **compiled and verified for real**
on the console.

### What is *not* here (documented partials)

The graphical pieces of a few assignments — the `GWindow` rendering in
Sierpinski (a3), the Plotter's on-screen `drawLine` (a1), the animated maze
walk and the ASCII/GUI visualisers — require Qt and are **not reproduced**.
For every such assignment the underlying algorithm is implemented and tested
headlessly (e.g. Sierpinski emits the exact list of triangles it would draw;
the Plotter produces the exact line segments). See the top-level `README.md`
"Graphical parts" note and each assignment's comments.

The companion `../simpletest/` directory re-implements the `PROVIDED_TEST` /
`STUDENT_TEST` / `EXPECT_*` / `TIME_OPERATION` macros as a headless console
harness with the same semantics.
