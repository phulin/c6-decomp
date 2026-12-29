#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.parts/IPlayer.auto.inl"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCities.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerCulture.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiDiplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDistricts.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IAiGrandStrategic.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerGreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerImprovements.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerInfluence.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IInfluenceMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerResources.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerStats.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTechs.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTrade.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerTreasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerUnits.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerWMDs.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_PlayerReference.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279a5a0
void IPlayer::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
    hks_pushnamedcclosure(L, lGetTeam, 0, "lGetTeam", 0);
    lua_setfield(L, t, "GetTeam");
    hks_pushnamedcclosure(L, lGetScore, 0, "lGetScore", 0);
    lua_setfield(L, t, "GetScore");
    hks_pushnamedcclosure(L, lGetCategoryScore, 0, "lGetCategoryScore", 0);
    lua_setfield(L, t, "GetCategoryScore");
    hks_pushnamedcclosure(L, lGetEra, 0, "lGetEra", 0);
    lua_setfield(L, t, "GetEra");
    hks_pushnamedcclosure(L, lIsHuman, 0, "lIsHuman", 0);
    lua_setfield(L, t, "IsHuman");
    hks_pushnamedcclosure(L, lIsAI, 0, "lIsAI", 0);
    lua_setfield(L, t, "IsAI");
    hks_pushnamedcclosure(L, lIsAlive, 0, "lIsAlive", 0);
    lua_setfield(L, t, "IsAlive");
    hks_pushnamedcclosure(L, lIsMajor, 0, "lIsMajor", 0);
    lua_setfield(L, t, "IsMajor");
    hks_pushnamedcclosure(L, lIsMinor, 0, "lIsMinor", 0);
    lua_setfield(L, t, "IsMinor");
    hks_pushnamedcclosure(L, lIsBarbarian, 0, "lIsBarbarian", 0);
    lua_setfield(L, t, "IsBarbarian");
    hks_pushnamedcclosure(L, lWasEverAlive, 0, "lWasEverAlive", 0);
    lua_setfield(L, t, "WasEverAlive");
    hks_pushnamedcclosure(L, lIsTurnActive, 0, "lIsTurnActive", 0);
    lua_setfield(L, t, "IsTurnActive");
    hks_pushnamedcclosure(L, lIsTurnActiveComplete, 0, "lIsTurnActiveComplete", 0);
    lua_setfield(L, t, "IsTurnActiveComplete");
    hks_pushnamedcclosure(L, lCanUnreadyTurn, 0, "lCanUnreadyTurn", 0);
    lua_setfield(L, t, "CanUnreadyTurn");
    hks_pushnamedcclosure(L, lGetTechs, 0, "lGetTechs", 0);
    lua_setfield(L, t, "GetTechs");
    hks_pushnamedcclosure(L, lGetResources, 0, "lGetResources", 0);
    lua_setfield(L, t, "GetResources");
    hks_pushnamedcclosure(L, lGetCulture, 0, "lGetCulture", 0);
    lua_setfield(L, t, "GetCulture");
    hks_pushnamedcclosure(L, lGetDiplomacy, 0, "lGetDiplomacy", 0);
    lua_setfield(L, t, "GetDiplomacy");
    hks_pushnamedcclosure(L, lGetDiplomaticAI, 0, "lGetDiplomaticAI", 0);
    lua_setfield(L, t, "GetDiplomaticAI");
    hks_pushnamedcclosure(L, lGetGrandStrategicAI, 0, "lGetGrandStrategicAI", 0);
    lua_setfield(L, t, "GetGrandStrategicAI");
    hks_pushnamedcclosure(L, lGetReligion, 0, "lGetReligion", 0);
    lua_setfield(L, t, "GetReligion");
    hks_pushnamedcclosure(L, lGetTrade, 0, "lGetTrade", 0);
    lua_setfield(L, t, "GetTrade");
    hks_pushnamedcclosure(L, lGetTreasury, 0, "lGetTreasury", 0);
    lua_setfield(L, t, "GetTreasury");
    hks_pushnamedcclosure(L, lGetCities, 0, "lGetCities", 0);
    lua_setfield(L, t, "GetCities");
    hks_pushnamedcclosure(L, lGetDistricts, 0, "lGetDistricts", 0);
    lua_setfield(L, t, "GetDistricts");
    hks_pushnamedcclosure(L, lGetGreatPeoplePoints, 0, "lGetGreatPeoplePoints", 0);
    lua_setfield(L, t, "GetGreatPeoplePoints");
    hks_pushnamedcclosure(L, lGetInfluence, 0, "lGetInfluence", 0);
    lua_setfield(L, t, "GetInfluence");
    hks_pushnamedcclosure(L, lGetInfluenceMap, 0, "lGetInfluenceMap", 0);
    lua_setfield(L, t, "GetInfluenceMap");
    hks_pushnamedcclosure(L, lGetUnits, 0, "lGetUnits", 0);
    lua_setfield(L, t, "GetUnits");
    hks_pushnamedcclosure(L, lGetWMDs, 0, "lGetWMDs", 0);
    lua_setfield(L, t, "GetWMDs");
    hks_pushnamedcclosure(L, lGetImprovements, 0, "lGetImprovements", 0);
    lua_setfield(L, t, "GetImprovements");
    hks_pushnamedcclosure(L, lGetStats, 0, "lGetStats", 0);
    lua_setfield(L, t, "GetStats");
    hks_pushnamedcclosure(L, lGetAgendaTypes, 0, "lGetAgendaTypes", 0);
    lua_setfield(L, t, "GetAgendaTypes");
    hks_pushnamedcclosure(L, lGetProperty, 0, "lGetProperty", 0);
    lua_setfield(L, t, "GetProperty");
    hks_pushnamedcclosure(L, lGetProperties, 0, "lGetProperties", 0);
    lua_setfield(L, t, "GetProperties");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279acb0
