#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Lua/IGameFalloutManager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb15d0
void IGameFalloutManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameFalloutManager>();
}

// Linux XP2 RVA 0x2cb1650
void IGameFalloutManager::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "AddFallout", lAddFallout);
    GameCore::Lua::detail::setMethod(L, t, "RemoveFallout", lRemoveFallout);
    GameCore::Lua::detail::setMethod(L, t, "GetFalloutTurnsRemaining", lGetFalloutTurnsRemaining);
    GameCore::Lua::detail::setMethod(L, t, "SetFalloutTurnsRemaining", lSetFalloutTurnsRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetFalloutPreventsWork", lGetFalloutPreventsWork);
    GameCore::Lua::detail::setMethod(L, t, "SetFalloutPreventsWork", lSetFalloutPreventsWork);
    GameCore::Lua::detail::setMethod(L, t, "HasFallout", lHasFallout);
    GameCore::Lua::detail::setMethod(L, t, "GetFalloutDamageOverride", lGetFalloutDamageOverride);
    GameCore::Lua::detail::setMethod(L, t, "SetFalloutDamageOverride", lSetFalloutDamageOverride);
}

// Linux XP2 RVA 0x2cb17f0
int32_t IGameFalloutManager::lAddFallout(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    const int value = int(lua_tointeger(L, 3));
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 1, nullptr) && plot >= 0)
        manager->AddFallout(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cb1860
int32_t IGameFalloutManager::lRemoveFallout(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 0, nullptr) && plot >= 0)
        manager->RemoveFallout(plot);
    return 0;
}

// Linux XP2 RVA 0x2cb18b0
int32_t IGameFalloutManager::lGetFalloutTurnsRemaining(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    int plot;
    const bool valid = Utility::GetPlotIndex(L, &plot, 2, 0, nullptr) && plot >= 0;
    lua_pushinteger(L, valid ? manager->GetFalloutTurnsRemaining(plot) : -1);
    return 1;
}

// Linux XP2 RVA 0x2cb1920
int32_t IGameFalloutManager::lSetFalloutTurnsRemaining(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    const int value = int(lua_tointeger(L, 3));
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 1, nullptr) && plot >= 0)
        manager->SetFalloutTurnsRemaining(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cb1990
int32_t IGameFalloutManager::lGetFalloutPreventsWork(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    int plot;
    const bool valid = Utility::GetPlotIndex(L, &plot, 2, 0, nullptr) && plot >= 0;
    lua_pushboolean(L, valid && manager->GetFalloutPreventsWork(plot));
    return 1;
}

// Linux XP2 RVA 0x2cb19f0
int32_t IGameFalloutManager::lSetFalloutPreventsWork(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    const bool value = lua_toboolean(L, 3) != 0;
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 1, nullptr) && plot >= 0)
        manager->SetFalloutPreventsWork(plot, value);
    return 0;
}

// Linux XP2 RVA 0x2cb1a60
int32_t IGameFalloutManager::lHasFallout(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    int plot;
    const bool valid = Utility::GetPlotIndex(L, &plot, 2, 0, nullptr) && plot >= 0;
    lua_pushboolean(L, valid && manager->HasFallout(plot));
    return 1;
}

// Linux XP2 RVA 0x2cb1ac0
int32_t IGameFalloutManager::lGetFalloutDamageOverride(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    lua_pushinteger(L, manager->GetFalloutDamageOverride());
    return 1;
}

// Linux XP2 RVA 0x2cb1af0
int32_t IGameFalloutManager::lSetFalloutDamageOverride(lua_State* L) {
    auto* manager = GetInstance(L, 1);
    manager->SetFalloutDamageOverride(int(lua_tointeger(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2cb1b30
IGameFalloutManager::IGameFalloutManager() = default;

// Linux XP2 RVA 0x2cb1640
void IGameFalloutManager::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cb1cc0
const char* IGameFalloutManager::GetTypeName() { return "GameFalloutManager"; }

} // namespace GameCore::Lua
