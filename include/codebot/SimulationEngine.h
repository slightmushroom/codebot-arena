#pragma once

#include <string>

#include "codebot/CodeEditor.h"
#include "codebot/ReplaySystem.h"
#include "codebot/ThinkingEngine.h"
#include "codebot/Types.h"

namespace codebot {

// Executes the learner's code one tick at a time, asks the ThinkingEngine
// for the reasoning behind each tick, and pushes the result into the
// ReplaySystem.
class SimulationEngine {
public:
    SimulationEngine(ThinkingEngine& thinking, ReplaySystem& replay);

    // Runs the whole program and returns the resulting trace.
    ExecutionTrace executeStepByStep(const CodeEditor& editor);

    // Converts one source line into a bot action.
    Action translateLogicToAction(const std::string& line) const;

    // Renders the current state to the console (stand-in for the
    // visual arena in the desktop build).
    void runInVisualEnvironment(const ExecutionStep& step) const;

    void setMaxSteps(int maxSteps) { maxSteps_ = maxSteps; }

private:
    ThinkingEngine& thinking_;
    ReplaySystem&   replay_;
    int             maxSteps_ = 500;   // guards against runaway loops
};

}  // namespace codebot
