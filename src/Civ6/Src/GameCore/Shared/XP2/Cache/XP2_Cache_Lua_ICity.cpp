#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_ICityPower.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Lua_ICity.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280f6d0
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP2_CACHE("XP2_Cache_Lua_ICity.cpp"),
            23, 51, 0) ICity());
    }
}

// Linux XP2 RVA 0x280f740
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::XP1::ICity::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetPower, 0, "lGetPower", 0);
    lua_setfield(L, t, "GetPower");
    hks_pushnamedcclosure(L, lGetPowerAdvice, 0, "lGetPowerAdvice", 0);
    lua_setfield(L, t, "GetPowerAdvice");
}

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x280f7b0
int32 ICity::lGetPower(lua_State * L) {
    GameCore::Cache::Lua::ICityPower::Push(L, &GetInstance(L, 1, true)->EditPower());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2

#ifdef _MSC_VER

namespace GameCore::Cache::Lua::XP2 {

int32 ICity::lGetPowerAdvice(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushstring(L, instance->GetPowerAdvice().c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua::XP2
#endif
