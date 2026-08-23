#include "codebot/ReplaySystem.h"

#include <sstream>

namespace codebot {

void ReplaySystem::storeExecutionStep(const ExecutionStep& step) {
    trace_.push_back(step);
}

void ReplaySystem::clear() {
    trace_.clear();
}

const ExecutionStep* ReplaySystem::playBackStepByStep(std::size_t index) const {
    if (index >= trace_.size()) return nullptr;
    return &trace_[index];
}

std::string ReplaySystem::displayVariableChanges(std::size_t index) const {
    if (index >= trace_.size()) return "";
    if (index == 0) return "(initial state)";

    const auto& previous = trace_[index - 1].variables;
    const auto& current  = trace_[index].variables;

    std::ostringstream out;
    for (const auto& entry : current) {
        auto found = previous.find(entry.first);
        if (found == previous.end()) {
            out << entry.first << " = " << entry.second << " (new)  ";
        } else if (found->second != entry.second) {
            out << entry.first << ": " << found->second << " -> " << entry.second << "  ";
        }
    }

    std::string result = out.str();
    return result.empty() ? "(no change)" : result;
}

}  // namespace codebot
