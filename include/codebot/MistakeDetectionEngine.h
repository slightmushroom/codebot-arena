#pragma once

#include <string>
#include <vector>

#include "codebot/Types.h"

namespace codebot {

enum class MistakeType {
    InfiniteLoop,
    InefficientPath,
    IncorrectCondition,
    ConditionEvaluatedTooLate,
    None
};

std::string toString(MistakeType type);

struct Mistake {
    MistakeType type = MistakeType::None;
    int         stepIndex = -1;
    std::string description;
};

// Runs the detection checks listed under "Identify Mistakes Instantly"
// in the use-case diagram.
class MistakeDetectionEngine {
public:
    std::vector<Mistake> analyse(const ExecutionTrace& trace) const;

    bool detectInfiniteLoop(const ExecutionTrace& trace) const;
    bool detectInefficientPath(const ExecutionTrace& trace) const;
    bool checkIncorrectConditions(const ExecutionTrace& trace) const;
};

}  // namespace codebot
