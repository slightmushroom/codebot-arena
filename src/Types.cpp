#include "codebot/Types.h"

namespace codebot {

std::string toString(ActionType type) {
    switch (type) {
        case ActionType::Move:    return "Move";
        case ActionType::Turn:    return "Turn";
        case ActionType::Wait:    return "Wait";
        case ActionType::Collect: return "Collect";
        case ActionType::Attack:  return "Attack";
        default:                  return "Unknown";
    }
}

std::string toString(BehaviorMode mode) {
    switch (mode) {
        case BehaviorMode::Aggressive: return "Aggressive";
        case BehaviorMode::Defensive:  return "Defensive";
        case BehaviorMode::Random:     return "Random";
    }
    return "Unknown";
}

}  // namespace codebot
