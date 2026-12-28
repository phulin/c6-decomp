#pragma once
#include "GameCore/Game/SecretSociety.hpp"
#include "AutoVariable/ToString.inl"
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
namespace GameCore::Game {
inline SecretSociety::SecretSociety(GameCore::SecretSocietyTypes eSociety)
    : m_eType(eSociety), m_iLevel(0), m_iTurnFounded(-1) {
    m_kLocationFounded.SetInvalid();
    m_vMemberPlayers.clear();
    m_vAwarePlayers.clear();
}
}
namespace GameCore::Game {
inline SecretSociety::SecretSociety()
    : m_eType(static_cast<GameCore::SecretSocietyTypes>(-1)), m_iLevel(0), m_iTurnFounded(-1) {
    m_kLocationFounded.SetInvalid();
    m_vMemberPlayers.clear();
    m_vAwarePlayers.clear();
}
}
