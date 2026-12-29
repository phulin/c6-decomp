#include "Civ6/Src/GameCore/Shared/Lua_IWorldBuilderManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "au/GameCore/Lua/IWorldBuilderManager_Inactive.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d411c0
void IWorldBuilderManager_Inactive::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lIsActive, "IsActive");
}

} // namespace GameCore::Lua
