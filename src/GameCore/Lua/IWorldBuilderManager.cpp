#include "GameCore/Lua/IWorldBuilderManager.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IWorldBuilderManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d40a80
WorldBuilder::Manager* IWorldBuilderManager::GetInstance(lua_State*, int) {
    return &WorldBuilder::Manager::GetInstance();
}

// Linux XP2 RVA 0x2ce9a50
const char * IWorldBuilderManager::GetInstanceName() { return "WorldBuilder"; }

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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d41230
int32 IWorldBuilderManager::lIsActive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::IsActive);
}

// Linux XP2 RVA 0x2d41240
int32 IWorldBuilderManager::lIsMod(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::IsMod);
}

// Linux XP2 RVA 0x2d41250
int32 IWorldBuilderManager::lSetMod(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::WorldBuilder::Manager::SetMod);
}

} // namespace GameCore::Lua
