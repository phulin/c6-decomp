#include "GameCore/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/PlayerReference.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdeed0
void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdf260
const char * IPlayerVisibility::GetTypeName() { return "PlayerVisibility"; }

// Linux XP2 RVA 0x2cde770
void IPlayerVisibility::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x2cde820
void IPlayerVisibility::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsRevealed, 0, "lIsRevealed", 0);
    lua_setfield(L, t, "IsRevealed");
    hks_pushnamedcclosure(L, lIsVisible, 0, "lIsVisible", 0);
    lua_setfield(L, t, "IsVisible");
    hks_pushnamedcclosure(L, lGetState, 0, "lGetState", 0);
    lua_setfield(L, t, "GetState");
    hks_pushnamedcclosure(L, lChangeVisibilityCount, 0, "lChangeVisibilityCount", 0);
    lua_setfield(L, t, "ChangeVisibilityCount");
    hks_pushnamedcclosure(L, lGetVisibilityCount, 0, "lGetVisibilityCount", 0);
    lua_setfield(L, t, "GetVisibilityCount");
    hks_pushnamedcclosure(L, lRevealAllPlots, 0, "lRevealAllPlots", 0);
    lua_setfield(L, t, "RevealAllPlots");
    hks_pushnamedcclosure(L, lAddOutgoingVisibility, 0, "lAddOutgoingVisibility", 0);
    lua_setfield(L, t, "AddOutgoingVisibility");
    hks_pushnamedcclosure(L, lRemoveOutgoingVisibility, 0, "lRemoveOutgoingVisibility", 0);
    lua_setfield(L, t, "RemoveOutgoingVisibility");
    hks_pushnamedcclosure(L, lGetNumRevealedHexes, 0, "lGetNumRevealedHexes", 0);
    lua_setfield(L, t, "GetNumRevealedHexes");
}

// Linux XP2 RVA 0x2cde780
int IPlayerVisibility::pRegister(lua_State* L) {
    detail::pushGlobalTable(L, "PlayersVisibility");
    for (int id = 0; id < 64; ++id) {
        Push(L, &IPlayer::GetPlayerReference(PlayerTypes(id)));
        lua_rawseti(L, -2, id);
    }
    return 0;
}

} // namespace GameCore::Lua
