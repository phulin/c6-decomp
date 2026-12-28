#include "AutoVariable/ToString.inl"
#include "GameCore/Game/SecretSociety.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Game/SecretSociety.cpp.h"

namespace GameCore::Game {







} // namespace GameCore::Game

// Linux XP2 RVA 0x2dce460
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::SecretSociety & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game {

AutoVariableString SecretSociety::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_iLevel = %i, m_iTurnFounded = %d, m_kLocationFounded = (%d,%d)",
        m_eType, m_iLevel, m_iTurnFounded, m_kLocationFounded.x, m_kLocationFounded.y);
    text += ", m_vMemberPlayers = ";
    AutoVariable::toStringVec(text, m_vMemberPlayers);
    text += ", m_vAwarePlayers = ";
    AutoVariable::toStringVec(text, m_vAwarePlayers);
    return text;
}

} // namespace GameCore::Game
