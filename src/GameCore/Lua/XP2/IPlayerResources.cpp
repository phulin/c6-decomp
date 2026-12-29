#include "GameCore/ResourceTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/ResourceOwnershipTypes.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Lua/XP2/IPlayerResources.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/XP2/IPlayerResources.cpp.h"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb9f0
void IPlayerResources::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_LUA("XP2_Lua_IPlayerResources.cpp"),
            28, 51, 0) IPlayerResources());
    }
}

// Linux XP2 RVA 0x2ceba60
void IPlayerResources::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerResources::PushMethods(L, t);
    hks_pushnamedcclosure(L, lChangeResourceAmount, 0, "lChangeResourceAmount", 0);
    lua_setfield(L, t, "ChangeResourceAmount");
}

} // namespace GameCore::Lua::XP2

namespace GameCore::Lua::XP2 {

} // namespace GameCore::Lua::XP2

namespace GameCore::Lua::XP2 {

} // namespace GameCore::Lua::XP2

namespace GameCore::Lua::XP2 {

} // namespace GameCore::Lua::XP2

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2cebaa0
int32 IPlayerResources::lChangeResourceAmount(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const auto resource = static_cast<GameCore::ResourceTypes>(lua_tointeger(L, 2));
    instance->ChangeResourceAmount(resource, static_cast<GameCore::ResourceOwnershipTypes>(0), lua_tointeger(L, 3));
#else
    instance->ChangeResourceAmount(static_cast<GameCore::ResourceTypes>(lua_tointeger(L, 2)), static_cast<GameCore::ResourceOwnershipTypes>(0), lua_tointeger(L, 3));
#endif
    return 0;
}

} // namespace GameCore::Lua::XP2
