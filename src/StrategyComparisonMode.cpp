#include "codebot/StrategyComparisonMode.h"

namespace codebot {

ComparisonResult StrategyComparisonMode::runTwoAlgorithmsSideBySide(
        const ExecutionTrace& user, const ExecutionTrace& optimal) const {
    ComparisonResult result;
    result.userSteps      = user.size();
    result.optimalSteps   = optimal.size();
    result.inefficiencies = identifyInefficiencies(user, optimal);
    return result;
}

std::vector<std::string> StrategyComparisonMode::identifyInefficiencies(
        const ExecutionTrace& user, const ExecutionTrace& optimal) const {
    std::vector<std::string> issues;
    if (user.size() > optimal.size()) {
        issues.push_back("Your solution used " +
                         std::to_string(user.size() - optimal.size()) +
                         " more steps than the reference.");
    }
    // TODO: diff the two traces step-by-step to pinpoint where they diverge.
    return issues;
}

}  // namespace codebot
