# Graph Report - c_utils  (2026-12-01)

## Corpus Check
- cluster-only mode — file stats not available

## Summary
- 25 nodes · 37 edges · 5 communities (1 shown, 4 thin omitted)
- Extraction: 92% EXTRACTED · 8% INFERRED · 0% AMBIGUOUS · INFERRED: 3 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `f1777617`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Community 2
- Community 3
- Community 4

## God Nodes (most connected - your core abstractions)
1. `main()` - 4 edges
2. `test1()` - 3 edges
3. `test2()` - 3 edges
4. `stprintf()` - 3 edges
5. `is_string_in_strings_array()` - 2 edges
6. `"000.000: All test cases reside in other .cpp files (empty)"` - 1 edges
7. `"002.001: String array are computed (pass)"` - 1 edges

## Surprising Connections (you probably didn't know these)
- `main()` --calls--> `stprintf()`  [INFERRED]
  main.c → src/string_utils.c
- `main()` --calls--> `test1()`  [INFERRED]
  main.c → src/tst.c
- `main()` --calls--> `test2()`  [INFERRED]
  main.c → src/tst.c

## Import Cycles
- None detected.

## Communities (5 total, 4 thin omitted)

### Community 3 - "Community 3"
Cohesion: 0.60
Nodes (3): main(), test1(), test2()

## Knowledge Gaps
- **4 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `main()` connect `Community 3` to `Community 0`, `Community 4`?**
  _High betweenness centrality (0.224) - this node is a cross-community bridge._
- **Are the 3 inferred relationships involving `main()` (e.g. with `stprintf()` and `test1()`) actually correct?**
  _`main()` has 3 INFERRED edges - model-reasoned connections that need verification._
- **Why does `stprintf()` connect `Community 4` to `Community 1`, `Community 3`?**
  _High betweenness centrality (0.122) - this node is a cross-community bridge._