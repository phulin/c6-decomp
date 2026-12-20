#include "GameCore/Lua/ICityCitizens.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca3090
const char * ICityCitizens::GetTypeName() { return "CityCitizens"; }

// Linux XP2 RVA 0x2ca44f0
void ICityCitizens::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca4430
void ICityCitizens::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsYieldFavored, 0, "lIsYieldFavored", 0);
    lua_setfield(L, t, "IsYieldFavored");
    hks_pushnamedcclosure(L, lIsYieldDisfavored, 0, "lIsYieldDisfavored", 0);
    lua_setfield(L, t, "IsYieldDisfavored");
    hks_pushnamedcclosure(L, lSetFavoredYield, 0, "lSetFavoredYield", 0);
    lua_setfield(L, t, "SetFavoredYield");
    hks_pushnamedcclosure(L, lSetDisfavoredYield, 0, "lSetDisfavoredYield", 0);
    lua_setfield(L, t, "SetDisfavoredYield");
}

} // namespace GameCore::Lua
