// Minimal dependency-free test harness. Swap in GoogleTest or Catch2
// later if the project needs fixtures and better reporting.

#include <iostream>
#include <string>

#include "codebot/CodeEditor.h"
#include "codebot/FeedbackEngine.h"
#include "codebot/ReplaySystem.h"
#include "codebot/SimulationEngine.h"
#include "codebot/ThinkingEngine.h"

namespace {

int failures = 0;

void check(bool condition, const std::string& label) {
    if (condition) {
        std::cout << "  PASS  " << label << '\n';
    } else {
        std::cout << "  FAIL  " << label << '\n';
        ++failures;
    }
}

void testCodeEditorSplitsLines() {
    codebot::CodeEditor editor;
    editor.writeCode("move forward\nturn right");
    check(editor.lines().size() == 2, "CodeEditor splits source into lines");
}

void testEditorDetectsConstructs() {
    codebot::CodeEditor editor;
    editor.writeCode("if enemy_near\n  attack\nelse\n  move forward");
    check(!editor.getProgrammingConstructs().empty(),
          "CodeEditor detects programming constructs");
}

void testSimulationProducesTrace() {
    codebot::CodeEditor editor;
    editor.writeCode("move forward\nmove forward\ncollect item");

    codebot::ThinkingEngine   thinking;
    codebot::ReplaySystem     replay;
    codebot::SimulationEngine simulation(thinking, replay);

    codebot::ExecutionTrace trace = simulation.executeStepByStep(editor);
    check(trace.size() == 3, "SimulationEngine produces one step per instruction");
    check(!trace.front().reason.empty(), "ThinkingEngine attaches a reason to each step");
}

void testReplayTracksVariableChanges() {
    codebot::CodeEditor editor;
    editor.writeCode("move forward\nmove forward");

    codebot::ThinkingEngine   thinking;
    codebot::ReplaySystem     replay;
    codebot::SimulationEngine simulation(thinking, replay);
    simulation.executeStepByStep(editor);

    check(replay.displayVariableChanges(0) == "(initial state)",
          "ReplaySystem marks the first step as the initial state");
    check(replay.displayVariableChanges(1).find("x") != std::string::npos,
          "ReplaySystem reports variable changes between steps");
    check(replay.playBackStepByStep(99) == nullptr,
          "ReplaySystem returns nullptr for an out-of-range step");
}

void testFeedbackOnCleanRun() {
    codebot::CodeEditor editor;
    editor.writeCode("move forward\ncollect item");

    codebot::ThinkingEngine   thinking;
    codebot::ReplaySystem     replay;
    codebot::SimulationEngine simulation(thinking, replay);
    codebot::ExecutionTrace trace = simulation.executeStepByStep(editor);

    codebot::FeedbackEngine feedback;
    check(feedback.detectLogicalErrors(trace).empty(),
          "FeedbackEngine reports no errors on a clean run");
}

}  // namespace

int main() {
    std::cout << "Running CodeBot Arena tests\n";
    testCodeEditorSplitsLines();
    testEditorDetectsConstructs();
    testSimulationProducesTrace();
    testReplayTracksVariableChanges();
    testFeedbackOnCleanRun();

    std::cout << (failures == 0 ? "\nAll tests passed.\n"
                                : "\n" + std::to_string(failures) + " test(s) failed.\n");
    return failures == 0 ? 0 : 1;
}
