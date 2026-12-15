#include "GameCore/Lua/IPlayerGovernors.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd9d90
void IPlayerGovernors::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerGovernors>();
}

// Linux XP2 RVA 0x2cd9e10
void IPlayerGovernors::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetGovernorPoints", lGetGovernorPoints);
    GameCore::Lua::detail::setMethod(L, t, "ChangeGovernorPoints", lChangeGovernorPoints);
    GameCore::Lua::detail::setMethod(L, t, "GetGovernorPointsSpent", lGetGovernorPointsSpent);
}

// Linux XP2 RVA 0x2cd9eb0
IPlayerGovernors::IPlayerGovernors() = default;

// XP2 pending 0x2cd9ed0
int32_t IPlayerGovernors::lGetGovernorPoints(lua_State * L) {
    /* XP2 assembly
    0x2cd9ed0: mov    rsi,QWORD PTR [rip+0xe2dfa9]        # 3b07e80 <GameCore::Player::Governors::GetGovernorPoints() const+0x132fdb0>
    0x2cd9ed7: xor    edx,edx
    0x2cd9ed9: jmp    1faa400 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::BasicLuaMethod<int const>(lua_State*, int const (GameCore::Player::Governors::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd9ed0);
}

// XP2 pending 0x2cd9ee0
int32_t IPlayerGovernors::lChangeGovernorPoints(lua_State * L) {
    /* XP2 assembly
    0x2cd9ee0: mov    rsi,QWORD PTR [rip+0xe353b9]        # 3b0f2a0 <GameCore::Player::Governors::ChangeGovernorPoints(int)+0x1002bc0>
    0x2cd9ee7: xor    edx,edx
    0x2cd9ee9: jmp    1f48980 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::BasicLuaMethod<int>(lua_State*, void (GameCore::Player::Governors::*)(int))@plt>
    */
    xp2::unimplemented(0x2cd9ee0);
}

// XP2 pending 0x2cd9ef0
int32_t IPlayerGovernors::lGetGovernorPointsSpent(lua_State * L) {
    /* XP2 assembly
    0x2cd9ef0: mov    rsi,QWORD PTR [rip+0xe3fc01]        # 3b19af8 <GameCore::Player::Governors::GetGovernorPointsSpent() const+0x100f8b8>
    0x2cd9ef7: xor    edx,edx
    0x2cd9ef9: jmp    1faa400 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>::BasicLuaMethod<int const>(lua_State*, int const (GameCore::Player::Governors::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd9ef0);
}

// Linux XP2 RVA 0x2cd9e00
void IPlayerGovernors::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cda050
const char* IPlayerGovernors::GetTypeName() { return "PlayerGovernors"; }

} // namespace GameCore::Lua
