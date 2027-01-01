#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerManager.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdaaf0
void IPlayerManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Lua\Lua_IPlayerManager.cpp)", "Shared/Base/Lua/Lua_IPlayerManager.cpp"),
            34, 51, 0) IPlayerManager());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cdab60
Player::Manager* IPlayerManager::GetInstance(lua_State*, int) {
    return &Player::Manager::GetInstance();
}

// Linux XP2 RVA 0x2cdab70
void IPlayerManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetWasEverAliveCount, "GetWasEverAliveCount");
    RegisterMethod(L, lGetAliveMajorsCount, "GetAliveMajorsCount");
    RegisterMethod(L, lGetWasEverAliveMajorsCount, "GetWasEverAliveMajorsCount");
    RegisterMethod(L, lGetAliveMinorsCount, "GetAliveMinorsCount");
    RegisterMethod(L, lGetAliveBarbariansCount, "GetAliveBarbariansCount");
    RegisterMethod(L, lIsValid, "IsValid");
    RegisterMethod(L, lIsValidID, "IsValidID");
    RegisterMethod(L, lIsAlive, "IsAlive");
    RegisterMethod(L, lWasEverAlive, "WasEverAlive");
    RegisterMethod(L, lGetPlayer, "GetPlayer");
    RegisterMethod(L, lGetAlive, "GetAlive");
    RegisterMethod(L, lGetAliveIDs, "GetAliveIDs");
    RegisterMethod(L, lGetWasEverAlive, "GetWasEverAlive");
    RegisterMethod(L, lGetWasEverAliveIDs, "GetWasEverAliveIDs");
    RegisterMethod(L, lGetAliveMajors, "GetAliveMajors");
    RegisterMethod(L, lGetAliveMajorIDs, "GetAliveMajorIDs");
    RegisterMethod(L, lGetWasEverAliveMajors, "GetWasEverAliveMajors");
    RegisterMethod(L, lGetWasEverAliveMajorIDs, "GetWasEverAliveMajorIDs");
    RegisterMethod(L, lGetAliveMinors, "GetAliveMinors");
    RegisterMethod(L, lGetAliveMinorIDs, "GetAliveMinorIDs");
    RegisterMethod(L, lGetAliveBarbarians, "GetAliveBarbarians");
    RegisterMethod(L, lGetAliveBarbarianIDs, "GetAliveBarbarianIDs");
    RegisterMethod(L, lSetLocalObserverTo, "SetLocalObserverTo");
    RegisterMethod(L, lSetLocalPlayerAndObserver, "SetLocalPlayerAndObserver");
    RegisterMethod(L, lGetProperty, "GetProperty");
    RegisterMethod(L, lGetDefaultProperty, "GetDefaultProperty");
    RegisterMethod(L, lSetProperty, "SetProperty");
    RegisterMethod(L, lSetDefaultProperty, "SetDefaultProperty");
}

