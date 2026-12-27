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

// Linux XP2 RVA 0x2dcbe30
SecretSociety::SecretSociety()
    : m_eType(static_cast<GameCore::SecretSocietyTypes>(-1)), m_iLevel(0), m_iTurnFounded(-1) {
    m_kLocationFounded.SetInvalid();
    m_vMemberPlayers.clear();
    m_vAwarePlayers.clear();
}





} // namespace GameCore::Game

// Linux XP2 RVA 0x2dce460
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::SecretSociety & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
