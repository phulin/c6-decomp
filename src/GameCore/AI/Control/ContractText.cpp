#include "AutoVariableString.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "au/GameCore/AI/Control/ContractText.cpp.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x2018560
AutoVariableString Handle::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("Player %i, Contract %i", m_player, m_id);
    return text;
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x201d260
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::Handle & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2d55ee0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::ControlPriority & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2018dc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::Contract::ContractProgress & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}
