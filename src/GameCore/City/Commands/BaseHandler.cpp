#include "GameCore/City/Commands/BaseHandler.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x28198c0
BaseHandler::BaseHandler() = default;

// Linux XP2 RVA 0x2705d00
// Linux XP2 RVA 0x2819470
BaseHandler::~BaseHandler() = default;

// Linux XP2 RVA 0x2819290
void BaseHandler::Register(Id id) {
    type = id;
}

// Linux XP2 RVA 0x2819460
BaseHandler::Id BaseHandler::GetType() const {
    return type;
}

// Linux XP2 RVA 0x2705d30
BaseHandler::Hash BaseHandler::GetHash() const {
    return hash;
}

} // namespace GameCore::City::Commands
