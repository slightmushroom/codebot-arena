# Architecture

## Data flow

```
User code
   -> CodeEditor          (source, constructs)
   -> SimulationEngine    (executes tick-by-tick, emits ExecutionStep)
   -> ThinkingEngine      (annotates each step with a reason)
   -> ReplaySystem        (stores the trace)
   -> FeedbackEngine      (analyses the trace)
   -> Output              (visuals, thinking log, suggestions)
```

## The ExecutionStep contract

Everything in the system passes around `ExecutionStep`:

```cpp
struct ExecutionStep {
    int         index;
    std::string position;
    Action      action;
    std::string reason;                              // set by ThinkingEngine
    std::map<std::string, std::string> variables;
};
```

Keeping this one struct as the shared currency is what makes the modules
swappable. The replay system does not need to know how the simulation engine
works; it only needs a sequence of steps. The feedback engine analyses the same
sequence after the fact.

## Ownership

`SimulationEngine` holds references to `ThinkingEngine` and `ReplaySystem` rather
than owning them, so the caller controls their lifetime and can substitute test
doubles. `FeedbackEngine` owns its `MistakeDetectionEngine` because that
relationship is genuinely internal.

## Processes (from the DFD)

- **Level 0** — the system is a single black box: code in, visuals and feedback out.
- **Level 1** — five functional modules: code execution, simulation, thinking,
  replay, feedback, backed by four stores (user projects, challenge data,
  execution logs, usage analytics).

The data stores are not implemented yet. When they are, they belong behind a
storage interface so that the in-memory implementation used by tests and the
persistent one used in production are interchangeable.

## Actors

- **Learner / User** — writes code, runs simulations, reviews replays.
- **Educator / Instructor** — generates challenges, sets up coding battles.
- **Administrator** — supplies challenge data, optimal solutions and AI rules;
  consumes usage analytics and mistake trends.

Only the learner path exists in code today.
