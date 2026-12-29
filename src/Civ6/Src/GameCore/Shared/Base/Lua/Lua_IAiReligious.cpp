#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IAiReligious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "au/GameCore/Lua/IAiReligious.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0310
void IAiReligious::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lSetFavoredReligion, 0, "lSetFavoredReligion", 0);
    lua_setfield(L, t, "SetFavoredReligion");
}

} // namespace GameCore::Lua
