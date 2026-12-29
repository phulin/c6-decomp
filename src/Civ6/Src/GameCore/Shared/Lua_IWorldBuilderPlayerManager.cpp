#include "Reconstruction/inc/GameCore/WorldBuilder/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderPlayerManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPositioner.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderPlayerManager.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d46610
void IWorldBuilderPlayerManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lInitializePlayer, 0, "lInitializePlayer", 0);
    lua_setfield(L, t, "InitializePlayer");
    hks_pushnamedcclosure(L, lUninitializePlayer, 0, "lUninitializePlayer", 0);
    lua_setfield(L, t, "UninitializePlayer");
    hks_pushnamedcclosure(L, lIsPlayerInitialized, 0, "lIsPlayerInitialized", 0);
    lua_setfield(L, t, "IsPlayerInitialized");
    hks_pushnamedcclosure(L, lSetPlayerLeader, 0, "lSetPlayerLeader", 0);
    lua_setfield(L, t, "SetPlayerLeader");
    hks_pushnamedcclosure(L, lSetPlayerSlotStatus, 0, "lSetPlayerSlotStatus", 0);
    lua_setfield(L, t, "SetPlayerSlotStatus");
    hks_pushnamedcclosure(L, lSetPlayerStartingPosition, 0, "lSetPlayerStartingPosition", 0);
    lua_setfield(L, t, "SetPlayerStartingPosition");
    hks_pushnamedcclosure(L, lSetLeaderStartingPosition, 0, "lSetLeaderStartingPosition", 0);
    lua_setfield(L, t, "SetLeaderStartingPosition");
    hks_pushnamedcclosure(L, lSetCivilizationStartingPosition, 0, "lSetCivilizationStartingPosition", 0);
    lua_setfield(L, t, "SetCivilizationStartingPosition");
    hks_pushnamedcclosure(L, lSetRandomMajorStartingPosition, 0, "lSetRandomMajorStartingPosition", 0);
    lua_setfield(L, t, "SetRandomMajorStartingPosition");
    hks_pushnamedcclosure(L, lSetRandomMinorStartingPosition, 0, "lSetRandomMinorStartingPosition", 0);
    lua_setfield(L, t, "SetRandomMinorStartingPosition");
    hks_pushnamedcclosure(L, lClearPlayerStartingPosition, 0, "lClearPlayerStartingPosition", 0);
    lua_setfield(L, t, "ClearPlayerStartingPosition");
    hks_pushnamedcclosure(L, lClearStartingPosition, 0, "lClearStartingPosition", 0);
    lua_setfield(L, t, "ClearStartingPosition");
    hks_pushnamedcclosure(L, lSetPlayerEra, 0, "lSetPlayerEra", 0);
    lua_setfield(L, t, "SetPlayerEra");
    hks_pushnamedcclosure(L, lSetPlayerHasTech, 0, "lSetPlayerHasTech", 0);
    lua_setfield(L, t, "SetPlayerHasTech");
    hks_pushnamedcclosure(L, lSetPlayerHasCivic, 0, "lSetPlayerHasCivic", 0);
    lua_setfield(L, t, "SetPlayerHasCivic");
    hks_pushnamedcclosure(L, lSetPlayerGold, 0, "lSetPlayerGold", 0);
    lua_setfield(L, t, "SetPlayerGold");
    hks_pushnamedcclosure(L, lSetPlayerFaith, 0, "lSetPlayerFaith", 0);
    lua_setfield(L, t, "SetPlayerFaith");
    hks_pushnamedcclosure(L, lAddPlayer, 0, "lAddPlayer", 0);
    lua_setfield(L, t, "AddPlayer");
    hks_pushnamedcclosure(L, lGetSlotStatus, 0, "lGetSlotStatus", 0);
    lua_setfield(L, t, "GetSlotStatus");
    hks_pushnamedcclosure(L, lGetPlayerConfig, 0, "lGetPlayerConfig", 0);
    lua_setfield(L, t, "GetPlayerConfig");
    hks_pushnamedcclosure(L, lGetMaxPlayers, 0, "lGetMaxPlayers", 0);
    lua_setfield(L, t, "GetMaxPlayers");
    hks_pushnamedcclosure(L, lPlayerHasTech, 0, "lPlayerHasTech", 0);
    lua_setfield(L, t, "PlayerHasTech");
    hks_pushnamedcclosure(L, lPlayerHasCivic, 0, "lPlayerHasCivic", 0);
    lua_setfield(L, t, "PlayerHasCivic");
    hks_pushnamedcclosure(L, lGetStartPositionInfo, 0, "lGetStartPositionInfo", 0);
    lua_setfield(L, t, "GetStartPositionInfo");
    hks_pushnamedcclosure(L, lGetStartPositionPlayer, 0, "lGetStartPositionPlayer", 0);
    lua_setfield(L, t, "GetStartPositionPlayer");
}

