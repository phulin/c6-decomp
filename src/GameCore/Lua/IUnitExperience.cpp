#include "GameCore/Lua/IUnitExperience.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce3fc0
void IUnitExperience::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetExperiencePoints", lGetExperiencePoints);
    GameCore::Lua::detail::setMethod(L, t, "GetExperienceForNextLevel", lGetExperienceForNextLevel);
    GameCore::Lua::detail::setMethod(L, t, "ChangeExperience", lChangeExperience);
    GameCore::Lua::detail::setMethod(L, t, "SetExperienceLocked", lSetExperienceLocked);
    GameCore::Lua::detail::setMethod(L, t, "HasPromotion", lHasPromotion);
    GameCore::Lua::detail::setMethod(L, t, "SetPromotion", lSetPromotion);
    GameCore::Lua::detail::setMethod(L, t, "ChangeStoredPromotions", lChangeStoredPromotions);
    GameCore::Lua::detail::setMethod(L, t, "CanPromote", lCanPromote);
    GameCore::Lua::detail::setMethod(L, t, "GetVeteranName", lGetVeteranName);
    GameCore::Lua::detail::setMethod(L, t, "SetVeteranName", lSetVeteranName);
}

// XP2 pending 0x2ce4190
int32_t IUnitExperience::lGetVeteranName(lua_State * L) {
    /* XP2 assembly
    0x2ce4190: push   rbx
    0x2ce4191: mov    rbx,rdi
    0x2ce4194: mov    esi,0x1
    0x2ce4199: mov    edx,0x1
    0x2ce419e: call   1f72fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce41a3: mov    rdi,rax
    0x2ce41a6: call   1f24320 <GameCore::Unit::Experience::GetVeteranName() const@plt>
    0x2ce41ab: mov    rdi,rax
    0x2ce41ae: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x2ce41b3: mov    rdi,rbx
    0x2ce41b6: mov    rsi,rax
    0x2ce41b9: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce41be: mov    eax,0x1
    0x2ce41c3: pop    rbx
    0x2ce41c4: ret
    */
    xp2::unimplemented(0x2ce4190);
}

// XP2 pending 0x2ce41d0
int32_t IUnitExperience::lSetVeteranName(lua_State * L) {
    /* XP2 assembly
    0x2ce41d0: push   r14
    0x2ce41d2: push   rbx
    0x2ce41d3: sub    rsp,0x18
    0x2ce41d7: mov    rbx,rdi
    0x2ce41da: mov    esi,0x1
    0x2ce41df: mov    edx,0x1
    0x2ce41e4: call   1f72fe0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce41e9: mov    r14,rax
    0x2ce41ec: mov    esi,0x2
    0x2ce41f1: mov    rdi,rbx
    0x2ce41f4: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ce41f9: lea    rbx,[rsp+0x10]
    0x2ce41fe: mov    rdi,rbx
    0x2ce4201: mov    rsi,rax
    0x2ce4204: call   1ef59a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(char const*)@plt>
    0x2ce4209: mov    rdi,rbx
    0x2ce420c: call   1f45e10 <String::Base<(String::Encoding)1>::IsEmpty() const@plt>
    0x2ce4211: test   al,al
    0x2ce4213: jne    2ce423b
    0x2ce4215: lea    rdi,[rsp+0x8]
    0x2ce421a: lea    rsi,[rsp+0x10]
    0x2ce421f: call   1e8d9a0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x2ce4224: lea    rsi,[rsp+0x8]
    0x2ce4229: mov    rdi,r14
    0x2ce422c: call   1e67a60 <GameCore::Unit::Experience::SetVeteranName(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>)@plt>
    0x2ce4231: lea    rdi,[rsp+0x8]
    0x2ce4236: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2ce423b: lea    rdi,[rsp+0x10]
    0x2ce4240: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2ce4245: xor    eax,eax
    0x2ce4247: add    rsp,0x18
    0x2ce424b: pop    rbx
    0x2ce424c: pop    r14
    0x2ce424e: ret
    0x2ce424f: mov    rbx,rax
    0x2ce4252: lea    rdi,[rsp+0x8]
    0x2ce4257: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2ce425c: jmp    2ce4261
    0x2ce425e: mov    rbx,rax
    0x2ce4261: lea    rdi,[rsp+0x10]
    0x2ce4266: call   1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    0x2ce426b: mov    rdi,rbx
    0x2ce426e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ce41d0);
}

// XP2 pending 0x2ce4290
int32_t IUnitExperience::lGetExperiencePoints(lua_State * L) {
    /* XP2 assembly
    0x2ce4290: mov    rsi,QWORD PTR [rip+0xe3a209]        # 3b1e4a0 <GameCore::Unit::Experience::GetExperiencePoints() const+0xf05d70>
    0x2ce4297: xor    edx,edx
    0x2ce4299: jmp    1ef86b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Experience::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce4290);
}

// XP2 pending 0x2ce42a0
int32_t IUnitExperience::lGetExperienceForNextLevel(lua_State * L) {
    /* XP2 assembly
    0x2ce42a0: mov    rsi,QWORD PTR [rip+0xe35ac1]        # 3b19d68 <GameCore::Unit::Experience::GetExperienceForNextLevel() const+0xf01678>
    0x2ce42a7: xor    edx,edx
    0x2ce42a9: jmp    1ef86b0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::Experience::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce42a0);
}

// XP2 pending 0x2ce42b0
int32_t IUnitExperience::lChangeExperience(lua_State * L) {
    /* XP2 assembly
    0x2ce42b0: mov    rsi,QWORD PTR [rip+0xe35439]        # 3b196f0 <GameCore::Unit::Experience::ChangeExperience(int)+0xf00fb0>
    0x2ce42b7: xor    edx,edx
    0x2ce42b9: jmp    1f62820 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Experience::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce42b0);
}

// XP2 pending 0x2ce42c0
int32_t IUnitExperience::lSetExperienceLocked(lua_State * L) {
    /* XP2 assembly
    0x2ce42c0: mov    rsi,QWORD PTR [rip+0xe2e709]        # 3b129d0 <GameCore::Unit::Experience::SetExperienceLocked(bool)+0xe2e4b0>
    0x2ce42c7: xor    edx,edx
    0x2ce42c9: jmp    1e8eb30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Unit::Experience::*)(bool))@plt>
    */
    xp2::unimplemented(0x2ce42c0);
}

