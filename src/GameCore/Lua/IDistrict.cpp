#include "GameCore/City/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Lua/IDistrict.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Districts.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2caba10
void IDistrict::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetX", lGetX);
    GameCore::Lua::detail::setMethod(L, t, "GetY", lGetY);
    GameCore::Lua::detail::setMethod(L, t, "GetLocation", lGetLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "IsComplete", lIsComplete);
    GameCore::Lua::detail::setMethod(L, t, "IsPillaged", lIsPillaged);
    GameCore::Lua::detail::setMethod(L, t, "SetPillaged", lSetPillaged);
    GameCore::Lua::detail::setMethod(L, t, "GetOwner", lGetOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetCity", lGetCity);
    GameCore::Lua::detail::setMethod(L, t, "GetType", lGetType);
    GameCore::Lua::detail::setMethod(L, t, "GetDamage", lGetDamage);
    GameCore::Lua::detail::setMethod(L, t, "SetDamage", lSetDamage);
    GameCore::Lua::detail::setMethod(L, t, "ChangeDamage", lChangeDamage);
    GameCore::Lua::detail::setMethod(L, t, "GetMaxDamage", lGetMaxDamage);
    GameCore::Lua::detail::setMethod(L, t, "GetDefenseStrength", lGetDefenseStrength);
    GameCore::Lua::detail::setMethod(L, t, "GetYield", lGetYield);
    GameCore::Lua::detail::setMethod(L, t, "GetProperty", lGetProperty);
    GameCore::Lua::detail::setMethod(L, t, "SetProperty", lSetProperty);
}

// XP2 pending 0x2cabd40
int32_t IDistrict::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2cabd40: push   r14
    0x2cabd42: push   rbx
    0x2cabd43: push   rax
    0x2cabd44: mov    r14,rdi
    0x2cabd47: mov    esi,0x1
    0x2cabd4c: mov    edx,0x1
    0x2cabd51: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cabd56: mov    rbx,rax
    0x2cabd59: mov    rdi,rbx
    0x2cabd5c: call   1fb8b90 <GameCore::District::Instance::GetX() const@plt>
    0x2cabd61: mov    rdi,r14
    0x2cabd64: mov    esi,eax
    0x2cabd66: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cabd6b: mov    rdi,rbx
    0x2cabd6e: call   1fb8e38 <GameCore::District::Instance::GetY() const@plt>
    0x2cabd73: mov    rdi,r14
    0x2cabd76: mov    esi,eax
    0x2cabd78: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cabd7d: mov    eax,0x2
    0x2cabd82: add    rsp,0x8
    0x2cabd86: pop    rbx
    0x2cabd87: pop    r14
    0x2cabd89: ret
    */
    xp2::unimplemented(0x2cabd40);
}

// XP2 pending 0x2cabd90
int32_t IDistrict::lSetPillaged(lua_State * L) {
    /* XP2 assembly
    0x2cabd90: push   r14
    0x2cabd92: push   rbx
    0x2cabd93: push   rax
    0x2cabd94: mov    rbx,rdi
    0x2cabd97: mov    esi,0x1
    0x2cabd9c: mov    edx,0x1
    0x2cabda1: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cabda6: mov    r14,rax
    0x2cabda9: test   r14,r14
    0x2cabdac: je     2cabdeb
    0x2cabdae: mov    esi,0x2
    0x2cabdb3: mov    rdi,rbx
    0x2cabdb6: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2cabdbb: mov    ebx,eax
    0x2cabdbd: mov    rdi,r14
    0x2cabdc0: call   1e5bee0 <GameCore::District::Instance::EditCity()@plt>
    0x2cabdc5: test   rax,rax
    0x2cabdc8: je     2cabdeb
    0x2cabdca: mov    rdi,rax
    0x2cabdcd: call   1f9d9d0 <GameCore::City::Instance::EditDistricts()@plt>
    0x2cabdd2: movzx  edx,bl
    0x2cabdd5: mov    ecx,0xffffffff
    0x2cabdda: mov    r8d,0xffffffff
    0x2cabde0: mov    rdi,rax
    0x2cabde3: mov    rsi,r14
    0x2cabde6: call   1f19b20 <GameCore::City::Districts::SetPillaged(GameCore::District::Instance*, bool, GameCore::PlayerTypes, GameCore::CityTransferTypes)@plt>
    0x2cabdeb: xor    eax,eax
    0x2cabded: add    rsp,0x8
    0x2cabdf1: pop    rbx
    0x2cabdf2: pop    r14
    0x2cabdf4: ret
    */
    xp2::unimplemented(0x2cabd90);
}