// Linux XP2 RVA 0x2d478a0
int32 IWorldBuilderPlayerManager::lGetStartPositionInfo(lua_State * L) {
    const auto & map = GameCore::Map::GetInstance();
    GameCore::PlotCoord plot;
    int nextParameterIndex;
    if (lua_gettop(L) >= 2 &&
        IMapPlot::GetPlotLocation(L, &plot, 2, 0, &nextParameterIndex) &&
        map.IsPlot(plot)) {
        const auto info = map.GetStartPositioner().GetStartPosInfo(map.GetPlotIndex(plot));
        if (info.m_eType != GameCore::Map::StartPosType::NONE) {
            lua_createtable(L, 0, 2);
            switch (info.m_eType) {
            case GameCore::Map::StartPosType::PLAYER:
                lua_pushstring(L, "Player");
                lua_setfield(L, -2, "Type");
                lua_pushinteger(L, static_cast<int>(info.m_ePlayer));
                lua_setfield(L, -2, "Player");
                break;
            case GameCore::Map::StartPosType::LEADER:
                lua_pushstring(L, "Leader");
                lua_setfield(L, -2, "Type");
                lua_pushinteger(L, static_cast<int>(info.m_eLeader));
                lua_setfield(L, -2, "Leader");
                break;
            case GameCore::Map::StartPosType::CIV:
                lua_pushstring(L, "Civilization");
                lua_setfield(L, -2, "Type");
                lua_pushinteger(L, static_cast<int>(info.m_eCiv));
                lua_setfield(L, -2, "Civilization");
                break;
            case GameCore::Map::StartPosType::RANDOM_MAJOR:
                lua_pushstring(L, "RandomMajor");
                lua_setfield(L, -2, "Type");
                break;
            case GameCore::Map::StartPosType::RANDOM_MINOR:
                lua_pushstring(L, "RandomMinor");
                lua_setfield(L, -2, "Type");
                break;
            default:
                return 1;
            }
            return 1;
        }
    }
    lua_pushnil(L);
    return 1;
}

// Linux XP2 RVA 0x2d479f0
int32 IWorldBuilderPlayerManager::lGetStartPositionPlayer(lua_State * L) {
    const auto & map = GameCore::Map::GetInstance();
    GameCore::PlotCoord plot;
    int nextParameterIndex;
    int player = -1;
    if (lua_gettop(L) >= 2 &&
        IMapPlot::GetPlotLocation(L, &plot, 2, 0, &nextParameterIndex) &&
        map.IsPlot(plot)) {
        const auto info = map.GetStartPositioner().GetStartPosInfo(map.GetPlotIndex(plot));
        player = info.m_eType == GameCore::Map::StartPosType::PLAYER
            ? static_cast<int>(info.m_ePlayer)
            : -1;
    }
    lua_pushinteger(L, player);
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d46f20
int32 IWorldBuilderPlayerManager::lClearPlayerStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::WorldBuilder::Player::Manager::GetInstance().ClearPlayerStartingPosition(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d46f70
int32 IWorldBuilderPlayerManager::lClearStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
            GameCore::WorldBuilder::Player::Manager::GetInstance().ClearStartingPosition(plotCoord);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d47740
int32 IWorldBuilderPlayerManager::lGetMaxPlayers(lua_State * L) {
    lua_pushinteger(L, 64);
    return 1;
}

// Linux XP2 RVA 0x2d46e40
int32 IWorldBuilderPlayerManager::lSetRandomMajorStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
            GameCore::WorldBuilder::Player::Manager::GetInstance().SetRandomMajorStartingPosition(plotCoord);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d46eb0
int32 IWorldBuilderPlayerManager::lSetRandomMinorStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 2, 0, nullptr)) {
            GameCore::WorldBuilder::Player::Manager::GetInstance().SetRandomMinorStartingPosition(plotCoord);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d46ad0
int32 IWorldBuilderPlayerManager::lUninitializePlayer(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 2) {
        GameCore::WorldBuilder::Player::Manager::GetInstance().UninitializePlayer(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)));
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d47220
int32 IWorldBuilderPlayerManager::lAddPlayer(lua_State * L) {
    lua_pushinteger(L, static_cast<int>((lua_gettop(L) == 2 ? GameCore::WorldBuilder::Player::Manager::GetInstance().AddPlayer(lua_toboolean(L, 2)) : static_cast<GameCore::PlayerTypes>(-1))));
    return 1;
}

