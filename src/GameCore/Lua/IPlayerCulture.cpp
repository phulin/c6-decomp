#include "GameCore/Lua/IPlayerCulture.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd75d0
void IPlayerCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerCulture>();
}

// Linux XP2 RVA 0x2cd7650
void IPlayerCulture::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetCultureYield", lGetCultureYield);
    GameCore::Lua::detail::setMethod(L, t, "ChangeCurrentCulturalProgress", lChangeCurrentCulturalProgress);
    GameCore::Lua::detail::setMethod(L, t, "SetCulturalProgress", lSetCulturalProgress);
    GameCore::Lua::detail::setMethod(L, t, "GetCultureCost", lGetCultureCost);
    GameCore::Lua::detail::setMethod(L, t, "HasCivic", lHasCivic);
    GameCore::Lua::detail::setMethod(L, t, "HasBoostBeenTriggered", lHasBoostBeenTriggered);
    GameCore::Lua::detail::setMethod(L, t, "TriggerBoost", lTriggerBoost);
    GameCore::Lua::detail::setMethod(L, t, "ReverseBoost", lReverseBoost);
    GameCore::Lua::detail::setMethod(L, t, "IsPolicyUnlocked", lIsPolicyUnlocked);
    GameCore::Lua::detail::setMethod(L, t, "IsPolicyActive", lIsPolicyActive);
    GameCore::Lua::detail::setMethod(L, t, "GetSlotPolicy", lGetSlotPolicy);
    GameCore::Lua::detail::setMethod(L, t, "ClearPolicySlot", lClearPolicySlot);
    GameCore::Lua::detail::setMethod(L, t, "IsGovernmentUnlocked", lIsGovernmentUnlocked);
    GameCore::Lua::detail::setMethod(L, t, "GetAnarchyTurns", lGetAnarchyTurns);
    GameCore::Lua::detail::setMethod(L, t, "IsPolicyObsolete", lIsPolicyObsolete);
    GameCore::Lua::detail::setMethod(L, t, "SetCivic", lSetCivic);
    GameCore::Lua::detail::setMethod(L, t, "UnlockGovernment", lUnlockGovernment);
    GameCore::Lua::detail::setMethod(L, t, "UnlockPolicy", lUnlockPolicy);
    GameCore::Lua::detail::setMethod(L, t, "GetProgressingCivic", lGetProgressingCivic);
    GameCore::Lua::detail::setMethod(L, t, "SetProgressingCivic", lSetProgressingCivic);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsLeftOnCurrentCivic", lGetTurnsLeftOnCurrentCivic);
    GameCore::Lua::detail::setMethod(L, t, "SetCurrentGovernment", lSetCurrentGovernment);
    GameCore::Lua::detail::setMethod(L, t, "CivicCompletedThisTurn", lCivicCompletedThisTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetCivicCompletedThisTurn", lGetCivicCompletedThisTurn);
    GameCore::Lua::detail::setMethod(L, t, "SetCivicCompletedThisTurn", lSetCivicCompletedThisTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetNumPolicySlots", lGetNumPolicySlots);
    GameCore::Lua::detail::setMethod(L, t, "IsDominantOver", lIsDominantOver);
    GameCore::Lua::detail::setMethod(L, t, "Reset", lReset);
}

// XP2 pending 0x2cd7b30
int32_t IPlayerCulture::lSetProgressingCivic(lua_State * L) {
    /* XP2 assembly
    0x2cd7b30: push   rbp
    0x2cd7b31: push   r15
    0x2cd7b33: push   r14
    0x2cd7b35: push   rbx
    0x2cd7b36: sub    rsp,0x58
    0x2cd7b3a: mov    rbx,rdi
    0x2cd7b3d: mov    esi,0x1
    0x2cd7b42: mov    edx,0x1
    0x2cd7b47: call   1e20b10 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd7b4c: mov    r14,rax
    0x2cd7b4f: mov    esi,0x2
    0x2cd7b54: mov    rdi,rbx
    0x2cd7b57: call   1f84f20 <lua_istable(lua_State*, int)@plt>
    0x2cd7b5c: test   eax,eax
    0x2cd7b5e: je     2cd7bf1
    0x2cd7b64: mov    rbp,rsp
    0x2cd7b67: mov    rdi,rbp
    0x2cd7b6a: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2cd7b6f: mov    esi,0x2
    0x2cd7b74: mov    rdi,rbx
    0x2cd7b77: mov    rdx,rbp
    0x2cd7b7a: call   1f78030 <GameCore::Lua::Utility::GetNumberOrHashArray(lua_State*, int, eastl::vector<int, eastl::allocator>&)@plt>
    0x2cd7b7f: mov    rdi,rsp
    0x2cd7b82: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cd7b87: test   eax,eax
    0x2cd7b89: je     2cd7be7
    0x2cd7b8b: mov    r15,rsp
    0x2cd7b8e: mov    rdi,r15
    0x2cd7b91: call   1ea0300 <eastl::vector<int, eastl::allocator>::data()@plt>
    0x2cd7b96: mov    rbp,rax
    0x2cd7b99: mov    rdi,r15
    0x2cd7b9c: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2cd7ba1: lea    rdi,[rsp+0x20]
    0x2cd7ba6: mov    rsi,rbp
    0x2cd7ba9: mov    edx,eax
    0x2cd7bab: call   1e8c3b0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Queue(GameCore::CivicTypes const*, unsigned int)@plt>
    0x2cd7bb0: mov    rdi,rbx
    0x2cd7bb3: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd7bb8: xor    ecx,ecx
    0x2cd7bba: cmp    eax,0x3
    0x2cd7bbd: jl     2cd7bce
    0x2cd7bbf: mov    esi,0x3
    0x2cd7bc4: mov    rdi,rbx
    0x2cd7bc7: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd7bcc: mov    ecx,eax
    0x2cd7bce: lea    rsi,[rsp+0x20]
    0x2cd7bd3: mov    rdi,r14
    0x2cd7bd6: mov    edx,ecx
    0x2cd7bd8: call   1f1c320 <GameCore::Player::Culture::SetProgressingCivic(GameCore::Utilities::Queue<GameCore::CivicTypes, 4> const&, GameCore::Player::Culture::InsertMode)@plt>
    0x2cd7bdd: lea    rdi,[rsp+0x20]
    0x2cd7be2: call   1f5c3e0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::~Queue()@plt>
    0x2cd7be7: mov    rdi,rsp
    0x2cd7bea: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cd7bef: jmp    2cd7c28
    0x2cd7bf1: mov    esi,0x2
    0x2cd7bf6: mov    rdi,rbx
    0x2cd7bf9: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2cd7bfe: mov    ebp,eax
    0x2cd7c00: mov    rdi,rbx
    0x2cd7c03: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2cd7c08: xor    edx,edx
    0x2cd7c0a: cmp    eax,0x3
    0x2cd7c0d: jl     2cd7c1e
    0x2cd7c0f: mov    esi,0x3
    0x2cd7c14: mov    rdi,rbx
    0x2cd7c17: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd7c1c: mov    edx,eax
    0x2cd7c1e: mov    rdi,r14
    0x2cd7c21: mov    esi,ebp
    0x2cd7c23: call   1e8edd0 <GameCore::Player::Culture::SetProgressingCivic(GameCore::CivicTypes, GameCore::Player::Culture::InsertMode)@plt>
    0x2cd7c28: mov    esi,0x2
    0x2cd7c2d: mov    rdi,rbx
    0x2cd7c30: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cd7c35: mov    eax,0x1
    0x2cd7c3a: add    rsp,0x58
    0x2cd7c3e: pop    rbx
    0x2cd7c3f: pop    r14
    0x2cd7c41: pop    r15
    0x2cd7c43: pop    rbp
    0x2cd7c44: ret
    0x2cd7c45: jmp    2cd7c47
    0x2cd7c47: mov    rbx,rax
    0x2cd7c4a: jmp    2cd7c59
    0x2cd7c4c: mov    rbx,rax
    0x2cd7c4f: lea    rdi,[rsp+0x20]
    0x2cd7c54: call   1f5c3e0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::~Queue()@plt>
    0x2cd7c59: mov    rdi,rsp
    0x2cd7c5c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2cd7c61: mov    rdi,rbx
    0x2cd7c64: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cd7b30);
}

// Linux XP2 RVA 0x2cd7c70
IPlayerCulture::IPlayerCulture() = default;

// XP2 pending 0x2cd7c90
int32_t IPlayerCulture::lGetCultureYield(lua_State * L) {
    /* XP2 assembly
    0x2cd7c90: mov    rsi,QWORD PTR [rip+0xe46f69]        # 3b1ec00 <GameCore::Player::Culture::GetCultureYield() const+0x10ac830>
    0x2cd7c97: xor    edx,edx
    0x2cd7c99: jmp    1f875a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd7c90);
}

// XP2 pending 0x2cd7ca0
int32_t IPlayerCulture::lChangeCurrentCulturalProgress(lua_State * L) {
    /* XP2 assembly
    0x2cd7ca0: mov    rsi,QWORD PTR [rip+0xe416f1]        # 3b19398 <GameCore::Player::Culture::ChangeCurrentCulturalProgress(FixedPointT<8u>)+0x10a1ed8>
    0x2cd7ca7: xor    edx,edx
    0x2cd7ca9: jmp    1f05da0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, FixedPointT<8u> >(lua_State*, bool (GameCore::Player::Culture::*)(FixedPointT<8u>))@plt>
    */
    xp2::unimplemented(0x2cd7ca0);
}

// XP2 pending 0x2cd7cb0
int32_t IPlayerCulture::lSetCulturalProgress(lua_State * L) {
    /* XP2 assembly
    0x2cd7cb0: mov    rsi,QWORD PTR [rip+0xe3b651]        # 3b13308 <GameCore::Player::Culture::SetCulturalProgress(GameCore::CivicTypes, FixedPointT<8u>)+0x109c578>
    0x2cd7cb7: xor    edx,edx
    0x2cd7cb9: jmp    1edbf20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes, FixedPointT<8u> >(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::CivicTypes, FixedPointT<8u>))@plt>
    */
    xp2::unimplemented(0x2cd7cb0);
}

// XP2 pending 0x2cd7cc0
int32_t IPlayerCulture::lGetCultureCost(lua_State * L) {
    /* XP2 assembly
    0x2cd7cc0: mov    rsi,QWORD PTR [rip+0xe3aac9]        # 3b12790 <GameCore::Player::Culture::GetCultureCost(GameCore::CivicTypes) const+0x109ea90>
    0x2cd7cc7: xor    edx,edx
    0x2cd7cc9: jmp    1f09000 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<int, GameCore::CivicTypes>(lua_State*, int (GameCore::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd7cc0);
}

// XP2 pending 0x2cd7cd0
int32_t IPlayerCulture::lHasCivic(lua_State * L) {
    /* XP2 assembly
    0x2cd7cd0: mov    rsi,QWORD PTR [rip+0xe3ccb9]        # 3b14990 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const+0x10a0b20>
    0x2cd7cd7: xor    edx,edx
    0x2cd7cd9: jmp    1f662b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd7cd0);
}

// XP2 pending 0x2cd7ce0
int32_t IPlayerCulture::lHasBoostBeenTriggered(lua_State * L) {
    /* XP2 assembly
    0x2cd7ce0: mov    rsi,QWORD PTR [rip+0xe326d9]        # 3b0a3c0 <GameCore::Player::Culture::HasBoostBeenTriggered(GameCore::CivicTypes) const+0x1093cb0>
    0x2cd7ce7: xor    edx,edx
    0x2cd7ce9: jmp    1f662b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::CivicTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd7ce0);
}

// XP2 pending 0x2cd7cf0
int32_t IPlayerCulture::lTriggerBoost(lua_State * L) {
    /* XP2 assembly
    0x2cd7cf0: mov    rsi,QWORD PTR [rip+0xe44ed9]        # 3b1cbd0 <GameCore::Player::Culture::TriggerBoost(GameCore::CivicTypes, GameCore::BoostSource)+0x10a6460>
    0x2cd7cf7: xor    edx,edx
    0x2cd7cf9: jmp    1f8ceb0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes, GameCore::BoostSource>(lua_State*, void (GameCore::Player::Culture::*)(GameCore::CivicTypes, GameCore::BoostSource))@plt>
    */
    xp2::unimplemented(0x2cd7cf0);
}

// XP2 pending 0x2cd7d00
int32_t IPlayerCulture::lReverseBoost(lua_State * L) {
    /* XP2 assembly
    0x2cd7d00: mov    rsi,QWORD PTR [rip+0xe39581]        # 3b11288 <GameCore::Player::Culture::ReverseBoost(GameCore::CivicTypes)+0x1099ba8>
    0x2cd7d07: xor    edx,edx
    0x2cd7d09: jmp    1f3ea30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes>(lua_State*, void (GameCore::Player::Culture::*)(GameCore::CivicTypes))@plt>
    */
    xp2::unimplemented(0x2cd7d00);
}

// XP2 pending 0x2cd7d10
int32_t IPlayerCulture::lIsPolicyUnlocked(lua_State * L) {
    /* XP2 assembly
    0x2cd7d10: mov    rsi,QWORD PTR [rip+0xe40a09]        # 3b18720 <GameCore::Player::Culture::IsPolicyUnlocked(GameCore::PolicyTypes) const+0x10a2d50>
    0x2cd7d17: xor    edx,edx
    0x2cd7d19: jmp    1e3fdf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::PolicyTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::PolicyTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd7d10);
}

// XP2 pending 0x2cd7d20
int32_t IPlayerCulture::lIsPolicyActive(lua_State * L) {
    /* XP2 assembly
    0x2cd7d20: mov    rsi,QWORD PTR [rip+0xe34599]        # 3b0c2c0 <GameCore::Player::Culture::IsPolicyActive(GameCore::PolicyTypes) const+0x1098d90>
    0x2cd7d27: xor    edx,edx
    0x2cd7d29: jmp    1e3fdf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::PolicyTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::PolicyTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd7d20);
}

// XP2 pending 0x2cd7d30
int32_t IPlayerCulture::lGetSlotPolicy(lua_State * L) {
    /* XP2 assembly
    0x2cd7d30: mov    rsi,QWORD PTR [rip+0xe333b1]        # 3b0b0e8 <GameCore::Player::Culture::GetSlotPolicy(int) const+0x10951c8>
    0x2cd7d37: xor    edx,edx
    0x2cd7d39: jmp    1f9b870 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::PolicyTypes, int>(lua_State*, GameCore::PolicyTypes (GameCore::Player::Culture::*)(int) const)@plt>
    */
    xp2::unimplemented(0x2cd7d30);
}

// XP2 pending 0x2cd7d40
int32_t IPlayerCulture::lClearPolicySlot(lua_State * L) {
    /* XP2 assembly
    0x2cd7d40: mov    rsi,QWORD PTR [rip+0xe301f1]        # 3b07f38 <GameCore::Player::Culture::ClearPolicySlot(int)+0x1091d08>
    0x2cd7d47: xor    edx,edx
    0x2cd7d49: jmp    1fb6a50 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, int>(lua_State*, bool (GameCore::Player::Culture::*)(int))@plt>
    */
    xp2::unimplemented(0x2cd7d40);
}

// XP2 pending 0x2cd7d50
int32_t IPlayerCulture::lIsGovernmentUnlocked(lua_State * L) {
    /* XP2 assembly
    0x2cd7d50: mov    rsi,QWORD PTR [rip+0xe3ce11]        # 3b14b68 <GameCore::Player::Culture::IsGovernmentUnlocked(GameCore::GovernmentTypes) const+0x10a0728>
    0x2cd7d57: xor    edx,edx
    0x2cd7d59: jmp    1f8fe70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::GovernmentTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::GovernmentTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd7d50);
}

// XP2 pending 0x2cd7d60
int32_t IPlayerCulture::lGetAnarchyTurns(lua_State * L) {
    /* XP2 assembly
    0x2cd7d60: mov    rsi,QWORD PTR [rip+0xe357f1]        # 3b0d558 <GameCore::Player::Culture::GetAnarchyTurns(GameCore::GovernmentTypes) const+0x1098c88>
    0x2cd7d67: xor    edx,edx
    0x2cd7d69: jmp    1f23650 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<int, GameCore::GovernmentTypes>(lua_State*, int (GameCore::Player::Culture::*)(GameCore::GovernmentTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd7d60);
}

// XP2 pending 0x2cd7d70
int32_t IPlayerCulture::lIsPolicyObsolete(lua_State * L) {
    /* XP2 assembly
    0x2cd7d70: mov    rsi,QWORD PTR [rip+0xe44a21]        # 3b1c798 <GameCore::Player::Culture::IsPolicyObsolete(GameCore::PolicyTypes) const+0x10a9228>
    0x2cd7d77: xor    edx,edx
    0x2cd7d79: jmp    1e3fdf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::PolicyTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::PolicyTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd7d70);
}

// XP2 pending 0x2cd7d80
int32_t IPlayerCulture::lSetCivic(lua_State * L) {
    /* XP2 assembly
    0x2cd7d80: mov    rsi,QWORD PTR [rip+0xe479e9]        # 3b1f770 <GameCore::Player::Culture::SetCivic(GameCore::CivicTypes, bool)+0x10a92c0>
    0x2cd7d87: xor    edx,edx
    0x2cd7d89: jmp    1fa4830 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes, bool>(lua_State*, void (GameCore::Player::Culture::*)(GameCore::CivicTypes, bool))@plt>
    */
    xp2::unimplemented(0x2cd7d80);
}

// XP2 pending 0x2cd7d90
int32_t IPlayerCulture::lUnlockGovernment(lua_State * L) {
    /* XP2 assembly
    0x2cd7d90: mov    rsi,QWORD PTR [rip+0xe3b751]        # 3b134e8 <GameCore::Player::Culture::UnlockGovernment(GameCore::GovernmentTypes)+0x109d888>
    0x2cd7d97: xor    edx,edx
    0x2cd7d99: jmp    1f469d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::GovernmentTypes>(lua_State*, void (GameCore::Player::Culture::*)(GameCore::GovernmentTypes))@plt>
    */
    xp2::unimplemented(0x2cd7d90);
}

// XP2 pending 0x2cd7da0
int32_t IPlayerCulture::lUnlockPolicy(lua_State * L) {
    /* XP2 assembly
    0x2cd7da0: mov    rsi,QWORD PTR [rip+0xe46871]        # 3b1e618 <GameCore::Player::Culture::UnlockPolicy(GameCore::PolicyTypes)+0x10a8a58>
    0x2cd7da7: xor    edx,edx
    0x2cd7da9: jmp    1ed5940 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::PolicyTypes>(lua_State*, void (GameCore::Player::Culture::*)(GameCore::PolicyTypes))@plt>
    */
    xp2::unimplemented(0x2cd7da0);
}

// XP2 pending 0x2cd7db0
int32_t IPlayerCulture::lGetProgressingCivic(lua_State * L) {
    /* XP2 assembly
    0x2cd7db0: mov    rsi,QWORD PTR [rip+0xe32999]        # 3b0a750 <GameCore::Player::Culture::GetProgressingCivic() const+0x1098330>
    0x2cd7db7: xor    edx,edx
    0x2cd7db9: jmp    1e0fd60 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes>(lua_State*, GameCore::CivicTypes (GameCore::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd7db0);
}

// XP2 pending 0x2cd7dc0
int32_t IPlayerCulture::lGetTurnsLeftOnCurrentCivic(lua_State * L) {
    /* XP2 assembly
    0x2cd7dc0: mov    rsi,QWORD PTR [rip+0xe3dde9]        # 3b15bb0 <GameCore::Player::Culture::GetTurnsLeftOnCurrentCivic() const+0x10a1f70>
    0x2cd7dc7: xor    edx,edx
    0x2cd7dc9: jmp    1efa5d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd7dc0);
}

// XP2 pending 0x2cd7dd0
int32_t IPlayerCulture::lSetCurrentGovernment(lua_State * L) {
    /* XP2 assembly
    0x2cd7dd0: mov    rsi,QWORD PTR [rip+0xe3d4c9]        # 3b152a0 <GameCore::Player::Culture::SetCurrentGovernment(GameCore::GovernmentTypes)+0x10a31a0>
    0x2cd7dd7: xor    edx,edx
    0x2cd7dd9: jmp    1f52f20 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::GovernmentTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::GovernmentTypes))@plt>
    */
    xp2::unimplemented(0x2cd7dd0);
}

// XP2 pending 0x2cd7de0
int32_t IPlayerCulture::lCivicCompletedThisTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd7de0: mov    rsi,QWORD PTR [rip+0xe32f09]        # 3b0acf0 <GameCore::Player::Culture::CivicCompletedThisTurn() const+0x133f740>
    0x2cd7de7: xor    edx,edx
    0x2cd7de9: jmp    1f264f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd7de0);
}

