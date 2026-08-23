#include "codebot/CodeEditor.h"

#include <sstream>

namespace codebot {

void CodeEditor::writeCode(const std::string& source) {
    source_ = source;
}

void CodeEditor::modifyCode(int lineNumber, const std::string& replacement) {
    std::vector<std::string> current = lines();
    if (lineNumber < 0 || lineNumber >= static_cast<int>(current.size())) {
        return;  // TODO: surface an error to the caller instead of ignoring
    }
    current[lineNumber] = replacement;

    std::ostringstream rebuilt;
    for (std::size_t i = 0; i < current.size(); ++i) {
        rebuilt << current[i];
        if (i + 1 < current.size()) rebuilt << '\n';
    }
    source_ = rebuilt.str();
}

std::vector<std::string> CodeEditor::lines() const {
    std::vector<std::string> out;
    std::istringstream stream(source_);
    std::string line;
    while (std::getline(stream, line)) out.push_back(line);
    return out;
}

std::vector<std::string> CodeEditor::getProgrammingConstructs() const {
    // TODO: replace this keyword scan with a real tokenizer / parser.
    static const std::vector<std::string> keywords = {
        "if", "else", "while", "for", "return", "break", "continue"
    };

    std::vector<std::string> found;
    for (const std::string& keyword : keywords) {
        if (source_.find(keyword) != std::string::npos) found.push_back(keyword);
    }
    return found;
}

}  // namespace codebot