int32 IPlayer::lGetScore(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushinteger(L, (playerInstance ? playerInstance->GetScore() : 0));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279ad30
int32 IPlayer::lGetEra(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushinteger(L, static_cast<int>((playerInstance ? playerInstance->GetEra() : static_cast<GameCore::EraTypes>(-1))));
    return 1;
}

// Linux XP2 RVA 0x279ac80
int32 IPlayer::lGetTeam(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushinteger(L, static_cast<int>((playerInstance ? playerInstance->GetTeam() : static_cast<GameCore::TeamTypes>(-1))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279b520
GameCore::PlayerTypes IPlayer::GetPlayerID(lua_State * L, int iIndex) {
    if (GameCore::Lua::CheckScopedInstanceType(L, iIndex, GetTypeName())) return GetInstance(L, iIndex, true)->m_id;
    if (lua_isnumber(L, iIndex) != 0) return static_cast<GameCore::PlayerTypes>(lua_tointeger(L, iIndex));
    return static_cast<GameCore::PlayerTypes>(-1);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279b450
const GameCore::Cache::Player::Instance * IPlayer::GetPlayerInstance(lua_State * L) {
    const auto* player = GetInstance(L, 1, true);
    if (player) {
        const GameCore::PlayerTypes ePlayer = player->m_id;
        if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer))
            return &GameCore::Cache::Player::Manager::GetInstance().GetPlayer(ePlayer);
    }
    return nullptr;
}

// Linux XP2 RVA 0x279b400
void IPlayer::PushPlayer(lua_State * L, GameCore::PlayerTypes ePlayer) {
    Push(L, &GetPlayerReference(ePlayer));
}

// Linux XP2 RVA 0x279af10
int32 IPlayer::lCanUnreadyTurn(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->CanUnreadyTurn() : false);
    return 1;
}

// Linux XP2 RVA 0x279b2a0
int32 IPlayer::lGetAgendaTypes(lua_State * L) {
    ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1u, 0u> > vector(GetPlayerInstance(L)->GetAgendas());
    lua_createtable(L, vector.size(), 0);
    GameCore::Cache::Player::Manager::GetInstance();
    int i2 = 1;
    for (auto& value : vector) {
        if (value != static_cast<GameCore::AgendaTypes>(-1)) {
            lua_pushinteger(L, static_cast<int>(value));
            lua_rawseti(L, -2, i2);
        }
        i2 = (value != static_cast<GameCore::AgendaTypes>(-1) ? i2 + 1 : i2);
    }
    return 1;
}

// Linux XP2 RVA 0x279ace0
int32 IPlayer::lGetCategoryScore(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushinteger(L, (playerInstance ? playerInstance->GetCategoryScore(lua_tointeger(L, 2)) : 0));
    return 1;
}

// Linux XP2 RVA 0x279ac10
int32 IPlayer::lGetID(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushinteger(L, static_cast<int>((playerInstance ? playerInstance->GetID() : static_cast<GameCore::PlayerTypes>(-1))));
    return 1;
}

// Linux XP2 RVA 0x279b370
int32 IPlayer::lGetProperty(lua_State * L) {
    return GameCore::Lua::Utility::GetProperty(L, 2, GetPlayerInstance(L)->GetProperties());
}

// Linux XP2 RVA 0x279ad90
int32 IPlayer::lIsAI(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->IsAI() : false);
    return 1;
}

// Linux XP2 RVA 0x279adc0
int32 IPlayer::lIsAlive(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->IsAlive() : false);
    return 1;
}

