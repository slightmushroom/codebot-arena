#pragma once

#include <cstddef>
#include <string>

#include "codebot/Types.h"

namespace codebot {

// Stores every execution step so the run can be replayed step-by-step.
class ReplaySystem {
public:
    void storeExecutionStep(const ExecutionStep& step);
    void clear();

    // Returns the step at `index`, or nullptr if out of range.
    const ExecutionStep* playBackStepByStep(std::size_t index) const;

    // Renders the variables that changed between two consecutive steps.
    std::string displayVariableChanges(std::size_t index) const;

    const ExecutionTrace& trace() const { return trace_; }
    std::size_t size() const { return trace_.size(); }

private:
    ExecutionTrace trace_;
};

}  // namespace codebot
