#include "codebot/ThinkingEngine.h"

namespace codebot {

ThinkingEngine::ThinkingEngine(BehaviorMode mode) : mode_(mode) {}

std::string ThinkingEngine::generateReasoning(const ExecutionStep& step) const {
    // TODO: derive the reason from the evaluated condition rather than
    // from the action type alone.
    switch (step.action.type) {
        case ActionType::Move:
            return "Path ahead was clear, so the bot advanced.";
        case ActionType::Turn:
            return "Obstacle detected ahead, so the bot changed direction.";
        case ActionType::Wait:
            return "No condition was satisfied this tick, so the bot held position.";
        case ActionType::Collect:
            return "An item was within reach, so the bot picked it up.";
        case ActionType::Attack:
            return "An enemy came into range under " + toString(mode_) + " mode.";
        default:
            return "No reasoning available for this step.";
    }
}

bool ThinkingEngine::applyRuleBasedLogic(const std::string& condition) const {
    // TODO: swap this placeholder for a real condition evaluator.
    return !condition.empty() && condition.find("false") == std::string::npos;
}

std::vector<std::string> ThinkingEngine::identifyObstacles(const std::string& position) const {
    // TODO: query the arena grid instead of returning a fixed list.
    (void)position;
    return {};
}

}  // namespace codebot
