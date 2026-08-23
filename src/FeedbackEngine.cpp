#include "codebot/FeedbackEngine.h"

#include <sstream>

namespace codebot {

std::vector<Mistake> FeedbackEngine::detectLogicalErrors(const ExecutionTrace& trace) const {
    return detector_.analyse(trace);
}

std::vector<std::string> FeedbackEngine::provideIntelligentSuggestions(
        const ExecutionTrace& trace) const {
    std::vector<std::string> suggestions;
    for (const Mistake& mistake : detector_.analyse(trace)) {
        switch (mistake.type) {
            case MistakeType::InfiniteLoop:
                suggestions.push_back("Add or correct the exit condition on your loop.");
                break;
            case MistakeType::InefficientPath:
                suggestions.push_back("Check whether an earlier turn shortens the route.");
                break;
            case MistakeType::IncorrectCondition:
                suggestions.push_back("Review the branch conditions - one never matched.");
                break;
            default:
                break;
        }
    }
    if (suggestions.empty()) suggestions.push_back("No issues detected. Nice run.");
    return suggestions;
}

std::string FeedbackEngine::summarise(const ExecutionTrace& trace) const {
    std::ostringstream out;
    out << "Steps executed: " << trace.size() << '\n';
    for (const std::string& suggestion : provideIntelligentSuggestions(trace)) {
        out << "  - " << suggestion << '\n';
    }
    return out.str();
}

}  // namespace codebot
