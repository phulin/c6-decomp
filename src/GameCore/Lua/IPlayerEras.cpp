#include "GameCore/EraTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/IPlayerEras.hpp"
#include "GameCore/Player/Eras.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IPlayerEras.cpp.h"

namespace GameCore::Lua {



// Linux XP2 RVA 0x2cd9c30
void IPlayerEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd9b20
void IPlayerEras::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetEra, 0, "lGetEra", 0);
    lua_setfield(L, t, "GetEra");
    hks_pushnamedcclosure(L, lSetEra, 0, "lSetEra", 0);
    lua_setfield(L, t, "SetEra");
    hks_pushnamedcclosure(L, lSetStartingEra, 0, "lSetStartingEra", 0);
    lua_setfield(L, t, "SetStartingEra");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd9c40
int32 IPlayerEras::lGetEra(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Eras::GetEra);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd9bb0
int32 IPlayerEras::lSetEra(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->SetEra(static_cast<GameCore::EraTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2)));
    return 0;
}

// Linux XP2 RVA 0x2cd9bf0
int32 IPlayerEras::lSetStartingEra(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->SetStartingEra(static_cast<GameCore::EraTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 2)));
    return 0;
}

} // namespace GameCore::Lua