// Linux XP2 RVA 0x279ae50
int32 IPlayer::lIsBarbarian(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->IsBarbarian() : false);
    return 1;
}

// Linux XP2 RVA 0x279ad60
int32 IPlayer::lIsHuman(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->IsHuman() : false);
    return 1;
}

// Linux XP2 RVA 0x279adf0
int32 IPlayer::lIsMajor(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->IsMajor() : false);
    return 1;
}

// Linux XP2 RVA 0x279ae20
int32 IPlayer::lIsMinor(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->IsMinor() : false);
    return 1;
}

// Linux XP2 RVA 0x279aeb0
int32 IPlayer::lIsTurnActive(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->IsTurnActive() : false);
    return 1;
}

// Linux XP2 RVA 0x279aee0
int32 IPlayer::lIsTurnActiveComplete(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->IsTurnActiveComplete() : false);
    return 1;
}

// Linux XP2 RVA 0x279ae80
int32 IPlayer::lWasEverAlive(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->WasEverAlive() : false);
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279b0f0
int32 IPlayer::lGetCities(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerCities::Push(L, const_cast<GameCore::Cache::Player::Cities *>(&playerInstance->GetCities()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279afa0
int32 IPlayer::lGetCulture(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerCulture::Push(L, const_cast<GameCore::Cache::Player::Culture *>(&playerInstance->GetCulture()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279afd0
int32 IPlayer::lGetDiplomacy(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerDiplomacy::Push(L, const_cast<GameCore::Cache::Player::Diplomacy *>(&playerInstance->GetDiplomacy()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b000
int32 IPlayer::lGetDiplomaticAI(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IAiDiplomacy::Push(L, const_cast<GameCore::Cache::AI::Diplomatic *>(&playerInstance->GetDiplomaticAI()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b120
int32 IPlayer::lGetDistricts(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerDistricts::Push(L, const_cast<GameCore::Cache::Player::Districts *>(&playerInstance->GetDistricts()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b030
int32 IPlayer::lGetGrandStrategicAI(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IAiGrandStrategic::Push(L, const_cast<GameCore::Cache::AI::GrandStrategic *>(&playerInstance->GetGrandStrategicAI()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b150
int32 IPlayer::lGetGreatPeoplePoints(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerGreatPeoplePoints::Push(L, const_cast<GameCore::Cache::Player::GreatPeoplePoints *>(&playerInstance->GetGreatPeoplePoints()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b240
int32 IPlayer::lGetImprovements(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerImprovements::Push(L, const_cast<GameCore::Cache::Player::Improvements *>(&playerInstance->GetImprovements()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b180
int32 IPlayer::lGetInfluence(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerInfluence::Push(L, const_cast<GameCore::Cache::Player::Influence *>(&playerInstance->GetInfluence()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b1b0
int32 IPlayer::lGetInfluenceMap(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IInfluenceMap::Push(L, const_cast<GameCore::Cache::AI::InfluenceMap *>(&playerInstance->GetInfluenceMap()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b3a0
int32 IPlayer::lGetProperties(lua_State * L) {
    auto& properties = GetPlayerInstance(L)->GetProperties();
    auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
    scriptSystem->PushDataVariantMap(L, properties, true);
    return 1;
}

// Linux XP2 RVA 0x279b060
int32 IPlayer::lGetReligion(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerReligion::Push(L, const_cast<GameCore::Cache::Player::Religion *>(&playerInstance->GetReligion()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279af70
int32 IPlayer::lGetResources(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerResources::Push(L, const_cast<GameCore::Cache::Player::Resources *>(&playerInstance->GetResources()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b270
int32 IPlayer::lGetStats(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerStats::Push(L, const_cast<GameCore::Cache::Player::Stats *>(&playerInstance->GetStats()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279af40
int32 IPlayer::lGetTechs(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerTechs::Push(L, const_cast<GameCore::Cache::Player::Techs *>(&playerInstance->GetTechs()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b090
int32 IPlayer::lGetTrade(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerTrade::Push(L, const_cast<GameCore::Cache::Player::Trade *>(&playerInstance->GetTrade()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b0c0
int32 IPlayer::lGetTreasury(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerTreasury::Push(L, const_cast<GameCore::Cache::Player::Treasury *>(&playerInstance->GetTreasury()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b1e0
int32 IPlayer::lGetUnits(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerUnits::Push(L, const_cast<GameCore::Cache::Player::Units *>(&playerInstance->GetUnits()));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x279b210
int32 IPlayer::lGetWMDs(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerWMDs::Push(L, const_cast<GameCore::Cache::Player::WMDs *>(&playerInstance->GetWMDs()));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279ac40
int32 IPlayer::lGetComponentID(lua_State * L) {
    ::Lua::Details::Push(L, GetPlayerInstance(L)->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x279a3d0
int IPlayer::pRegister(lua_State * L) {
    lua_getglobal(L, "Players");
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, "Players");
    }
    for (int i = 0; i < 64; ++i) {
        PushPlayer(L, static_cast<GameCore::PlayerTypes>(i));
        lua_rawseti(L, -2, i);
    }
    lua_getglobal(L, "Teams");
    const bool missing = lua_isnil(L, -1);
    lua_pop(L, 1);
    if (missing) {
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, "Teams");
        for (auto* instance : GameCore::Cache::Player::Manager::GetInstance().GetWasEverAlive()) {
            const auto team = instance->GetTeam();
            lua_rawgeti(L, -1, static_cast<int>(team));
            if (lua_isnil(L, -1)) {
                lua_pop(L, 1);
                lua_createtable(L, 0, 0);
                lua_pushvalue(L, -1);
                lua_rawseti(L, -3, static_cast<int>(team));
            }
            lua_pushinteger(L, static_cast<int>(instance->GetID()));
            lua_rawseti(L, -2, lua_objlen(L, -2) + 1);
            lua_pop(L, 1);
        }
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Reconstruction/src/Platform/Memory.hpp"

namespace GameCore::Lua {
inline PlayerReference::PlayerReference(PlayerTypes id) : m_id(id) {}
}

namespace GameCore::Cache::Lua {

void IPlayer::Register(lua_State* L) {
    if (!ms_pkInitializer)
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(), "Cache_Lua_IPlayer.cpp", 79, 51, 0) IPlayer());
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

const Player::Instance* IPlayer::GetPlayerInstance(lua_State* L, int index) {
    const auto player = GetPlayerID(L, index);
    const auto& manager = Player::Manager::GetInstance();
    return manager.IsValid(player) ? &manager.GetPlayer(player) : nullptr;
}

static GameCore::Lua::PlayerReference observer(PlayerTypes::OBSERVER_ID);

GameCore::Lua::PlayerReference& IPlayer::GetPlayerReference(PlayerTypes player) {
    if (player == PlayerTypes::OBSERVER_ID) return observer;
    // Lua keeps a pointer to the live ID slot as players enter and leave the cache.
    const auto* ids = Player::Manager::GetInstance().GetPlayerToID();
    auto& id = const_cast<PlayerTypes&>(ids[static_cast<int>(player)]);
    return reinterpret_cast<GameCore::Lua::PlayerReference&>(id);
}

} // namespace GameCore::Cache::Lua
#endif
