# Requirements

## Functional

| ID | Requirement | Status |
|---|---|---|
| FR-1 | The system shall allow users to write and modify code | Partial — `CodeEditor` |
| FR-2 | The system shall simulate bot behaviour step-by-step | Partial — `SimulationEngine` |
| FR-3 | The system shall display the decision-making process | Partial — `ThinkingEngine` |
| FR-4 | The system shall provide replay functionality | Partial — `ReplaySystem` |
| FR-5 | The system shall generate feedback on errors and performance | Partial — `FeedbackEngine` |
| FR-6 | The system shall compare user strategies against optimal solutions | Stub — `StrategyComparisonMode` |
| FR-7 | The system shall detect infinite loops and inefficient paths | Heuristic only |

"Partial" means the interface exists and the pipeline runs end-to-end, but the
implementation is a placeholder.

## Non-functional

- **Response time** — a simulation run should complete in under 2 seconds.
- **Usability** — the interface should be approachable for programming beginners.
- **Scalability** — the architecture should support many concurrent sessions.
- **Lightweight execution** — the simulation should run without heavy dependencies.

The `maxSteps_` guard in `SimulationEngine` (default 500) is what currently keeps a
runaway program from hanging the process. It is a blunt instrument and should be
replaced with a proper time budget once real execution lands.

## Primary use case: Run Simulation

- **Actor:** User
- **Precondition:** Code has been written
- **Postcondition:** Simulation result displayed

**Main flow**

1. User clicks Run
2. System validates the code
3. Simulation starts
4. Thinking layer activates
5. Output and replay are shown

**Alternate flow** — if validation fails at step 2, feedback is shown and the user
returns to the editor.
