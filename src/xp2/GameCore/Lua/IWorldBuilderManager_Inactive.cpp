#include "xp2/GameCore/Lua/IWorldBuilderManager_Inactive.hpp"

namespace xp2::GameCore::Lua {

// XP2 pending 0x2ce9f50
const char * IWorldBuilderManager_Inactive::GetInstanceName() {
    /* XP2 assembly
    0x2ce9f50: lea    rax,[rip+0x29909e]        # 2f82ff5 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x6f5>
    0x2ce9f57: ret
    */
    xp2::unimplemented(0x2ce9f50);
}

// XP2 pending 0x2d411b0
GameCore::WorldBuilder::Manager * IWorldBuilderManager_Inactive::GetInstance(xp2::Type<"lua_State"> *, int) {
    /* XP2 assembly
    0x2d411b0: push   rax
    0x2d411b1: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d411b6: pop    rcx
    0x2d411b7: ret
    */
    xp2::unimplemented(0x2d411b0);
}

// XP2 pending 0x2d411c0
void IWorldBuilderManager_Inactive::RegisterMembers(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2d411c0: mov    rsi,QWORD PTR [rip+0xdcaf01]        # 3b0c0c8 <GameCore::Lua::IWorldBuilderManager_Inactive::lIsActive(lua_State*)+0xdc9fc8>
    0x2d411c7: lea    rdx,[rip+0x239e74]        # 2f7b042 <typeinfo name for std::__1::__function::__base<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord)>+0x272>
    0x2d411ce: jmp    1e8cdf0 <GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::RegisterMethod(lua_State*, int (*)(lua_State*), char const*)@plt>
    */
    xp2::unimplemented(0x2d411c0);
}

// XP2 pending 0x2d42100
int32_t IWorldBuilderManager_Inactive::lIsActive(xp2::Type<"lua_State"> * L) {
    /* XP2 assembly
    0x2d42100: mov    rsi,QWORD PTR [rip+0xdd7a91]        # 3b19b98 <GameCore::WorldBuilder::Manager::IsActive() const+0xdbb948>
    0x2d42107: xor    edx,edx
    0x2d42109: jmp    1f75640 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::WorldBuilder::Manager::*)() const)@plt>
    */
    xp2::unimplemented(0x2d42100);
}

} // namespace xp2::GameCore::Lua
