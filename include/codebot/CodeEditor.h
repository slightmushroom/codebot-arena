#pragma once

#include <string>
#include <vector>

namespace codebot {

// Holds the learner's source text and exposes the constructs found in it.
class CodeEditor {
public:
    void writeCode(const std::string& source);
    void modifyCode(int lineNumber, const std::string& replacement);

    // Returns the language constructs detected in the current source
    // (if, else, while, for, ...). The SimulationEngine uses these to
    // decide what to execute.
    std::vector<std::string> getProgrammingConstructs() const;

    const std::string& source() const { return source_; }
    std::vector<std::string> lines() const;
    bool empty() const { return source_.empty(); }

private:
    std::string source_;
};

}  // namespace codebot