// Linux XP2 RVA 0x2cdade0
int32 IPlayerManager::lIsValid(lua_State* L) {
    bool result = false;
    if (lua_gettop(L) >= 1) {
        auto& manager = Player::Manager::GetInstance();
        if (manager.IsInitialized())
            result = manager.IsValid(PlayerTypes(lua_tointeger(L, 1)));
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cdae40
int32 IPlayerManager::lIsValidID(lua_State* L) {
    bool result = false;
    if (lua_gettop(L) >= 1) {
        auto& manager = Player::Manager::GetInstance();
        if (manager.IsInitialized())
            result = manager.IsValidRange(PlayerTypes(lua_tointeger(L, 1)));
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cdaea0
int32 IPlayerManager::lIsAlive(lua_State* L) {
    bool result = false;
    if (lua_gettop(L) >= 1) {
        auto& manager = Player::Manager::GetInstance();
        if (manager.IsInitialized())
            result = manager.IsAlive(PlayerTypes(lua_tointeger(L, 1)));
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cdaf00
int32 IPlayerManager::lWasEverAlive(lua_State* L) {
    bool result = false;
    if (lua_gettop(L) >= 1) {
        auto& manager = Player::Manager::GetInstance();
        if (manager.IsInitialized())
            result = manager.WasEverAlive(PlayerTypes(lua_tointeger(L, 1)));
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cdaf60
int32 IPlayerManager::lGetPlayer(lua_State* L) {
    if (lua_gettop(L) >= 1) {
        auto& manager = Player::Manager::GetInstance();
        if (manager.IsInitialized()) {
            const auto player = PlayerTypes(lua_tointeger(L, 1));
            if (!manager.IsValid(player)) return 0;
            IPlayer::PushPlayer(L, player);
            return 1;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cdafd0
int32 IPlayerManager::lGetAlive(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAlive().size()), 0);
    int index = 1;
    for (auto player : manager.GetAlive()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb080
int32 IPlayerManager::lGetAliveIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb120
int32 IPlayerManager::lGetWasEverAlive(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetWasEverAlive().size()), 0);
    int index = 1;
    for (auto player : manager.GetWasEverAlive()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb1d0
int32 IPlayerManager::lGetWasEverAliveIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetWasEverAliveIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetWasEverAliveIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb270
int32 IPlayerManager::lGetAliveMajors(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveMajors().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveMajors()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb320
int32 IPlayerManager::lGetAliveMajorIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveMajorIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveMajorIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb3c0
int32 IPlayerManager::lGetWasEverAliveMajors(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetWasEverAliveMajors().size()), 0);
    int index = 1;
    for (auto player : manager.GetWasEverAliveMajors()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb470
int32 IPlayerManager::lGetWasEverAliveMajorIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetWasEverAliveMajorIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetWasEverAliveMajorIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb510
int32 IPlayerManager::lGetAliveMinors(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveMinors().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveMinors()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb5c0
int32 IPlayerManager::lGetAliveMinorIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveMinorIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveMinorIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb660
int32 IPlayerManager::lGetAliveBarbarians(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveBarbarians().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveBarbarians()) {
        IPlayer::PushPlayer(L, player->GetID());
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb710
int32 IPlayerManager::lGetAliveBarbarianIDs(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    lua_createtable(L, int(manager.GetAliveBarbarianIDs().size()), 0);
    int index = 1;
    for (auto player : manager.GetAliveBarbarianIDs()) {
        lua_pushinteger(L, int(player));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x2cdb7b0
int32 IPlayerManager::lSetLocalObserverTo(lua_State * L) {
    auto& manager = GameCore::Player::Manager::GetInstance();
    manager.SetLocalObserverTo(GameCore::Lua::IPlayer::GetPlayerID(L, 1));
    return 0;
}

// Linux XP2 RVA 0x2cdb7e0
int32 IPlayerManager::lSetLocalPlayerAndObserver(lua_State * L) {
    auto& instance = GameCore::Player::Manager::GetInstance();
    const auto player = GameCore::Lua::IPlayer::GetPlayerID(L, 1);
    const auto observer = GameCore::Lua::IPlayer::GetPlayerID(L, 2);
    instance.SetLocalPlayerAndObserver(player, observer, true);
    return 0;
}

// Linux XP2 RVA 0x2cdb830
int32 IPlayerManager::lGetProperty(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    const int top = lua_gettop(L);
    if (top >= 2) {
        const auto player = IPlayer::GetPlayerID(L, 1);
        const auto key = Utility::GetNumberOrHash(L, 2);
        const Player::PropertyValue* value;
        if (top >= 3) {
            const auto key2 = Utility::GetNumberOrHash(L, 3);
            value = manager.FindProperty(player, key, key2);
        } else {
            value = manager.FindProperty(player, key);
        }
        if (!value) return 0;

        Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cdb8f0
int32 IPlayerManager::lGetDefaultProperty(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    const int top = lua_gettop(L);
    if (top >= 1) {
        const auto key = Utility::GetNumberOrHash(L, 1);
        const Player::PropertyValue* value;
        if (top >= 3) {
            const auto key2 = Utility::GetNumberOrHash(L, 2);
            value = manager.FindDefaultProperty(key, key2);
        } else {
            value = manager.FindDefaultProperty(key);
        }
        if (!value) return 0;

        Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *value);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cdb990
int32 IPlayerManager::lSetProperty(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    const int top = lua_gettop(L);
    if (top < 2) return 0;

    const auto playerID = IPlayer::GetPlayerID(L, 1);
    auto* player = manager.EditValidPlayer(playerID);
    if (top >= 4) return 0;

    uint key;
    const auto result = Utility::SetProperty(L, 2, player->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed) {
        Reporting::Event::Send(0x153e72c2u,
            Reporting::Value(0xf06a2af2u, int(player->GetID())),
            Reporting::Value(0xd6fcf3e4u, key));
    }
    return 0;
}

// Linux XP2 RVA 0x2cdba90
int32 IPlayerManager::lSetDefaultProperty(lua_State* L) {
    auto& manager = Player::Manager::GetInstance();
    const int top = lua_gettop(L);
    if (top >= 2 && top <= 3) {
        auto& properties = manager.EditDefaultProperties();
        uint uiKey;
        Utility::SetProperty(L, 2, properties, &uiKey);
    }
    return 0;
}

} // namespace GameCore::Lua
