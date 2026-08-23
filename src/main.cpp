#include <iostream>

#include "codebot/CodeEditor.h"
#include "codebot/FeedbackEngine.h"
#include "codebot/ReplaySystem.h"
#include "codebot/SimulationEngine.h"
#include "codebot/ThinkingEngine.h"
#include "codebot/User.h"

int main() {
    using namespace codebot;

    User user("u001", "Student");
    std::cout << "CodeBot Arena - See Your Code Think\n";
    std::cout << "Session for: " << user.name() << "\n\n";

    CodeEditor editor;
    editor.writeCode(
        "move forward\n"
        "move forward\n"
        "turn right\n"
        "collect item\n"
        "wait\n");

    ThinkingEngine thinking(BehaviorMode::Defensive);
    ReplaySystem   replay;
    SimulationEngine simulation(thinking, replay);

    std::cout << "Running simulation:\n";
    ExecutionTrace trace = simulation.executeStepByStep(editor);

    std::cout << "\nVariable changes:\n";
    for (std::size_t i = 0; i < replay.size(); ++i) {
        std::cout << "  [" << i << "] " << replay.displayVariableChanges(i) << '\n';
    }

    FeedbackEngine feedback;
    std::cout << "\nFeedback:\n" << feedback.summarise(trace);

    return 0;
}