// Linux XP2 RVA 0x2cabe00
int32_t IDistrict::lGetCity(lua_State* L) {
    auto* district = GetInstance(L, 1);
    if (!district) return 0;
    auto* world = ScriptMapBindings::Get(L).districts;
    if (!world) return luaL_error(L, "Missing district manager.");
    ICity::Push(L, const_cast<GameCore::City::Instance*>(district->GetCity(*world)));
    return 1;
}

// XP2 pending 0x2cabe40
int32_t IDistrict::lGetDefenseStrength(lua_State * L) {
    /* XP2 assembly
    0x2cabe40: push   r14
    0x2cabe42: push   rbx
    0x2cabe43: push   rax
    0x2cabe44: mov    rbx,rdi
    0x2cabe47: mov    esi,0x1
    0x2cabe4c: mov    edx,0x1
    0x2cabe51: call   1e71be0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDistrict, GameCore::District::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cabe56: mov    r14,rsp
    0x2cabe59: xor    edx,edx
    0x2cabe5b: mov    rdi,r14
    0x2cabe5e: mov    rsi,rax
    0x2cabe61: call   1fabdd0 <GameCore::District::Instance::GetDefenseStrength(bool) const@plt>
    0x2cabe66: mov    rdi,rbx
    0x2cabe69: mov    rsi,r14
    0x2cabe6c: call   1f198d0 <void GameCore::Lua::Args::pushValue<FixedPointT<8u> >(lua_State*, FixedPointT<8u>)@plt>
    0x2cabe71: mov    eax,0x1
    0x2cabe76: add    rsp,0x8
    0x2cabe7a: pop    rbx
    0x2cabe7b: pop    r14
    0x2cabe7d: ret
    */
    xp2::unimplemented(0x2cabe40);
}

// Linux XP2 RVA 0x2cabe80
int32_t IDistrict::lGetProperty(lua_State* L) {
    auto* owner = GetInstance(L, 1);
    return Utility::GetProperty(L, 2, owner->GetDynamicProperties());
}

// Linux XP2 RVA 0x2cabeb0
int32_t IDistrict::lSetProperty(lua_State* L) {
    auto* owner = GetInstance(L, 1);
    unsigned key;
    const auto result = Utility::SetProperty(L, 2, owner->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed) {
        const auto& rules = ScriptMapBindings::Get(L).map.world.GetImprovementYields();
        Reporting::Event::Send(Reporting::Event::Type(0x9ef8f3e7), owner->GetComponentID(rules), int(key));
    }
    return 0;
}

// Linux XP2 RVA 0x2cabf40
int32_t IDistrict::lGetX(lua_State* L) {
    auto* district = GetInstance(L, 1);
    Args::pushValue(L, district->GetX(ScriptMapBindings::Get(L).map.world.grid));
    return 1;
}

// Linux XP2 RVA 0x2cabf50
int32_t IDistrict::lGetY(lua_State* L) {
    auto* district = GetInstance(L, 1);
    Args::pushValue(L, district->GetY(ScriptMapBindings::Get(L).map.world.grid));
    return 1;
}

// Linux XP2 RVA 0x2cabf60
int32_t IDistrict::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &Simulation::DistrictWork::GetID);
}

// Linux XP2 RVA 0x2cabf70
int32_t IDistrict::lIsComplete(lua_State* L) {
    return BasicLuaMethod(L, &Simulation::DistrictWork::IsComplete);
}

