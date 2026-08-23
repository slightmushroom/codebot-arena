#pragma once

#include <string>
#include <vector>

#include "codebot/MistakeDetectionEngine.h"
#include "codebot/Types.h"

namespace codebot {

// Turns detected mistakes into actionable suggestions for the learner.
class FeedbackEngine {
public:
    std::vector<Mistake>     detectLogicalErrors(const ExecutionTrace& trace) const;
    std::vector<std::string> provideIntelligentSuggestions(const ExecutionTrace& trace) const;

    // Final end-of-run summary shown after "Simulation Complete?" in the
    // activity diagram.
    std::string summarise(const ExecutionTrace& trace) const;

private:
    MistakeDetectionEngine detector_;
};

}  // namespace codebot
