#pragma once

#include <string>
#include <vector>

#include "codebot/Types.h"

namespace codebot {

// Generates the human-readable "why" behind each action.
// This is the Thinking Layer described in section 1.1 of the report.
class ThinkingEngine {
public:
    explicit ThinkingEngine(BehaviorMode mode = BehaviorMode::Defensive);

    // Produces the explanation attached to a step, e.g.
    // "Moved left because an obstacle was detected on the right".
    std::string generateReasoning(const ExecutionStep& step) const;

    // Rule-based if/else evaluation used while stepping through code.
    bool applyRuleBasedLogic(const std::string& condition) const;

    std::vector<std::string> identifyObstacles(const std::string& position) const;

    void setBehaviorMode(BehaviorMode mode) { mode_ = mode; }
    BehaviorMode behaviorMode() const { return mode_; }

private:
    BehaviorMode mode_;
};

}  // namespace codebot
