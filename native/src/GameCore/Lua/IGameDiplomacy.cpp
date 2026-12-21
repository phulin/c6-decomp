#include "GameCore/Lua/IGameDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55b0
const char * IGameDiplomacy::GetTypeName() { return "GameDiplomacy"; }

// Linux XP2 RVA 0x2cb7940
void IGameDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cb79b0
int32 IGameDiplomacy::lSetAlliesShareVisFlag(lua_State * L) {
    return BasicLuaMethod(L, &Game::DiplomaticRelations::SetAlliesShareVisFlag);
}

// Linux XP2 RVA 0x2cb78d0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameDiplomacy.cpp",
            26, 51, 0) IGameDiplomacy());
    }
}

// Linux XP2 RVA 0x2cb7950
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lSetAlliesShareVisFlag, 0, "lSetAlliesShareVisFlag", 0);
    lua_setfield(L, t, "SetAlliesShareVisFlag");
}

} // namespace GameCore::Lua
