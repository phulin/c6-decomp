#include "GameCore/Cache/Player/GreatPeoplePoints.hpp"
#include "GameCore/Cache/Lua/XP1/IPlayerGreatPeoplePoints.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f580
void IPlayerGreatPeoplePoints::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerGreatPeoplePoints.cpp",
            19, 51, 0) IPlayerGreatPeoplePoints());
    }
}

// Linux XP2 RVA 0x280f5f0
void IPlayerGreatPeoplePoints::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayerGreatPeoplePoints::PushMethods(L, t);
    hks_pushnamedcclosure(L, lIsNoPatronageWith, 0, "lIsNoPatronageWith", 0);
    lua_setfield(L, t, "IsNoPatronageWith");
}

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280f650
int32 IPlayerGreatPeoplePoints::lIsNoPatronageWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::GreatPeoplePoints::IsNoPatronageWith);
}

} // namespace GameCore::Cache::Lua::XP1