// XP2 pending 0x2cd7df0
int32_t IPlayerCulture::lGetCivicCompletedThisTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd7df0: mov    rsi,QWORD PTR [rip+0xe46461]        # 3b1e258 <GameCore::Player::Culture::GetCivicCompletedThisTurn() const+0x1352c98>
    0x2cd7df7: xor    edx,edx
    0x2cd7df9: jmp    1e0fd60 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<GameCore::CivicTypes>(lua_State*, GameCore::CivicTypes (GameCore::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd7df0);
}

// XP2 pending 0x2cd7e00
int32_t IPlayerCulture::lSetCivicCompletedThisTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd7e00: mov    rsi,QWORD PTR [rip+0xe3df91]        # 3b15d98 <GameCore::Player::Culture::SetCivicCompletedThisTurn(bool)+0x10a0b68>
    0x2cd7e07: xor    edx,edx
    0x2cd7e09: jmp    1ed4960 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Player::Culture::*)(bool))@plt>
    */
    xp2::unimplemented(0x2cd7e00);
}

// XP2 pending 0x2cd7e10
int32_t IPlayerCulture::lGetNumPolicySlots(lua_State * L) {
    /* XP2 assembly
    0x2cd7e10: mov    rsi,QWORD PTR [rip+0xe314f1]        # 3b09308 <GameCore::Player::Culture::GetNumPolicySlots() const+0x10941e8>
    0x2cd7e17: xor    edx,edx
    0x2cd7e19: jmp    1efa5d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Culture::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd7e10);
}

// XP2 pending 0x2cd7e20
int32_t IPlayerCulture::lIsDominantOver(lua_State * L) {
    /* XP2 assembly
    0x2cd7e20: mov    rsi,QWORD PTR [rip+0xe49181]        # 3b20fa8 <GameCore::Player::Culture::IsDominantOver(GameCore::PlayerTypes) const+0x1a42c68>
    0x2cd7e27: xor    edx,edx
    0x2cd7e29: jmp    1fb0cf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State*, bool (GameCore::Player::Culture::*)(GameCore::PlayerTypes) const)@plt>
    */
    xp2::unimplemented(0x2cd7e20);
}

// XP2 pending 0x2cd7e30
int32_t IPlayerCulture::lReset(lua_State * L) {
    /* XP2 assembly
    0x2cd7e30: mov    rsi,QWORD PTR [rip+0xe3f4b9]        # 3b172f0 <GameCore::Player::Culture::Reset()+0x10a7d10>
    0x2cd7e37: xor    edx,edx
    0x2cd7e39: jmp    1e1f100 <GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>::BasicLuaMethod(lua_State*, void (GameCore::Player::Culture::*)())@plt>
    */
    xp2::unimplemented(0x2cd7e30);
}

} // namespace GameCore::Lua
