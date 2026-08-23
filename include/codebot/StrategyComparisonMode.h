#pragma once

#include <string>
#include <vector>

#include "codebot/Types.h"

namespace codebot {

struct ComparisonResult {
    std::size_t              userSteps = 0;
    std::size_t              optimalSteps = 0;
    std::vector<std::string> inefficiencies;
};

// Side-by-side comparison of the learner's algorithm against a reference.
class StrategyComparisonMode {
public:
    ComparisonResult runTwoAlgorithmsSideBySide(const ExecutionTrace& user,
                                                const ExecutionTrace& optimal) const;

    std::vector<std::string> identifyInefficiencies(const ExecutionTrace& user,
                                                    const ExecutionTrace& optimal) const;
};

}  // namespace codebot
