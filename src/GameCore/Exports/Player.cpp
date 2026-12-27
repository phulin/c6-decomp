#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Exports/Player.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Interfaces/IInfluenceMap1.hpp"
#include "GameCore/Interfaces/IPlayerCities1.hpp"
#include "GameCore/Interfaces/IPlayerCulture1.hpp"
#include "GameCore/Interfaces/IPlayerDiplomacy1.hpp"
#include "GameCore/Interfaces/IPlayerDistricts1.hpp"
#include "GameCore/Interfaces/IPlayerGreatPeoplePoints1.hpp"
#include "GameCore/Interfaces/IPlayerInfluence1.hpp"
#include "GameCore/Interfaces/IPlayerReligion1.hpp"
#include "GameCore/Interfaces/IPlayerTechs1.hpp"
#include "GameCore/Interfaces/IPlayerTrade1.hpp"
#include "GameCore/Interfaces/IPlayerTreasury1.hpp"
#include "GameCore/Interfaces/IPlayerUnits1.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Reflection/Constants1.hpp"
#include "GameCore/Player/Reflection/Variants1.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Exports/Player.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c2e0
Player::Player(GameCore::Player::Instance * player)
    : m_pkPlayer(player), m_pkCachePlayer(nullptr), m_uiRefCount(1) {
    if (m_pkPlayer && GameCore::Context::Globals::GetEngineUtility())
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
}

// Linux XP2 RVA 0x2c8c380
Player::~Player() {
    if (m_pkPlayer && GameCore::Context::Globals::GetEngineUtility())
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
}

// Linux XP2 RVA 0x2c8c340
Player::Player(const GameCore::Cache::Player::Instance * player)
    : m_pkPlayer(nullptr), m_pkCachePlayer(player), m_uiRefCount(1) {}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8c5c0
GameCore::PlayerTypes Player::GetID() const {
    return m_pkPlayer ? m_pkPlayer->GetID() : m_pkCachePlayer->GetID();
}

} // namespace GameCore::Exports
