#include "codebot/SimulationEngine.h"

#include <iostream>

namespace codebot {

SimulationEngine::SimulationEngine(ThinkingEngine& thinking, ReplaySystem& replay)
    : thinking_(thinking), replay_(replay) {}

Action SimulationEngine::translateLogicToAction(const std::string& line) const {
    // TODO: replace this string matching with output from a real interpreter.
    if (line.find("move")    != std::string::npos) return {ActionType::Move,    "Moved forward"};
    if (line.find("turn")    != std::string::npos) return {ActionType::Turn,    "Turned"};
    if (line.find("collect") != std::string::npos) return {ActionType::Collect, "Collected item"};
    if (line.find("attack")  != std::string::npos) return {ActionType::Attack,  "Attacked"};
    if (line.find("wait")    != std::string::npos) return {ActionType::Wait,    "Waited"};
    return {ActionType::Unknown, "Unrecognised instruction"};
}

ExecutionTrace SimulationEngine::executeStepByStep(const CodeEditor& editor) {
    replay_.clear();

    int index = 0;
    int x = 0;
    for (const std::string& line : editor.lines()) {
        if (line.empty() || line.rfind("//", 0) == 0) continue;
        if (index >= maxSteps_) break;

        ExecutionStep step;
        step.index    = index;
        step.action   = translateLogicToAction(line);
        if (step.action.type == ActionType::Move) ++x;
        step.position = "(" + std::to_string(x) + ", 0)";
        step.variables["x"]     = std::to_string(x);
        step.variables["steps"] = std::to_string(index + 1);
        step.reason   = thinking_.generateReasoning(step);

        replay_.storeExecutionStep(step);
        runInVisualEnvironment(step);
        ++index;
    }

    return replay_.trace();
}

void SimulationEngine::runInVisualEnvironment(const ExecutionStep& step) const {
    std::cout << "  [" << step.index << "] " << step.position
              << "  " << step.action.label
              << "\n        why: " << step.reason << '\n';
}

}  // namespace codebot
