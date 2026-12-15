#include "GameCore/Lua/IWorldBuilderManager_Inactive.hpp"

namespace GameCore::Lua {

// XP2 pending 0x2d411b0
GameCore::WorldBuilder::Manager * IWorldBuilderManager_Inactive::GetInstance(lua_State *, int) {
    /* XP2 assembly
    0x2d411b0: push   rax
    0x2d411b1: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d411b6: pop    rcx
    0x2d411b7: ret
    */
    xp2::unimplemented(0x2d411b0);
}

// Linux XP2 RVA 0x2d411c0
void IWorldBuilderManager_Inactive::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lIsActive, "IsActive");
}

// XP2 pending 0x2d42100
int32_t IWorldBuilderManager_Inactive::lIsActive(lua_State * L) {
    /* XP2 assembly
    0x2d42100: mov    rsi,QWORD PTR [rip+0xdd7a91]        # 3b19b98 <GameCore::WorldBuilder::Manager::IsActive() const+0xdbb948>
    0x2d42107: xor    edx,edx
    0x2d42109: jmp    1f75640 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::WorldBuilder::Manager::*)() const)@plt>
    */
    xp2::unimplemented(0x2d42100);
}

// Linux XP2 RVA 0x2ce9f50
const char* IWorldBuilderManager_Inactive::GetInstanceName() { return "WorldBuilder"; }

} // namespace GameCore::Lua
