#include "GameCore/City/Commands/BaseHandler.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x28198c0
BaseHandler::BaseHandler() = default;

// Linux XP2 RVA 0x2705d00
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

// XP2 pending 0x2819470
void BaseHandler::DeleteAbstract() {
    /* XP2 assembly
    0x2819470: ud2
    */
    xp2::unimplemented(0x2819470);
}

} // namespace GameCore::City::Commands
