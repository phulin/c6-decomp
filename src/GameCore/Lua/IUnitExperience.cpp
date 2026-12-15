#include "GameCore/Lua/IUnitExperience.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/City/Training.hpp"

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

// Linux XP2 RVA 0x2ce4290
int32_t IUnitExperience::lGetExperiencePoints(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Experience::GetExperiencePoints);
}

// Linux XP2 RVA 0x2ce42a0
int32_t IUnitExperience::lGetExperienceForNextLevel(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Experience::GetExperienceForNextLevel);
}

// Linux XP2 RVA 0x2ce42b0
int32_t IUnitExperience::lChangeExperience(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Experience::ChangeExperience);
}

// Linux XP2 RVA 0x2ce42c0
int32_t IUnitExperience::lSetExperienceLocked(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Experience::SetExperienceLocked);
}

// Linux XP2 RVA 0x2ce42d0
int32_t IUnitExperience::lHasPromotion(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Experience::HasPromotion);
}

// Linux XP2 RVA 0x2ce42e0
int32_t IUnitExperience::lSetPromotion(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Experience::SetPromotion);
}

// Linux XP2 RVA 0x2ce42f0
int32_t IUnitExperience::lChangeStoredPromotions(lua_State* L) {
    auto* xp = GetInstance(L, 1);
    Simulation::CityTraining::ChangeStoredPromotions(xp->unit, Args::toValue<int>(L, 2));
    return 0;
}

// Linux XP2 RVA 0x2ce4300
int32_t IUnitExperience::lCanPromote(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1)->can_promote);
    return 1;
}

// Linux XP2 RVA 0x2ce39d0
const char* IUnitExperience::GetTypeName() { return "Unit::Experience"; }

// Linux XP2 RVA 0x2ce4280
void IUnitExperience::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
