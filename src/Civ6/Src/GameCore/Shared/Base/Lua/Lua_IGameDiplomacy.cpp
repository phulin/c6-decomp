#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameDiplomacy.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/IGameDiplomacy.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb78d0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_LUA("Lua_IGameDiplomacy.cpp"),
            26, 51, 0) IGameDiplomacy());
    }
}

// Linux XP2 RVA 0x2cb7950
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lSetAlliesShareVisFlag, 0, "lSetAlliesShareVisFlag", 0);
    lua_setfield(L, t, "SetAlliesShareVisFlag");
}

} // namespace GameCore::Lua
