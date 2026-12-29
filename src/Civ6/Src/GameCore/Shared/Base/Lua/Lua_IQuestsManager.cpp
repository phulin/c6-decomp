#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IQuestsManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "au/GameCore/Lua/IQuestsManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf600
void IQuestsManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lHasActiveQuestFromPlayer, 0, "lHasActiveQuestFromPlayer", 0);
    lua_setfield(L, t, "HasActiveQuestFromPlayer");
}

} // namespace GameCore::Lua
