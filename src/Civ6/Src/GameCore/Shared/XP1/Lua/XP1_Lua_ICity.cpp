#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_ICity.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/XP1/ICity.cpp.h"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ce9f60
void ICity::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_LUA("XP1_Lua_ICity.cpp"),
            28, 51, 0) ICity());
    }
}

// Linux XP2 RVA 0x2ce9fd0
void ICity::PushMethods(lua_State* L, int t) {
    GameCore::Lua::ICity::PushMethods(L, t);
    hks_pushnamedcclosure(L, lChangeLoyalty, 0, "lChangeLoyalty", 0);
    lua_setfield(L, t, "ChangeLoyalty");
}

// Linux XP2 RVA 0x2cea010
int32 ICity::lChangeLoyalty(lua_State* L) {
    auto* city = GetInstance(L, 1, true);
    const int change = int(luaL_checkinteger(L, 2));
    auto& identity = city->EditCulturalIdentity();
    identity.ChangeLoyalty(FixedPoint(change));
    return 0;
}

} // namespace GameCore::Lua::XP1
