#pragma once
#include "GameCore/Exports/Player.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Functions.hpp"
#include "GameCore/Exports/PlayerCities.hpp"
#include "GameCore/Player/CultureAccess.inl"
#include "GameCore/Exports/PlayerCulture.hpp"
#include "GameCore/Player/InstanceEditDiplomacy.inl"
#include "GameCore/Exports/PlayerDiplomacy.hpp"
#include "GameCore/Exports/PlayerDistricts.hpp"
#include "auto/GameCore/Player/Instance.inl"
#include "GameCore/Exports/PlayerGreatPeoplePoints.hpp"
#include "GameCore/Exports/PlayerInfluence.hpp"
#include "GameCore/Exports/InfluenceMap.hpp"
#include "GameCore/Player/InstanceEditReligion.inl"
#include "GameCore/Exports/PlayerReligion.hpp"
#include "GameCore/Exports/PlayerTechs.hpp"
#include "GameCore/Exports/PlayerTrade.hpp"
#include "GameCore/Player/InstanceEditTreasury.inl"
#include "GameCore/Exports/PlayerTreasury.hpp"
#include "GameCore/Exports/PlayerUnits.hpp"
#include "GameCore/Player/ReligionAccess.inl"
#include "GameCore/Player/TreasuryAccess.inl"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Cache/Lua/IPlayer.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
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
#include "GameCore/Exports/Context.hpp"
namespace GameCore::Exports {
inline void Player::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline Player::~Player() {
    if (m_pkPlayer && GameCore::Context::Globals::GetEngineUtility())
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
}
}
namespace GameCore::Exports {
inline unsigned int Player::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
