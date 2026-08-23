#include "codebot/MistakeDetectionEngine.h"

#include <map>

namespace codebot {

std::string toString(MistakeType type) {
    switch (type) {
        case MistakeType::InfiniteLoop:              return "Infinite loop";
        case MistakeType::InefficientPath:           return "Inefficient path";
        case MistakeType::IncorrectCondition:        return "Incorrect condition";
        case MistakeType::ConditionEvaluatedTooLate: return "Condition evaluated too late";
        default:                                     return "None";
    }
}

bool MistakeDetectionEngine::detectInfiniteLoop(const ExecutionTrace& trace) const {
    // Heuristic: the same position repeating many times suggests the bot
    // is stuck. TODO: track loop entry/exit properly.
    std::map<std::string, int> visits;
    for (const ExecutionStep& step : trace) {
        if (++visits[step.position] > 10) return true;
    }
    return false;
}

bool MistakeDetectionEngine::detectInefficientPath(const ExecutionTrace& trace) const {
    // TODO: compare against a shortest-path baseline for the challenge.
    return trace.size() > 100;
}

bool MistakeDetectionEngine::checkIncorrectConditions(const ExecutionTrace& trace) const {
    // TODO: flag branches whose guard never evaluated true.
    for (const ExecutionStep& step : trace) {
        if (step.action.type == ActionType::Unknown) return true;
    }
    return false;
}

std::vector<Mistake> MistakeDetectionEngine::analyse(const ExecutionTrace& trace) const {
    std::vector<Mistake> mistakes;

    if (detectInfiniteLoop(trace)) {
        mistakes.push_back({MistakeType::InfiniteLoop, -1,
                            "The bot revisited the same position repeatedly."});
    }
    if (detectInefficientPath(trace)) {
        mistakes.push_back({MistakeType::InefficientPath, -1,
                            "The run took more steps than expected."});
    }
    if (checkIncorrectConditions(trace)) {
        mistakes.push_back({MistakeType::IncorrectCondition, -1,
                            "At least one instruction could not be interpreted."});
    }
    return mistakes;
}

}  // namespace codebot
