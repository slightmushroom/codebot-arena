#pragma once

#include <map>
#include <string>
#include <vector>

namespace codebot {

// What the bot physically did on a given tick.
enum class ActionType { Move, Turn, Wait, Collect, Attack, Unknown };

std::string toString(ActionType type);

struct Action {
    ActionType  type  = ActionType::Unknown;
    std::string label;                       // e.g. "Moved left"
};

// One tick of execution. This is the atomic unit the whole system
// passes around: the SimulationEngine produces it, the ThinkingEngine
// annotates it with a reason, the ReplaySystem stores it, and the
// FeedbackEngine analyses it.
struct ExecutionStep {
    int         index = 0;
    std::string position;                    // e.g. "(3, 5)"
    Action      action;
    std::string reason;                      // filled in by ThinkingEngine
    std::map<std::string, std::string> variables;
};

using ExecutionTrace = std::vector<ExecutionStep>;

// AI behaviour presets from the class diagram.
enum class BehaviorMode { Aggressive, Defensive, Random };

std::string toString(BehaviorMode mode);

}  // namespace codebot