// XP2 pending 0x2ce42d0
int32_t IUnitExperience::lHasPromotion(lua_State * L) {
    /* XP2 assembly
    0x2ce42d0: mov    rsi,QWORD PTR [rip+0xe2eb31]        # 3b12e08 <GameCore::Unit::Experience::HasPromotion(GameCore::UnitPromotionTypes) const+0xefaad8>
    0x2ce42d7: xor    edx,edx
    0x2ce42d9: jmp    1f83ee0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<bool, GameCore::UnitPromotionTypes>(lua_State*, bool (GameCore::Unit::Experience::*)(GameCore::UnitPromotionTypes) const)@plt>
    */
    xp2::unimplemented(0x2ce42d0);
}

// XP2 pending 0x2ce42e0
int32_t IUnitExperience::lSetPromotion(lua_State * L) {
    /* XP2 assembly
    0x2ce42e0: mov    rsi,QWORD PTR [rip+0xe30c39]        # 3b14f20 <GameCore::Unit::Experience::SetPromotion(GameCore::UnitPromotionTypes)+0xefcb50>
    0x2ce42e7: xor    edx,edx
    0x2ce42e9: jmp    1f95dd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<GameCore::UnitPromotionTypes>(lua_State*, void (GameCore::Unit::Experience::*)(GameCore::UnitPromotionTypes))@plt>
    */
    xp2::unimplemented(0x2ce42e0);
}

// XP2 pending 0x2ce42f0
int32_t IUnitExperience::lChangeStoredPromotions(lua_State * L) {
    /* XP2 assembly
    0x2ce42f0: mov    rsi,QWORD PTR [rip+0xe293a1]        # 3b0d698 <GameCore::Unit::Experience::ChangeStoredPromotions(int)+0x1250948>
    0x2ce42f7: xor    edx,edx
    0x2ce42f9: jmp    1f62820 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Experience::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce42f0);
}

// XP2 pending 0x2ce4300
int32_t IUnitExperience::lCanPromote(lua_State * L) {
    /* XP2 assembly
    0x2ce4300: mov    rsi,QWORD PTR [rip+0xe3d011]        # 3b21318 <GameCore::Unit::Experience::CanPromote() const+0xf09158>
    0x2ce4307: xor    edx,edx
    0x2ce4309: jmp    1f4d720 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::Experience::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce4300);
}

} // namespace GameCore::Lua
