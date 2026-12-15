#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerVisibility.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cde770
void IPlayerVisibility::Register(lua_State* L) {
    detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cde780
int IPlayerVisibility::pRegister(lua_State* L) {
    detail::pushGlobalTable(L, "PlayersVisibility");
    for (int id = 0; id < 64; ++id) {
        Push(L, &IPlayer::GetPlayerReference(L, PlayerTypes(id)));
        lua_rawseti(L, -2, id);
    }
    return 0;
}

// Linux XP2 RVA 0x2cde820
void IPlayerVisibility::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsRevealed", lIsRevealed);
    GameCore::Lua::detail::setMethod(L, t, "IsVisible", lIsVisible);
    GameCore::Lua::detail::setMethod(L, t, "GetState", lGetState);
    GameCore::Lua::detail::setMethod(L, t, "ChangeVisibilityCount", lChangeVisibilityCount);
    GameCore::Lua::detail::setMethod(L, t, "GetVisibilityCount", lGetVisibilityCount);
    GameCore::Lua::detail::setMethod(L, t, "RevealAllPlots", lRevealAllPlots);
    GameCore::Lua::detail::setMethod(L, t, "AddOutgoingVisibility", lAddOutgoingVisibility);
    GameCore::Lua::detail::setMethod(L, t, "RemoveOutgoingVisibility", lRemoveOutgoingVisibility);
    GameCore::Lua::detail::setMethod(L, t, "GetNumRevealedHexes", lGetNumRevealedHexes);
}

// Linux XP2 RVA 0x2cde9c0
int32_t IPlayerVisibility::lIsRevealed(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    const auto* view = GetVisibilityInstance(L, host.PlayerID(GetInstance(L, 1)));
    int plot, next;
    if (!view || !Utility::GetPlotIndex(L, &plot, 2, 0, &next)) return 0;
    lua_pushboolean(L, view->IsValid(plot) && view->IsRevealed(plot));
    return 1;
}

// Linux XP2 RVA 0x2cdea50
int32_t IPlayerVisibility::lIsVisible(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    const auto* view = GetVisibilityInstance(L, host.PlayerID(GetInstance(L, 1)));
    int plot, next;
    if (!view || !Utility::GetPlotIndex(L, &plot, 2, 0, &next)) return 0;
    lua_pushboolean(L, view->IsValid(plot) && view->IsVisible(plot));
    return 1;
}

// Linux XP2 RVA 0x2cdeae0
int32_t IPlayerVisibility::lGetState(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    const auto* view = GetVisibilityInstance(L, host.PlayerID(GetInstance(L, 1)));
    Simulation::PlotCoord location{};
    int next;
    const bool valid = view && Utility::GetPlotLocation(L, &location, 2, 0, &next) &&
                       location.IsValid() && view->IsValid(location);
    lua_pushinteger(L, valid ? int(view->GetRevealedState(location)) : 0);
    return 1;
}

// Linux XP2 RVA 0x2cdeb80
int32_t IPlayerVisibility::lChangeVisibilityCount(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    const auto* view = GetVisibilityInstance(L, host.PlayerID(GetInstance(L, 1)));
    int plot, next;
    if (view && Utility::GetPlotIndex(L, &plot, 2, 1, &next)) {
        const int delta = int(lua_tointeger(L, next));
        host.map.world.game.visibility->ChangeVisibilityCount(
            view->GetPlayerID(), plot, delta, -1, false, false, -1, 1, {});
    }
    return 0;
}

// Linux XP2 RVA 0x2cdec40
int32_t IPlayerVisibility::lGetVisibilityCount(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    const auto* view = GetVisibilityInstance(L, host.PlayerID(GetInstance(L, 1)));
    int plot, next;
    if (!view || !Utility::GetPlotIndex(L, &plot, 2, 0, &next)) return 0;
    lua_pushinteger(L, view->IsValid(plot) ? view->GetVisibilityCount(plot) : 0);
    return 1;
}

// Linux XP2 RVA 0x2cdecd0
int32_t IPlayerVisibility::lRevealAllPlots(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    const auto* view = GetVisibilityInstance(L, host.PlayerID(GetInstance(L, 1)));
    if (view && view->GetPlayerID() != -1)
        host.map.world.game.visibility->RevealAllPlots(view->GetPlayerID());
    return 0;
}

// Linux XP2 RVA 0x2cded30
int32_t IPlayerVisibility::lAddOutgoingVisibility(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    const auto* view = GetVisibilityInstance(L, host.PlayerID(GetInstance(L, 1)));
    bool changed = false;
    if (view && view->GetPlayerID() != -1) {
        const int other = int(Utility::GetPlayerID(L, 2));
        if (other != -1)
            changed = host.map.world.game.visibility->AddOutgoingVisibility(view->GetPlayerID(), other);
    }
    lua_pushboolean(L, changed);
    return 1;
}

// Linux XP2 RVA 0x2cdedc0
int32_t IPlayerVisibility::lRemoveOutgoingVisibility(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    const auto* view = GetVisibilityInstance(L, host.PlayerID(GetInstance(L, 1)));
    bool changed = false;
    if (view && view->GetPlayerID() != -1) {
        const int other = int(Utility::GetPlayerID(L, 2));
        if (other != -1)
            changed = host.map.world.game.visibility->RemoveOutgoingVisibility(view->GetPlayerID(), other);
    }
    lua_pushboolean(L, changed);
    return 1;
}

// Linux XP2 RVA 0x2cdee50
int32_t IPlayerVisibility::lGetNumRevealedHexes(lua_State* L) {
    auto& host = ScriptMapBindings::Get(L);
    const auto* view = GetVisibilityInstance(L, host.PlayerID(GetInstance(L, 1)));
    lua_pushnumber(L, view && view->GetPlayerID() != -1
        ? host.map.world.game.visibility->EditVisibility(view->GetPlayerID()).GetNumRevealedHexes() : 0);
    return 1;
}

// Linux XP2 RVA 0x2cdeed0
void IPlayerVisibility::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdf260
const char* IPlayerVisibility::GetTypeName() { return "PlayerVisibility"; }

} // namespace GameCore::Lua