// Linux XP2 RVA 0x2d47270
int32 IWorldBuilderPlayerManager::lGetSlotStatus(lua_State * L) {
    int result;
    int result2;
    if (lua_gettop(L) == 2) {
        if (lua_isnumber(L, 2) != 0) {
            const auto value = lua_tointeger(L, 2);
            result = static_cast<int>((value <= 63 ? GameCore::Context::Globals::GetContext()->GetConfiguration().GetPlayers()[value].GetSlotStatus() : static_cast<GameCore::SlotStatus>(2)));
        } else {
            result = 2;
        }
        result2 = result;
    } else {
        result2 = 2;
    }
    lua_pushinteger(L, result2);
    return 1;
}

// Linux XP2 RVA 0x2d46a70
int32 IWorldBuilderPlayerManager::lInitializePlayer(lua_State * L) {
    GetInstance(L, 1, true);
    const auto value = lua_gettop(L);
    if (value >= 2) {
        const auto value2 = lua_tointeger(L, 2);
        auto& instance = GameCore::WorldBuilder::Player::Manager::GetInstance();
        instance.InitializePlayer(static_cast<GameCore::PlayerTypes>(value2));
    }
    lua_pushboolean(L, (value >= 2 ? 1 : 0));
    return 1;
}

// Linux XP2 RVA 0x2d46b20
int32 IWorldBuilderPlayerManager::lIsPlayerInitialized(lua_State * L) {
    GetInstance(L, 1, true);
    lua_pushboolean(L, lua_gettop(L) >= 2 && GameCore::WorldBuilder::Player::Manager::GetInstance().IsPlayerInitialized(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2d47800
int32 IWorldBuilderPlayerManager::lPlayerHasCivic(lua_State * L) {
    int result;
    int result2;
    int result3;
    int result4;
    int result5;
    if (lua_gettop(L) == 3) {
        if (lua_isnumber(L, 2) != 0) {
            if (lua_isnumber(L, 3) != 0) {
                const auto value = lua_tointeger(L, 2);
                const auto value2 = lua_tointeger(L, 3);
                if (value <= 63) {
                    if (value2 != -1) {
                        auto& instance = GameCore::Player::Manager::GetInstance();
                        auto* validPlayer = instance.GetValidPlayer(static_cast<GameCore::PlayerTypes>(value));
                        result = validPlayer && validPlayer->GetCulture().HasCivic(static_cast<GameCore::CivicTypes>(value2));
                    } else {
                        result = 0;
                    }
                    result2 = result;
                } else {
                    result2 = 0;
                }
                result3 = result2;
            } else {
                result3 = 0;
            }
            result4 = result3;
        } else {
            result4 = 0;
        }
        result5 = result4;
    } else {
        result5 = 0;
    }
    lua_pushboolean(L, result5);
    return 1;
}

// Linux XP2 RVA 0x2d47760
int32 IWorldBuilderPlayerManager::lPlayerHasTech(lua_State * L) {
    int result;
    int result2;
    int result3;
    int result4;
    int result5;
    if (lua_gettop(L) == 3) {
        if (lua_isnumber(L, 2) != 0) {
            if (lua_isnumber(L, 3) != 0) {
                const auto value = lua_tointeger(L, 2);
                const auto value2 = lua_tointeger(L, 3);
                if (value <= 63) {
                    if (value2 != -1) {
                        auto& instance = GameCore::Player::Manager::GetInstance();
                        auto* validPlayer = instance.GetValidPlayer(static_cast<GameCore::PlayerTypes>(value));
                        result = validPlayer && validPlayer->GetTechs().HasTech(static_cast<GameCore::TechTypes>(value2));
                    } else {
                        result = 0;
                    }
                    result2 = result;
                } else {
                    result2 = 0;
                }
                result3 = result2;
            } else {
                result3 = 0;
            }
            result4 = result3;
        } else {
            result4 = 0;
        }
        result5 = result4;
    } else {
        result5 = 0;
    }
    lua_pushboolean(L, result5);
    return 1;
}

// Linux XP2 RVA 0x2d46dc0
int32 IWorldBuilderPlayerManager::lSetCivilizationStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        const auto value = lua_tointeger(L, 2);
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 3, 0, nullptr)) {
            GameCore::WorldBuilder::Player::Manager::GetInstance().SetCivilizationStartingPosition(static_cast<GameCore::CivilizationTypes>(value), plotCoord);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d46d40
int32 IWorldBuilderPlayerManager::lSetLeaderStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        const auto value = lua_tointeger(L, 2);
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 3, 0, nullptr)) {
            GameCore::WorldBuilder::Player::Manager::GetInstance().SetLeaderStartingPosition(static_cast<GameCore::LeaderTypes>(value), plotCoord);
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d46fe0
int32 IWorldBuilderPlayerManager::lSetPlayerEra(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        const auto value = lua_tointeger(L, 2);
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        GameCore::WorldBuilder::Player::Manager::GetInstance().SetEra(static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::EraTypes>(numberOrHash));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d471a0
int32 IWorldBuilderPlayerManager::lSetPlayerFaith(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        const auto value = lua_tointeger(L, 2);
        const auto value2 = lua_tointeger(L, 3);
        auto& instance = GameCore::WorldBuilder::Player::Manager::GetInstance();
        instance.SetFaith(static_cast<GameCore::PlayerTypes>(value), FixedPointT<8u>(value2));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d47120
int32 IWorldBuilderPlayerManager::lSetPlayerGold(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        const auto value = lua_tointeger(L, 2);
        const auto value2 = lua_tointeger(L, 3);
        auto& instance = GameCore::WorldBuilder::Player::Manager::GetInstance();
        instance.SetGold(static_cast<GameCore::PlayerTypes>(value), FixedPointT<8u>(value2));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d470b0
int32 IWorldBuilderPlayerManager::lSetPlayerHasCivic(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 4) {
        const auto value = lua_tointeger(L, 2);
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        const auto value2 = lua_tointeger(L, 4);
        GameCore::WorldBuilder::Player::Manager::GetInstance().SetHasCivic(static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::CivicTypes>(numberOrHash), value2);
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d47040
int32 IWorldBuilderPlayerManager::lSetPlayerHasTech(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 4) {
        const auto value = lua_tointeger(L, 2);
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        const auto value2 = lua_tointeger(L, 4);
        GameCore::WorldBuilder::Player::Manager::GetInstance().SetHasTech(static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::TechTypes>(numberOrHash), value2);
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d46b80
int32 IWorldBuilderPlayerManager::lSetPlayerLeader(lua_State * L) {
    int result;
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        const auto value = lua_tointeger(L, 2);
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
        const auto value2 = lua_gettop(L);
        const auto value3 = lua_gettop(L);
        auto& instance = GameCore::WorldBuilder::Player::Manager::GetInstance();
        instance.SetPlayerLeader(static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::LeaderTypes>(numberOrHash), static_cast<GameCore::CivilizationTypes>((value2 >= 4 ? GameCore::Lua::Utility::GetNumberOrHash(L, 4) : -1)), static_cast<GameCore::CivilizationLevelTypes>((value3 >= 5 ? GameCore::Lua::Utility::GetNumberOrHash(L, 5) : -1)));
        result = 1;
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 0;
}

// Linux XP2 RVA 0x2d46c50
int32 IWorldBuilderPlayerManager::lSetPlayerSlotStatus(lua_State * L) {
    GetInstance(L, 1, true);
    const auto value = lua_gettop(L);
    if (value >= 3) {
        const auto value2 = lua_tointeger(L, 2);
        const auto value3 = lua_tointeger(L, 3);
        auto& instance = GameCore::WorldBuilder::Player::Manager::GetInstance();
        instance.SetPlayerSlotStatus(static_cast<GameCore::PlayerTypes>(value2), static_cast<GameCore::SlotStatus>(value3));
    }
    lua_pushboolean(L, (value >= 3 ? 1 : 0));
    return 1;
}

// Linux XP2 RVA 0x2d46cc0
int32 IWorldBuilderPlayerManager::lSetPlayerStartingPosition(lua_State * L) {
    GetInstance(L, 1, true);
    if (lua_gettop(L) >= 3) {
        const auto value = lua_tointeger(L, 2);
        GameCore::PlotCoord plotCoord;
        if (GameCore::Lua::IMapPlot::GetPlotLocation(L, &plotCoord, 3, 0, nullptr)) {
            GameCore::WorldBuilder::Player::Manager::GetInstance().SetPlayerStartingPosition(static_cast<GameCore::PlayerTypes>(value), plotCoord);
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
