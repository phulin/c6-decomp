#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerConfiguration.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "CivTech/Libs/Lua/Lua_Types.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd69d0
void IPlayerConfiguration::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x2cd6a90
void IPlayerConfiguration::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCivilizationTypeID, 0, "lGetCivilizationTypeID", 0);
    lua_setfield(L, t, "GetCivilizationTypeID");
    hks_pushnamedcclosure(L, lGetCivilizationTypeName, 0, "lGetCivilizationTypeName", 0);
    lua_setfield(L, t, "GetCivilizationTypeName");
    hks_pushnamedcclosure(L, lGetCivilizationDescription, 0, "lGetCivilizationDescription", 0);
    lua_setfield(L, t, "GetCivilizationDescription");
    hks_pushnamedcclosure(L, lGetCivilizationShortDescription, 0, "lGetCivilizationShortDescription", 0);
    lua_setfield(L, t, "GetCivilizationShortDescription");
    hks_pushnamedcclosure(L, lGetCivilizationLevelTypeID, 0, "lGetCivilizationLevelTypeID", 0);
    lua_setfield(L, t, "GetCivilizationLevelTypeID");
    hks_pushnamedcclosure(L, lGetCivilizationLevelTypeName, 0, "lGetCivilizationLevelTypeName", 0);
    lua_setfield(L, t, "GetCivilizationLevelTypeName");
    hks_pushnamedcclosure(L, lGetLeaderTypeID, 0, "lGetLeaderTypeID", 0);
    lua_setfield(L, t, "GetLeaderTypeID");
    hks_pushnamedcclosure(L, lGetLeaderTypeName, 0, "lGetLeaderTypeName", 0);
    lua_setfield(L, t, "GetLeaderTypeName");
    hks_pushnamedcclosure(L, lGetLeaderName, 0, "lGetLeaderName", 0);
    lua_setfield(L, t, "GetLeaderName");
    hks_pushnamedcclosure(L, lGetNickName, 0, "lGetNickName", 0);
    lua_setfield(L, t, "GetNickName");
    hks_pushnamedcclosure(L, lGetSlotName, 0, "lGetSlotName", 0);
    lua_setfield(L, t, "GetSlotName");
    hks_pushnamedcclosure(L, lGetPlayerName, 0, "lGetPlayerName", 0);
    lua_setfield(L, t, "GetPlayerName");
    hks_pushnamedcclosure(L, lGetHandicapTypeID, 0, "lGetHandicapTypeID", 0);
    lua_setfield(L, t, "GetHandicapTypeID");
    hks_pushnamedcclosure(L, lGetColor, 0, "lGetColor", 0);
    lua_setfield(L, t, "GetColor");
    hks_pushnamedcclosure(L, lGetSlotStatus, 0, "lGetSlotStatus", 0);
    lua_setfield(L, t, "GetSlotStatus");
    hks_pushnamedcclosure(L, lGetStartingPosition, 0, "lGetStartingPosition", 0);
    lua_setfield(L, t, "GetStartingPosition");
}

// Linux XP2 RVA 0x2cd6d60
int32 IPlayerConfiguration::lGetStartingPosition(lua_State* L) {
    auto* pPlayerConfig = GetInstance(L, 1, true);
    const auto location = pPlayerConfig->GetStartingPosition();

    lua_createtable(L, 0, 2);
    ::Lua::Table kLuaTable(L, -1);
    kLuaTable["x"] = location.x;
    kLuaTable["y"] = location.y;
    return 1;
}

// Linux XP2 RVA 0x2cd69e0
int IPlayerConfiguration::pRegister(lua_State* L) {
    const auto* config = Context::Globals::GetConfiguration();
    lua_getglobal(L, "PlayerConfigurations");
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, "PlayerConfigurations");
    }
    for (int id = 0; id < 64; ++id) {
        Push(L, const_cast<GameCore::Configuration::Player::Instance*>(&config->GetPlayerConfiguration(id)));
        lua_rawseti(L, -2, id);
    }
    return 0;
}

// Linux XP2 RVA 0x2cd6e50
void IPlayerConfiguration::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