// Linux XP2 RVA 0x2cabf80
int32_t IDistrict::lIsPillaged(lua_State* L) {
    return BasicLuaMethod(L, &Simulation::DistrictWork::IsPillaged);
}

// Linux XP2 RVA 0x2cabf90
int32_t IDistrict::lGetOwner(lua_State* L) {
    auto* district = GetInstance(L, 1);
    Args::pushValue(L, district->GetOwner(ScriptMapBindings::Get(L).map.world.build.yields));
    return 1;
}

// Linux XP2 RVA 0x2cabfa0
int32_t IDistrict::lGetType(lua_State* L) {
    return BasicLuaMethod(L, &Simulation::DistrictWork::GetType);
}

// Linux XP2 RVA 0x2cabfb0
int32_t IDistrict::lGetDamage(lua_State* L) {
    auto* district = GetInstance(L, 1);
    const auto defense = Args::toValue<unsigned>(L, 2);
    if (!district->combat) return luaL_error(L, "Missing district combat state.");
    Args::pushValue(L, district->combat->GetDamage(defense));
    return 1;
}

// Linux XP2 RVA 0x2cabfc0
int32_t IDistrict::lSetDamage(lua_State* L) {
    auto* district = GetInstance(L, 1);
    const auto defense = Args::toValue<unsigned>(L, 2);
    const int amount = Args::toValue<int>(L, 3);
    if (!district->combat) return luaL_error(L, "Missing district combat state.");
    auto& map = ScriptMapBindings::Get(L).map.world;
    auto* transfers = map.build.game.transfers;
    if (!transfers || !transfers->damage) return luaL_error(L, "Missing district damage effects.");
    district->combat->SetDamage(defense, amount, *transfers->damage);
    return 0;
}

// Linux XP2 RVA 0x2cabfd0
int32_t IDistrict::lChangeDamage(lua_State* L) {
    auto* district = GetInstance(L, 1);
    const auto defense = Args::toValue<unsigned>(L, 2);
    const int amount = Args::toValue<int>(L, 3);
    const int attacker = Args::toValue<int>(L, 4);
    if (!district->combat) return luaL_error(L, "Missing district combat state.");
    auto& map = ScriptMapBindings::Get(L).map.world;
    auto* transfers = map.build.game.transfers;
    if (!transfers || !transfers->damage) return luaL_error(L, "Missing district damage effects.");
    district->combat->ChangeDamage(defense, amount, attacker, map.game.GetCurrentGameTurn(),
                                   *transfers->damage);
    return 0;
}

// XP2 pending 0x2cabfe0
int32_t IDistrict::lGetMaxDamage(lua_State * L) {
    /* XP2 assembly
    0x2cabfe0: mov    rsi,QWORD PTR [rip+0xe638f1]        # 3b0f8d8 <GameCore::District::Instance::GetMaxDamage(GameCore::DefenseTypes) const+0x11f0228>
    0x2cabfe7: xor    edx,edx
    0x2cabfe9: jmp    1f92050 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State*, int (GameCore::District::Instance::*)(GameCore::DefenseTypes) const)@plt>
    */
    xp2::unimplemented(0x2cabfe0);
}

// XP2 pending 0x2cabff0
int32_t IDistrict::lGetYield(lua_State * L) {
    /* XP2 assembly
    0x2cabff0: mov    rsi,QWORD PTR [rip+0xe6de01]        # 3b19df8 <GameCore::District::Instance::GetYield(GameCore::YieldTypes) const+0x11fb258>
    0x2cabff7: xor    edx,edx
    0x2cabff9: jmp    1e213c0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>::BasicLuaMethod<int, GameCore::YieldTypes>(lua_State*, int (GameCore::District::Instance::*)(GameCore::YieldTypes) const)@plt>
    */
    xp2::unimplemented(0x2cabff0);
}

// Linux XP2 RVA 0x2ca3d00
const char* IDistrict::GetTypeName() { return "District"; }

// Linux XP2 RVA 0x2cabf30
void IDistrict::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
