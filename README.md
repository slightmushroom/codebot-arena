# CodeBot Arena

**See Your Code Think.**

A cognitive-visualisation coding platform. Most learning tools show you what your
code *produced*; CodeBot Arena shows you what your code *decided* — the reasoning
behind every step, replayable and inspectable.

## The idea

A learner writes a small bot program. The simulation engine executes it one tick at
a time. For each tick, a **Thinking Layer** records the reason the bot acted the way
it did, the replay system stores the state, and a feedback engine analyses the whole
run for logical mistakes. The result is a step-by-step narration of the program's
decision-making rather than a single output value.

## Modules

The module layout mirrors the class diagram from the design document:

| Module | Responsibility |
|---|---|
| `CodeEditor` | Holds the learner's source and reports the constructs in it |
| `SimulationEngine` | Executes the program tick-by-tick, drives the arena |
| `ThinkingEngine` | Generates the reasoning attached to each step |
| `ReplaySystem` | Stores the trace, supports step-by-step playback and variable diffs |
| `MistakeDetectionEngine` | Detects infinite loops, inefficient paths, bad conditions |
| `FeedbackEngine` | Turns detected mistakes into actionable suggestions |
| `StrategyComparisonMode` | Runs the learner's algorithm against a reference side-by-side |

`ExecutionStep` (in `Types.h`) is the atomic unit that flows between all of them:
the simulation engine produces it, the thinking engine annotates it, the replay
system stores it, the feedback engine analyses it.

## Layout

```
include/codebot/    Public headers, one per module
src/                Implementations + main.cpp entry point
tests/              Dependency-free test harness
docs/               Design documents and diagrams
examples/           Sample bot programs
scripts/            Build and dev helpers
```

## Building

With CMake:

```bash
cmake -S . -B build
cmake --build build
./build/codebot_arena
ctest --test-dir build
```

Without CMake (plain Make + g++):

```bash
make        # build
make run    # build and run
make test   # build and run the tests
```

Requires a C++17 compiler.

## Status

Scaffold stage. Every module has a working interface and a naive implementation so
the whole pipeline runs end-to-end, but the internals are placeholders — search the
source for `TODO:` to find them.

The largest open piece is real code execution. Today `translateLogicToAction()`
does keyword matching on each line; the real version needs a tokenizer and
interpreter so that loops, conditions and variables actually execute. Once that
lands, the thinking layer can derive its reasons from evaluated conditions instead
of from action types.

## Roadmap

- [ ] Tokenizer and interpreter for the bot language
- [ ] Real condition evaluation in `ThinkingEngine::applyRuleBasedLogic()`
- [ ] Arena grid with obstacles, items and enemies
- [ ] Shortest-path baseline so inefficiency detection is meaningful
- [ ] Trace diffing in `StrategyComparisonMode`
- [ ] AI behaviour modes (aggressive / defensive / random)
- [ ] Ghost mode and heatmap analysis
- [ ] Challenge generator

## Documentation

- [`docs/architecture.md`](docs/architecture.md) — module responsibilities and data flow
- [`docs/requirements.md`](docs/requirements.md) — functional and non-functional requirements
- [`docs/software-engineering-report.pdf`](docs/software-engineering-report.pdf) — full design document with diagrams

## Licence

MIT. See [LICENSE](LICENSE).
