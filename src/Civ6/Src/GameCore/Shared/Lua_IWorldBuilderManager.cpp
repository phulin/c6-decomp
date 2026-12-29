#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderCityManager.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderConfigurationManager.h"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderMapManager.h"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderModManager.h"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderPlayerManager.h"
#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderUnitManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d40a90
void IWorldBuilderManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lIsActive, "IsActive");
    RegisterMethod(L, lIsMod, "IsMod");
    RegisterMethod(L, lSetMod, "SetMod");
    RegisterMethod(L, lGetID, "GetID");
    RegisterMethod(L, lSetID, "SetID");
    RegisterMethod(L, lGenerateID, "GenerateID");
    RegisterMethod(L, lPlayerManager, "PlayerManager");
    RegisterMethod(L, lUnitManager, "UnitManager");
    RegisterMethod(L, lCityManager, "CityManager");
    RegisterMethod(L, lMapManager, "MapManager");
    RegisterMethod(L, lModManager, "ModManager");
    RegisterMethod(L, lConfigurationManager, "ConfigurationManager");
    RegisterMethod(L, lUndo, "Undo");
    RegisterMethod(L, lCanUndo, "CanUndo");
    RegisterMethod(L, lRedo, "Redo");
    RegisterMethod(L, lCanRedo, "CanRedo");
    RegisterMethod(L, lStartUndoBlock, "StartUndoBlock");
    RegisterMethod(L, lEndUndoBlock, "EndUndoBlock");
    RegisterMethod(L, lSetVisibilityPreviewPlayer, "SetVisibilityPreviewPlayer");
    RegisterMethod(L, lClearVisibilityPreviewPlayer, "ClearVisibilityPreviewPlayer");
    RegisterMethod(L, lGetWBAdvancedMode, "GetWBAdvancedMode");
    RegisterMethod(L, lSetWBAdvancedMode, "SetWBAdvancedMode");
}

// Linux XP2 RVA 0x2d410d0
int32 IWorldBuilderManager::lEndUndoBlock(lua_State * L) {
    GetInstance(L, 1)->GetCommandManager().EndBlock();
    return 0;
}

// Linux XP2 RVA 0x2d41140
int32 IWorldBuilderManager::lGetWBAdvancedMode(lua_State * L) {
    lua_pushboolean(L, GetInstance(L, 1)->IsAdvancedMode());
    return 1;
}

// Linux XP2 RVA 0x2d410b0
int32 IWorldBuilderManager::lStartUndoBlock(lua_State * L) {
    GetInstance(L, 1)->GetCommandManager().StartBlock();
    return 0;
}

// Linux XP2 RVA 0x2d40f30
int32 IWorldBuilderManager::lCityManager(lua_State * L) {
    GameCore::Lua::IWorldBuilderCityManager::Push(L, &GetInstance(L, 1)->GetCityManager());
    return 1;
}

// Linux XP2 RVA 0x2d40f60
int32 IWorldBuilderManager::lMapManager(lua_State * L) {
    GameCore::Lua::IWorldBuilderMapManager::Push(L, &GetInstance(L, 1)->GetMapManager());
    return 1;
}

// Linux XP2 RVA 0x2d40f90
int32 IWorldBuilderManager::lModManager(lua_State * L) {
    GameCore::Lua::IWorldBuilderModManager::Push(L, &GetInstance(L, 1)->GetModManager());
    return 1;
}

// Linux XP2 RVA 0x2d41080
int32 IWorldBuilderManager::lCanRedo(lua_State * L) {
    lua_pushboolean(L, GetInstance(L, 1)->GetCommandManager().CanRedo());
    return 1;
}

// Linux XP2 RVA 0x2d41020
int32 IWorldBuilderManager::lCanUndo(lua_State * L) {
    lua_pushboolean(L, GetInstance(L, 1)->GetCommandManager().CanUndo());
    return 1;
}

// Linux XP2 RVA 0x2d41120
int32 IWorldBuilderManager::lClearVisibilityPreviewPlayer(lua_State * L) {
    GetInstance(L, 1)->ClearVisibilityPreviewPlayer();
    return 0;
}

// Linux XP2 RVA 0x2d40fc0
int32 IWorldBuilderManager::lConfigurationManager(lua_State * L) {
    GameCore::Lua::IWorldBuilderConfigurationManager::Push(L, &GetInstance(L, 1)->GetConfigurationManager());
    return 1;
}

// Linux XP2 RVA 0x2d40ed0
int32 IWorldBuilderManager::lPlayerManager(lua_State * L) {
    GameCore::Lua::IWorldBuilderPlayerManager::Push(L, &GetInstance(L, 1)->GetPlayerManager());
    return 1;
}

// Linux XP2 RVA 0x2d41050
int32 IWorldBuilderManager::lRedo(lua_State * L) {
    lua_pushboolean(L, GetInstance(L, 1)->GetCommandManager().Redo());
    return 1;
}

// Linux XP2 RVA 0x2d410f0
int32 IWorldBuilderManager::lSetVisibilityPreviewPlayer(lua_State * L) {
    if (lua_gettop(L) == 1) {
        const auto value = lua_tointeger(L, 1);
        auto* instance = GetInstance(L, 1);
        instance->SetVisibilityPreviewPlayer(static_cast<GameCore::PlayerTypes>(value));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d41170
int32 IWorldBuilderManager::lSetWBAdvancedMode(lua_State * L) {
    if (lua_gettop(L) == 1) {
        const auto value = lua_toboolean(L, 1);
        auto* instance = GetInstance(L, value);
        instance->SetAdvancedMode(value);
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d40ff0
int32 IWorldBuilderManager::lUndo(lua_State * L) {
    lua_pushboolean(L, GetInstance(L, 1)->GetCommandManager().Undo());
    return 1;
}

// Linux XP2 RVA 0x2d40f00
int32 IWorldBuilderManager::lUnitManager(lua_State * L) {
    GameCore::Lua::IWorldBuilderUnitManager::Push(L, &GetInstance(L, 1)->GetUnitManager());
    return 1;
}

// Linux XP2 RVA 0x2d411c0
void IWorldBuilderManager_Inactive::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lIsActive, "IsActive");
}

// Linux XP2 RVA 0x2d40a80
WorldBuilder::Manager* IWorldBuilderManager::GetInstance(lua_State*, int) {
    return &WorldBuilder::Manager::GetInstance();
}

// Linux XP2 RVA 0x2d411b0
WorldBuilder::Manager* IWorldBuilderManager_Inactive::GetInstance(lua_State*, int) {
    return &WorldBuilder::Manager::GetInstance();
}

} // namespace GameCore::Lua
