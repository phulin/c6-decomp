#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDiplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerDistricts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerInfluence.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTrade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerTreasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IInfluenceMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCulture.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDistricts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerInfluence.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerReligion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTechs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTrade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTreasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerUnits.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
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
