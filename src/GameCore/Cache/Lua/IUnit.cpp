#include "GameCore/Cache/Lua/IUnit.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27acd90
void IUnit::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IUnit>();
}

// Linux XP2 RVA 0x27ace10
void IUnit::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetX", lGetX);
    GameCore::Lua::detail::setMethod(L, t, "GetY", lGetY);
    GameCore::Lua::detail::setMethod(L, t, "GetLocation", lGetLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetPlotId", lGetPlotId);
    GameCore::Lua::detail::setMethod(L, t, "GetArchaeology", lGetArchaeology);
    GameCore::Lua::detail::setMethod(L, t, "GetExperience", lGetExperience);
    GameCore::Lua::detail::setMethod(L, t, "GetAbility", lGetAbility);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatPerson", lGetGreatPerson);
    GameCore::Lua::detail::setMethod(L, t, "GetTrade", lGetTrade);
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetOwner", lGetOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetComponentID", lGetComponentID);
    GameCore::Lua::detail::setMethod(L, t, "GetUnitType", lGetUnitType);
    GameCore::Lua::detail::setMethod(L, t, "GetType", lGetType);
    GameCore::Lua::detail::setMethod(L, t, "GetOriginalOwner", lGetOriginalOwner);
    GameCore::Lua::detail::setMethod(L, t, "IsAutomated", lIsAutomated);
    GameCore::Lua::detail::setMethod(L, t, "IsDelayedDeath", lIsDelayedDeath);
    GameCore::Lua::detail::setMethod(L, t, "IsDead", lIsDead);
    GameCore::Lua::detail::setMethod(L, t, "IsReadyToAutomate", lIsReadyToAutomate);
    GameCore::Lua::detail::setMethod(L, t, "IsReadyToSelect", lIsReadyToSelect);
    GameCore::Lua::detail::setMethod(L, t, "IsReadyToMove", lIsReadyToMove);
    GameCore::Lua::detail::setMethod(L, t, "IsCannotAttack", lIsCannotAttack);
    GameCore::Lua::detail::setMethod(L, t, "IsEmbarked", lIsEmbarked);
    GameCore::Lua::detail::setMethod(L, t, "IsHuman", lIsHuman);
    GameCore::Lua::detail::setMethod(L, t, "HasPendingOperations", lHasPendingOperations);
    GameCore::Lua::detail::setMethod(L, t, "HasMovedIntoZOC", lHasMovedIntoZOC);
    GameCore::Lua::detail::setMethod(L, t, "HasHiddenVisibility", lHasHiddenVisibility);
    GameCore::Lua::detail::setMethod(L, t, "IgnoresZOC", lIgnoresZOC);
    GameCore::Lua::detail::setMethod(L, t, "GetCombat", lGetCombat);
    GameCore::Lua::detail::setMethod(L, t, "GetRangedCombat", lGetRangedCombat);
    GameCore::Lua::detail::setMethod(L, t, "GetBombardCombat", lGetBombardCombat);
    GameCore::Lua::detail::setMethod(L, t, "GetAntiAirCombat", lGetAntiAirCombat);
    GameCore::Lua::detail::setMethod(L, t, "GetRange", lGetRange);
    GameCore::Lua::detail::setMethod(L, t, "GetDamage", lGetDamage);
    GameCore::Lua::detail::setMethod(L, t, "GetMaxDamage", lGetMaxDamage);
    GameCore::Lua::detail::setMethod(L, t, "GetMaxMoves", lGetMaxMoves);
    GameCore::Lua::detail::setMethod(L, t, "GetMovesRemaining", lGetMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetMovementMovesRemaining", lGetMovementMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationMovesRemaining", lGetFormationMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetAttacksRemaining", lGetAttacksRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationMaxMoves", lGetFormationMaxMoves);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildCharges", lGetBuildCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetDisasterCharges", lGetDisasterCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetParkCharges", lGetParkCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetSpreadCharges", lGetSpreadCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetReligiousHealCharges", lGetReligiousHealCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetActionCharges", lGetActionCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetReligiousStrength", lGetReligiousStrength);
    GameCore::Lua::detail::setMethod(L, t, "GetReligionType", lGetReligionType);
    GameCore::Lua::detail::setMethod(L, t, "GetFortifyTurns", lGetFortifyTurns);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationUnitCount", lGetFormationUnitCount);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationID", lGetFormationID);
    GameCore::Lua::detail::setMethod(L, t, "GetHeroClassType", lGetHeroClassType);
    GameCore::Lua::detail::setMethod(L, t, "GetName", lGetName);
    GameCore::Lua::detail::setMethod(L, t, "GetProperty", lGetProperty);
    GameCore::Lua::detail::setMethod(L, t, "GetProperties", lGetProperties);
    GameCore::Lua::detail::setMethod(L, t, "GetMilitaryFormation", lGetMilitaryFormation);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationClass", lGetFormationClass);
    GameCore::Lua::detail::setMethod(L, t, "GetUpgradeCost", lGetUpgradeCost);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatWorkIndex", lGetGreatWorkIndex);
    GameCore::Lua::detail::setMethod(L, t, "GetArchaeologyHomeCity", lGetArchaeologyHomeCity);
    GameCore::Lua::detail::setMethod(L, t, "GetSpyOperation", lGetSpyOperation);
    GameCore::Lua::detail::setMethod(L, t, "GetSpyOperationEndTurn", lGetSpyOperationEndTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetLootName", lGetLootName);
    GameCore::Lua::detail::setMethod(L, t, "GetPursuingSpyName", lGetPursuingSpyName);
    GameCore::Lua::detail::setMethod(L, t, "GetAirUnits", lGetAirUnits);
    GameCore::Lua::detail::setMethod(L, t, "GetAirSlots", lGetAirSlots);
    GameCore::Lua::detail::setMethod(L, t, "GetBarbarianTargetPlayer", lGetBarbarianTargetPlayer);
    GameCore::Lua::detail::setMethod(L, t, "GetBarbarianTribeIndex", lGetBarbarianTribeIndex);
}

// XP2 pending 0x27ada00
int32_t IUnit::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x27ada00: push   r14
    0x27ada02: push   rbx
    0x27ada03: push   rax
    0x27ada04: mov    rbx,rdi
    0x27ada07: mov    esi,0x1
    0x27ada0c: mov    edx,0x1
    0x27ada11: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27ada16: mov    r14,rsp
    0x27ada19: mov    rdi,r14
    0x27ada1c: mov    rsi,rax
    0x27ada1f: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27ada24: mov    rdi,rbx
    0x27ada27: mov    rsi,r14
    0x27ada2a: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x27ada2f: mov    eax,0x1
    0x27ada34: add    rsp,0x8
    0x27ada38: pop    rbx
    0x27ada39: pop    r14
    0x27ada3b: ret
    */
    xp2::unimplemented(0x27ada00);
}

// XP2 pending 0x27ada40
int32_t IUnit::lGetPlotId(lua_State * L) {
    /* XP2 assembly
    0x27ada40: push   r15
    0x27ada42: push   r14
    0x27ada44: push   r12
    0x27ada46: push   rbx
    0x27ada47: push   rax
    0x27ada48: mov    r14,rdi
    0x27ada4b: mov    esi,0x1
    0x27ada50: mov    edx,0x1
    0x27ada55: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27ada5a: mov    rbx,rax
    0x27ada5d: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x27ada62: mov    r15,rax
    0x27ada65: mov    r12,rsp
    0x27ada68: mov    rdi,r12
    0x27ada6b: mov    rsi,rbx
    0x27ada6e: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x27ada73: mov    rdi,r15
    0x27ada76: mov    rsi,r12
    0x27ada79: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x27ada7e: mov    rdi,r14
    0x27ada81: mov    esi,eax
    0x27ada83: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x27ada88: mov    eax,0x1
    0x27ada8d: add    rsp,0x8
    0x27ada91: pop    rbx
    0x27ada92: pop    r12
    0x27ada94: pop    r14
    0x27ada96: pop    r15
    0x27ada98: ret
    */
    xp2::unimplemented(0x27ada40);
}

// XP2 pending 0x27adaa0
int32_t IUnit::lGetArchaeology(lua_State * L) {
    /* XP2 assembly
    0x27adaa0: push   rbx
    0x27adaa1: mov    rbx,rdi
    0x27adaa4: mov    esi,0x1
    0x27adaa9: mov    edx,0x1
    0x27adaae: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adab3: mov    rdi,rax
    0x27adab6: call   1e82f60 <GameCore::Cache::Unit::Instance::GetArchaeology() const@plt>
    0x27adabb: mov    rdi,rbx
    0x27adabe: mov    rsi,rax
    0x27adac1: call   1e89c40 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>::Push(lua_State*, GameCore::Cache::Unit::Archaeology*)@plt>
    0x27adac6: mov    eax,0x1
    0x27adacb: pop    rbx
    0x27adacc: ret
    */
    xp2::unimplemented(0x27adaa0);
}

// XP2 pending 0x27adad0
int32_t IUnit::lGetExperience(lua_State * L) {
    /* XP2 assembly
    0x27adad0: push   rbx
    0x27adad1: mov    rbx,rdi
    0x27adad4: mov    esi,0x1
    0x27adad9: mov    edx,0x1
    0x27adade: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adae3: mov    rdi,rax
    0x27adae6: call   1e8baa0 <GameCore::Cache::Unit::Instance::GetExperience() const@plt>
    0x27adaeb: mov    rdi,rbx
    0x27adaee: mov    rsi,rax
    0x27adaf1: call   1e03310 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>::Push(lua_State*, GameCore::Cache::Unit::Experience*)@plt>
    0x27adaf6: mov    eax,0x1
    0x27adafb: pop    rbx
    0x27adafc: ret
    */
    xp2::unimplemented(0x27adad0);
}

// XP2 pending 0x27adb00
int32_t IUnit::lGetAbility(lua_State * L) {
    /* XP2 assembly
    0x27adb00: push   rbx
    0x27adb01: mov    rbx,rdi
    0x27adb04: mov    esi,0x1
    0x27adb09: mov    edx,0x1
    0x27adb0e: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adb13: mov    rdi,rax
    0x27adb16: call   1e4a580 <GameCore::Cache::Unit::Instance::GetAbility() const@plt>
    0x27adb1b: mov    rdi,rbx
    0x27adb1e: mov    rsi,rax
    0x27adb21: call   1f61dd0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>::Push(lua_State*, GameCore::Cache::Unit::Ability*)@plt>
    0x27adb26: mov    eax,0x1
    0x27adb2b: pop    rbx
    0x27adb2c: ret
    */
    xp2::unimplemented(0x27adb00);
}

// XP2 pending 0x27adb30
int32_t IUnit::lGetGreatPerson(lua_State * L) {
    /* XP2 assembly
    0x27adb30: push   rbx
    0x27adb31: mov    rbx,rdi
    0x27adb34: mov    esi,0x1
    0x27adb39: mov    edx,0x1
    0x27adb3e: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adb43: mov    rdi,rax
    0x27adb46: call   1ed4330 <GameCore::Cache::Unit::Instance::GetGreatPerson() const@plt>
    0x27adb4b: mov    rdi,rbx
    0x27adb4e: mov    rsi,rax
    0x27adb51: call   1fa40f0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>::Push(lua_State*, GameCore::Cache::Unit::GreatPerson*)@plt>
    0x27adb56: mov    eax,0x1
    0x27adb5b: pop    rbx
    0x27adb5c: ret
    */
    xp2::unimplemented(0x27adb30);
}

// XP2 pending 0x27adb60
int32_t IUnit::lGetTrade(lua_State * L) {
    /* XP2 assembly
    0x27adb60: push   rbx
    0x27adb61: mov    rbx,rdi
    0x27adb64: mov    esi,0x1
    0x27adb69: mov    edx,0x1
    0x27adb6e: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adb73: mov    rdi,rax
    0x27adb76: call   1f77c70 <GameCore::Cache::Unit::Instance::GetTrade() const@plt>
    0x27adb7b: mov    rdi,rbx
    0x27adb7e: mov    rsi,rax
    0x27adb81: call   1e68d20 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>::Push(lua_State*, GameCore::Cache::Unit::Trade*)@plt>
    0x27adb86: mov    eax,0x1
    0x27adb8b: pop    rbx
    0x27adb8c: ret
    */
    xp2::unimplemented(0x27adb60);
}

// XP2 pending 0x27adb90
int32_t IUnit::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x27adb90: push   r14
    0x27adb92: push   rbx
    0x27adb93: push   rax
    0x27adb94: mov    rbx,rdi
    0x27adb97: mov    esi,0x1
    0x27adb9c: mov    edx,0x1
    0x27adba1: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adba6: mov    r14,rsp
    0x27adba9: mov    rdi,r14
    0x27adbac: mov    rsi,rax
    0x27adbaf: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x27adbb4: mov    rdi,rbx
    0x27adbb7: mov    rsi,r14
    0x27adbba: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x27adbbf: mov    eax,0x1
    0x27adbc4: add    rsp,0x8
    0x27adbc8: pop    rbx
    0x27adbc9: pop    r14
    0x27adbcb: ret
    */
    xp2::unimplemented(0x27adb90);
}

// XP2 pending 0x27adbd0
int32_t IUnit::lGetType(lua_State * L) {
    /* XP2 assembly
    0x27adbd0: jmp    1fb9708 <GameCore::Cache::Lua::IUnit::lGetUnitType(lua_State*)@plt>
    */
    xp2::unimplemented(0x27adbd0);
}

// XP2 pending 0x27adbe0
int32_t IUnit::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x27adbe0: push   rbx
    0x27adbe1: mov    rbx,rdi
    0x27adbe4: mov    esi,0x1
    0x27adbe9: mov    edx,0x1
    0x27adbee: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adbf3: mov    rdi,rax
    0x27adbf6: call   1f0b3e0 <GameCore::Cache::Unit::Instance::GetProperties() const@plt>
    0x27adbfb: mov    esi,0x2
    0x27adc00: mov    rdi,rbx
    0x27adc03: mov    rdx,rax
    0x27adc06: pop    rbx
    0x27adc07: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    xp2::unimplemented(0x27adbe0);
}

// XP2 pending 0x27adc10
int32_t IUnit::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x27adc10: push   r15
    0x27adc12: push   r14
    0x27adc14: push   rbx
    0x27adc15: mov    r15,rdi
    0x27adc18: mov    esi,0x1
    0x27adc1d: mov    edx,0x1
    0x27adc22: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adc27: mov    rdi,rax
    0x27adc2a: call   1f0b3e0 <GameCore::Cache::Unit::Instance::GetProperties() const@plt>
    0x27adc2f: mov    r14,rax
    0x27adc32: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x27adc37: mov    rbx,QWORD PTR [rax]
    0x27adc3a: mov    ecx,0x1
    0x27adc3f: mov    rdi,rax
    0x27adc42: mov    rsi,r15
    0x27adc45: mov    rdx,r14
    0x27adc48: call   QWORD PTR [rbx+0xa8]
    0x27adc4e: mov    eax,0x1
    0x27adc53: pop    rbx
    0x27adc54: pop    r14
    0x27adc56: pop    r15
    0x27adc58: ret
    */
    xp2::unimplemented(0x27adc10);
}

// XP2 pending 0x27adc60
int32_t IUnit::lGetLootName(lua_State * L) {
    /* XP2 assembly
    0x27adc60: push   r14
    0x27adc62: push   rbx
    0x27adc63: sub    rsp,0x88
    0x27adc6a: mov    rbx,rdi
    0x27adc6d: mov    esi,0x1
    0x27adc72: mov    edx,0x1
    0x27adc77: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adc7c: lea    r14,[rsp+0x8]
    0x27adc81: mov    rdi,r14
    0x27adc84: mov    rsi,rax
    0x27adc87: call   1f49890 <GameCore::Cache::Unit::Instance::GetLootName() const@plt>
    0x27adc8c: mov    rdi,r14
    0x27adc8f: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27adc94: mov    rdi,rbx
    0x27adc97: mov    rsi,rax
    0x27adc9a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27adc9f: lea    rdi,[rsp+0x8]
    0x27adca4: call   1e2f960 <Localization::String::~String()@plt>
    0x27adca9: mov    eax,0x1
    0x27adcae: add    rsp,0x88
    0x27adcb5: pop    rbx
    0x27adcb6: pop    r14
    0x27adcb8: ret
    0x27adcb9: mov    rbx,rax
    0x27adcbc: lea    rdi,[rsp+0x8]
    0x27adcc1: call   1e2f960 <Localization::String::~String()@plt>
    0x27adcc6: mov    rdi,rbx
    0x27adcc9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27adc60);
}

// XP2 pending 0x27adcd0
int32_t IUnit::lGetPursuingSpyName(lua_State * L) {
    /* XP2 assembly
    0x27adcd0: push   r14
    0x27adcd2: push   rbx
    0x27adcd3: sub    rsp,0x88
    0x27adcda: mov    rbx,rdi
    0x27adcdd: mov    esi,0x1
    0x27adce2: mov    edx,0x1
    0x27adce7: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27adcec: lea    r14,[rsp+0x8]
    0x27adcf1: mov    rdi,r14
    0x27adcf4: mov    rsi,rax
    0x27adcf7: call   1ef65d0 <GameCore::Cache::Unit::Instance::GetPursuingSpyName() const@plt>
    0x27adcfc: mov    rdi,r14
    0x27adcff: call   1e68110 <Localization::String::toUTF8()@plt>
    0x27add04: mov    rdi,rbx
    0x27add07: mov    rsi,rax
    0x27add0a: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x27add0f: lea    rdi,[rsp+0x8]
    0x27add14: call   1e2f960 <Localization::String::~String()@plt>
    0x27add19: mov    eax,0x1
    0x27add1e: add    rsp,0x88
    0x27add25: pop    rbx
    0x27add26: pop    r14
    0x27add28: ret
    0x27add29: mov    rbx,rax
    0x27add2c: lea    rdi,[rsp+0x8]
    0x27add31: call   1e2f960 <Localization::String::~String()@plt>
    0x27add36: mov    rdi,rbx
    0x27add39: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27adcd0);
}

// XP2 pending 0x27add40
int32_t IUnit::lGetAirUnits(lua_State * L) {
    /* XP2 assembly
    0x27add40: push   rbp
    0x27add41: push   r15
    0x27add43: push   r14
    0x27add45: push   rbx
    0x27add46: sub    rsp,0x28
    0x27add4a: mov    r14,rdi
    0x27add4d: mov    esi,0x1
    0x27add52: mov    edx,0x1
    0x27add57: call   1ec8610 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x27add5c: mov    rbx,rax
    0x27add5f: lea    rbp,[rsp+0x8]
    0x27add64: mov    rdi,rbp
    0x27add67: call   1e722b0 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::vector()@plt>
    0x27add6c: mov    rdi,rbx
    0x27add6f: mov    rsi,rbp
    0x27add72: call   1f6ad80 <GameCore::Cache::Unit::Instance::GetAirUnits(eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>*) const@plt>
    0x27add77: movzx  esi,al
    0x27add7a: mov    rdi,r14
    0x27add7d: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x27add82: lea    rdi,[rsp+0x8]
    0x27add87: call   1e69200 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::size() const@plt>
    0x27add8c: xor    edx,edx
    0x27add8e: mov    rdi,r14
    0x27add91: mov    esi,eax
    0x27add93: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x27add98: lea    rbp,[rsp+0x8]
    0x27add9d: mov    rdi,rbp
    0x27adda0: call   1e69a00 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::begin()@plt>
    0x27adda5: mov    rbx,rax
    0x27adda8: mov    rdi,rbp
    0x27addab: call   1e4ef80 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::end()@plt>
    0x27addb0: cmp    rbx,rax
    0x27addb3: je     27addee
    0x27addb5: mov    ebp,0x1
    0x27addba: lea    r15,[rsp+0x8]
    0x27addbf: nop
    0x27addc0: mov    rsi,QWORD PTR [rbx]
    0x27addc3: mov    rdi,r14
    0x27addc6: call   1e80e50 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::Push(lua_State*, GameCore::Cache::Unit::Instance*)@plt>
    0x27addcb: mov    esi,0xfffffffe
    0x27addd0: mov    rdi,r14
    0x27addd3: mov    edx,ebp
    0x27addd5: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x27addda: add    ebp,0x1
    0x27adddd: add    rbx,0x8
    0x27adde1: mov    rdi,r15
    0x27adde4: call   1e4ef80 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::end()@plt>
    0x27adde9: cmp    rbx,rax
    0x27addec: jne    27addc0
    0x27addee: lea    rdi,[rsp+0x8]
    0x27addf3: call   1f8c980 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::~vector()@plt>
    0x27addf8: mov    eax,0x2
    0x27addfd: add    rsp,0x28
    0x27ade01: pop    rbx
    0x27ade02: pop    r14
    0x27ade04: pop    r15
    0x27ade06: pop    rbp
    0x27ade07: ret
    0x27ade08: jmp    27ade0a
    0x27ade0a: mov    rbx,rax
    0x27ade0d: lea    rdi,[rsp+0x8]
    0x27ade12: call   1f8c980 <eastl::vector<GameCore::Cache::Unit::Instance const*, eastl::allocator>::~vector()@plt>
    0x27ade17: mov    rdi,rbx
    0x27ade1a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27add40);
}

// Linux XP2 RVA 0x27ade20
IUnit::IUnit() = default;

// XP2 pending 0x27ade40
int32_t IUnit::lGetX(lua_State * L) {
    /* XP2 assembly
    0x27ade40: mov    rsi,QWORD PTR [rip+0x136e521]        # 3b1c368 <GameCore::Cache::Unit::Instance::GetX() const+0x136d3d8>
    0x27ade47: xor    edx,edx
    0x27ade49: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ade40);
}

// XP2 pending 0x27ade50
int32_t IUnit::lGetY(lua_State * L) {
    /* XP2 assembly
    0x27ade50: mov    rsi,QWORD PTR [rip+0x1365e81]        # 3b13cd8 <GameCore::Cache::Unit::Instance::GetY() const+0x1364d38>
    0x27ade57: xor    edx,edx
    0x27ade59: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ade50);
}

// XP2 pending 0x27ade60
int32_t IUnit::lGetID(lua_State * L) {
    /* XP2 assembly
    0x27ade60: mov    rsi,QWORD PTR [rip+0x1363bb1]        # 3b11a18 <GameCore::Cache::Unit::Instance::GetID() const+0x1387498>
    0x27ade67: xor    edx,edx
    0x27ade69: jmp    1e9d9b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ade60);
}

// XP2 pending 0x27ade70
int32_t IUnit::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x27ade70: mov    rsi,QWORD PTR [rip+0x136a989]        # 3b18800 <GameCore::Cache::Unit::Instance::GetOwner() const+0x138e160>
    0x27ade77: xor    edx,edx
    0x27ade79: jmp    1ec8f70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ade70);
}

// XP2 pending 0x27ade80
int32_t IUnit::lGetUnitType(lua_State * L) {
    /* XP2 assembly
    0x27ade80: mov    rsi,QWORD PTR [rip+0x13600f1]        # 3b0df78 <GameCore::Cache::Unit::Instance::GetUnitType() const+0x135eed8>
    0x27ade87: xor    edx,edx
    0x27ade89: jmp    1f1e2d0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::UnitTypes>(lua_State*, GameCore::UnitTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ade80);
}

// XP2 pending 0x27ade90
int32_t IUnit::lGetOriginalOwner(lua_State * L) {
    /* XP2 assembly
    0x27ade90: mov    rsi,QWORD PTR [rip+0x136ca29]        # 3b1a8c0 <GameCore::Cache::Unit::Instance::GetOriginalOwner() const+0x136b800>
    0x27ade97: xor    edx,edx
    0x27ade99: jmp    1ec8f70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ade90);
}

// XP2 pending 0x27adea0
int32_t IUnit::lIsAutomated(lua_State * L) {
    /* XP2 assembly
    0x27adea0: mov    rsi,QWORD PTR [rip+0x1361ef1]        # 3b0fd98 <GameCore::Cache::Unit::Instance::IsAutomated() const+0x1360c78>
    0x27adea7: xor    edx,edx
    0x27adea9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adea0);
}

// XP2 pending 0x27adeb0
int32_t IUnit::lIsDelayedDeath(lua_State * L) {
    /* XP2 assembly
    0x27adeb0: mov    rsi,QWORD PTR [rip+0x1368801]        # 3b166b8 <GameCore::Cache::Unit::Instance::IsDelayedDeath() const+0x13edf28>
    0x27adeb7: xor    edx,edx
    0x27adeb9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adeb0);
}

// XP2 pending 0x27adec0
int32_t IUnit::lIsDead(lua_State * L) {
    /* XP2 assembly
    0x27adec0: mov    rsi,QWORD PTR [rip+0x1366651]        # 3b14518 <GameCore::Cache::Unit::Instance::IsDead() const+0x13653e8>
    0x27adec7: xor    edx,edx
    0x27adec9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adec0);
}

// XP2 pending 0x27aded0
int32_t IUnit::lIsReadyToAutomate(lua_State * L) {
    /* XP2 assembly
    0x27aded0: mov    rsi,QWORD PTR [rip+0x1366b61]        # 3b14a38 <GameCore::Cache::Unit::Instance::IsReadyToAutomate() const+0x13658b8>
    0x27aded7: xor    edx,edx
    0x27aded9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27aded0);
}

// XP2 pending 0x27adee0
int32_t IUnit::lIsReadyToSelect(lua_State * L) {
    /* XP2 assembly
    0x27adee0: mov    rsi,QWORD PTR [rip+0x136b579]        # 3b19460 <GameCore::Cache::Unit::Instance::IsReadyToSelect() const+0x136a2d0>
    0x27adee7: xor    edx,edx
    0x27adee9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adee0);
}

// XP2 pending 0x27adef0
int32_t IUnit::lIsReadyToMove(lua_State * L) {
    /* XP2 assembly
    0x27adef0: mov    rsi,QWORD PTR [rip+0x13610d1]        # 3b0efc8 <GameCore::Cache::Unit::Instance::IsReadyToMove() const+0x135fe28>
    0x27adef7: xor    edx,edx
    0x27adef9: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adef0);
}

// XP2 pending 0x27adf00
int32_t IUnit::lIsCannotAttack(lua_State * L) {
    /* XP2 assembly
    0x27adf00: mov    rsi,QWORD PTR [rip+0x135eb59]        # 3b0ca60 <GameCore::Cache::Unit::Instance::IsCannotAttack() const+0x135d8b0>
    0x27adf07: xor    edx,edx
    0x27adf09: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adf00);
}

// XP2 pending 0x27adf10
int32_t IUnit::lIsEmbarked(lua_State * L) {
    /* XP2 assembly
    0x27adf10: mov    rsi,QWORD PTR [rip+0x1369801]        # 3b17718 <GameCore::Cache::Unit::Instance::IsEmbarked() const+0x1368558>
    0x27adf17: xor    edx,edx
    0x27adf19: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adf10);
}

// XP2 pending 0x27adf20
int32_t IUnit::lIsHuman(lua_State * L) {
    /* XP2 assembly
    0x27adf20: mov    rsi,QWORD PTR [rip+0x135a351]        # 3b08278 <GameCore::Cache::Unit::Instance::IsHuman() const+0x1302a58>
    0x27adf27: xor    edx,edx
    0x27adf29: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adf20);
}

// XP2 pending 0x27adf30
int32_t IUnit::lHasPendingOperations(lua_State * L) {
    /* XP2 assembly
    0x27adf30: mov    rsi,QWORD PTR [rip+0x135d369]        # 3b0b2a0 <GameCore::Cache::Unit::Instance::HasPendingOperations() const+0x135c0d0>
    0x27adf37: xor    edx,edx
    0x27adf39: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adf30);
}

// XP2 pending 0x27adf40
int32_t IUnit::lHasMovedIntoZOC(lua_State * L) {
    /* XP2 assembly
    0x27adf40: mov    rsi,QWORD PTR [rip+0x13589e9]        # 3b06930 <GameCore::Cache::Unit::Instance::HasMovedIntoZOC() const+0x1357750>
    0x27adf47: xor    edx,edx
    0x27adf49: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adf40);
}

// XP2 pending 0x27adf50
int32_t IUnit::lHasHiddenVisibility(lua_State * L) {
    /* XP2 assembly
    0x27adf50: mov    rsi,QWORD PTR [rip+0x136c0c9]        # 3b1a020 <GameCore::Cache::Unit::Instance::HasHiddenVisibility() const+0x136ae30>
    0x27adf57: xor    edx,edx
    0x27adf59: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adf50);
}

// XP2 pending 0x27adf60
int32_t IUnit::lIgnoresZOC(lua_State * L) {
    /* XP2 assembly
    0x27adf60: mov    rsi,QWORD PTR [rip+0x1367dc1]        # 3b15d28 <GameCore::Cache::Unit::Instance::IgnoresZOC() const+0x1366b28>
    0x27adf67: xor    edx,edx
    0x27adf69: jmp    1f11150 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adf60);
}

// XP2 pending 0x27adf70
int32_t IUnit::lGetCombat(lua_State * L) {
    /* XP2 assembly
    0x27adf70: mov    rsi,QWORD PTR [rip+0x136fd81]        # 3b1dcf8 <GameCore::Cache::Unit::Instance::GetCombat() const+0x136eae8>
    0x27adf77: xor    edx,edx
    0x27adf79: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adf70);
}

// XP2 pending 0x27adf80
int32_t IUnit::lGetRangedCombat(lua_State * L) {
    /* XP2 assembly
    0x27adf80: mov    rsi,QWORD PTR [rip+0x136b0b1]        # 3b19038 <GameCore::Cache::Unit::Instance::GetRangedCombat() const+0x1369e18>
    0x27adf87: xor    edx,edx
    0x27adf89: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adf80);
}

// XP2 pending 0x27adf90
int32_t IUnit::lGetBombardCombat(lua_State * L) {
    /* XP2 assembly
    0x27adf90: mov    rsi,QWORD PTR [rip+0x1358139]        # 3b060d0 <GameCore::Cache::Unit::Instance::GetBombardCombat() const+0x1356ea0>
    0x27adf97: xor    edx,edx
    0x27adf99: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adf90);
}

// XP2 pending 0x27adfa0
int32_t IUnit::lGetAntiAirCombat(lua_State * L) {
    /* XP2 assembly
    0x27adfa0: mov    rsi,QWORD PTR [rip+0x1365811]        # 3b137b8 <GameCore::Cache::Unit::Instance::GetAntiAirCombat() const+0x1364578>
    0x27adfa7: xor    edx,edx
    0x27adfa9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adfa0);
}

// XP2 pending 0x27adfb0
int32_t IUnit::lGetRange(lua_State * L) {
    /* XP2 assembly
    0x27adfb0: mov    rsi,QWORD PTR [rip+0x135ff31]        # 3b0dee8 <GameCore::Cache::Unit::Instance::GetRange() const+0x135ec98>
    0x27adfb7: xor    edx,edx
    0x27adfb9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adfb0);
}

// XP2 pending 0x27adfc0
int32_t IUnit::lGetDamage(lua_State * L) {
    /* XP2 assembly
    0x27adfc0: mov    rsi,QWORD PTR [rip+0x13616f9]        # 3b0f6c0 <GameCore::Cache::Unit::Instance::GetDamage() const+0x1360560>
    0x27adfc7: xor    edx,edx
    0x27adfc9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adfc0);
}

// XP2 pending 0x27adfd0
int32_t IUnit::lGetMaxDamage(lua_State * L) {
    /* XP2 assembly
    0x27adfd0: mov    rsi,QWORD PTR [rip+0x1363859]        # 3b11830 <GameCore::Cache::Unit::Instance::GetMaxDamage() const+0x13626c0>
    0x27adfd7: xor    edx,edx
    0x27adfd9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adfd0);
}

// XP2 pending 0x27adfe0
int32_t IUnit::lGetMaxMoves(lua_State * L) {
    /* XP2 assembly
    0x27adfe0: mov    rsi,QWORD PTR [rip+0x135a5d9]        # 3b085c0 <GameCore::Cache::Unit::Instance::GetMaxMoves() const+0x1359360>
    0x27adfe7: xor    edx,edx
    0x27adfe9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adfe0);
}

// XP2 pending 0x27adff0
int32_t IUnit::lGetMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x27adff0: mov    rsi,QWORD PTR [rip+0x1358fa1]        # 3b06f98 <GameCore::Cache::Unit::Instance::GetMovesRemaining() const+0x1357cc8>
    0x27adff7: xor    edx,edx
    0x27adff9: jmp    1f10640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27adff0);
}

// XP2 pending 0x27ae000
int32_t IUnit::lGetMovementMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x27ae000: mov    rsi,QWORD PTR [rip+0x1362db9]        # 3b10dc0 <GameCore::Cache::Unit::Instance::GetMovementMovesRemaining() const+0x1361ad0>
    0x27ae007: xor    edx,edx
    0x27ae009: jmp    1f10640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae000);
}

// XP2 pending 0x27ae010
int32_t IUnit::lGetFormationMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x27ae010: mov    rsi,QWORD PTR [rip+0x136ba89]        # 3b19aa0 <GameCore::Cache::Unit::Instance::GetFormationMovesRemaining() const+0x136a790>
    0x27ae017: xor    edx,edx
    0x27ae019: jmp    1f10640 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae010);
}

// XP2 pending 0x27ae020
int32_t IUnit::lGetAttacksRemaining(lua_State * L) {
    /* XP2 assembly
    0x27ae020: mov    rsi,QWORD PTR [rip+0x136be61]        # 3b19e88 <GameCore::Cache::Unit::Instance::GetAttacksRemaining() const+0x136ab58>
    0x27ae027: xor    edx,edx
    0x27ae029: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae020);
}

// XP2 pending 0x27ae030
int32_t IUnit::lGetFormationMaxMoves(lua_State * L) {
    /* XP2 assembly
    0x27ae030: mov    rsi,QWORD PTR [rip+0x135c5e1]        # 3b0a618 <GameCore::Cache::Unit::Instance::GetFormationMaxMoves() const+0x135b2d8>
    0x27ae037: xor    edx,edx
    0x27ae039: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae030);
}

// XP2 pending 0x27ae040
int32_t IUnit::lGetBuildCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae040: mov    rsi,QWORD PTR [rip+0x135a259]        # 3b082a0 <GameCore::Cache::Unit::Instance::GetBuildCharges() const+0x1358f50>
    0x27ae047: xor    edx,edx
    0x27ae049: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae040);
}

// XP2 pending 0x27ae050
int32_t IUnit::lGetDisasterCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae050: mov    rsi,QWORD PTR [rip+0x1371811]        # 3b1f868 <GameCore::Cache::Unit::Instance::GetDisasterCharges() const+0x1370508>
    0x27ae057: xor    edx,edx
    0x27ae059: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae050);
}

// XP2 pending 0x27ae060
int32_t IUnit::lGetParkCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae060: mov    rsi,QWORD PTR [rip+0x13597c1]        # 3b07828 <GameCore::Cache::Unit::Instance::GetParkCharges() const+0x13584b8>
    0x27ae067: xor    edx,edx
    0x27ae069: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae060);
}

// XP2 pending 0x27ae070
int32_t IUnit::lGetSpreadCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae070: mov    rsi,QWORD PTR [rip+0x136a4f1]        # 3b18568 <GameCore::Cache::Unit::Instance::GetSpreadCharges() const+0x13691e8>
    0x27ae077: xor    edx,edx
    0x27ae079: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae070);
}

// XP2 pending 0x27ae080
int32_t IUnit::lGetReligiousHealCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae080: mov    rsi,QWORD PTR [rip+0x13731d1]        # 3b21258 <GameCore::Cache::Unit::Instance::GetReligiousHealCharges() const+0x1371ec8>
    0x27ae087: xor    edx,edx
    0x27ae089: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae080);
}

// XP2 pending 0x27ae090
int32_t IUnit::lGetActionCharges(lua_State * L) {
    /* XP2 assembly
    0x27ae090: mov    rsi,QWORD PTR [rip+0x13609a1]        # 3b0ea38 <GameCore::Cache::Unit::Instance::GetActionCharges() const+0x135f698>
    0x27ae097: xor    edx,edx
    0x27ae099: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae090);
}

// XP2 pending 0x27ae0a0
int32_t IUnit::lGetReligiousStrength(lua_State * L) {
    /* XP2 assembly
    0x27ae0a0: mov    rsi,QWORD PTR [rip+0x1362149]        # 3b101f0 <GameCore::Cache::Unit::Instance::GetReligiousStrength() const+0x1360e40>
    0x27ae0a7: xor    edx,edx
    0x27ae0a9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae0a0);
}

// XP2 pending 0x27ae0b0
int32_t IUnit::lGetReligionType(lua_State * L) {
    /* XP2 assembly
    0x27ae0b0: mov    rsi,QWORD PTR [rip+0x13732c9]        # 3b21380 <GameCore::Cache::Unit::Instance::GetReligionType() const+0x1371f70>
    0x27ae0b7: xor    edx,edx
    0x27ae0b9: jmp    1e89a40 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, GameCore::ReligionTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae0b0);
}

// XP2 pending 0x27ae0c0
int32_t IUnit::lGetFortifyTurns(lua_State * L) {
    /* XP2 assembly
    0x27ae0c0: mov    rsi,QWORD PTR [rip+0x1367d99]        # 3b15e60 <GameCore::Cache::Unit::Instance::GetFortifyTurns() const+0x1366a40>
    0x27ae0c7: xor    edx,edx
    0x27ae0c9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae0c0);
}

// XP2 pending 0x27ae0d0
int32_t IUnit::lGetFormationUnitCount(lua_State * L) {
    /* XP2 assembly
    0x27ae0d0: mov    rsi,QWORD PTR [rip+0x13669f1]        # 3b14ac8 <GameCore::Cache::Unit::Instance::GetFormationUnitCount() const+0x130f278>
    0x27ae0d7: xor    edx,edx
    0x27ae0d9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae0d0);
}

// XP2 pending 0x27ae0e0
int32_t IUnit::lGetFormationID(lua_State * L) {
    /* XP2 assembly
    0x27ae0e0: mov    rsi,QWORD PTR [rip+0x136ae39]        # 3b18f20 <GameCore::Cache::Unit::Instance::GetFormationID() const+0x1313690>
    0x27ae0e7: xor    edx,edx
    0x27ae0e9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae0e0);
}

// XP2 pending 0x27ae0f0
int32_t IUnit::lGetHeroClassType(lua_State * L) {
    /* XP2 assembly
    0x27ae0f0: mov    rsi,QWORD PTR [rip+0x1359e39]        # 3b07f30 <GameCore::Cache::Unit::Instance::GetHeroClassType() const+0x1302660>
    0x27ae0f7: xor    edx,edx
    0x27ae0f9: jmp    1e96aa0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::HeroClassTypes>(lua_State*, GameCore::HeroClassTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae0f0);
}

// XP2 pending 0x27ae100
int32_t IUnit::lGetName(lua_State * L) {
    /* XP2 assembly
    0x27ae100: mov    rsi,QWORD PTR [rip+0x13668f1]        # 3b149f8 <GameCore::Cache::Unit::Instance::GetName() const+0x1365528>
    0x27ae107: xor    edx,edx
    0x27ae109: jmp    1f586f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae100);
}

// XP2 pending 0x27ae110
int32_t IUnit::lGetMilitaryFormation(lua_State * L) {
    /* XP2 assembly
    0x27ae110: mov    rsi,QWORD PTR [rip+0x1367dc9]        # 3b15ee0 <GameCore::Cache::Unit::Instance::GetMilitaryFormation() const+0x13669b0>
    0x27ae117: xor    edx,edx
    0x27ae119: jmp    1e86c30 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::MilitaryFormationTypes>(lua_State*, GameCore::MilitaryFormationTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae110);
}

// XP2 pending 0x27ae120
int32_t IUnit::lGetFormationClass(lua_State * L) {
    /* XP2 assembly
    0x27ae120: mov    rsi,QWORD PTR [rip+0x135daa9]        # 3b0bbd0 <GameCore::Cache::Unit::Instance::GetFormationClass() const+0x135c630>
    0x27ae127: xor    edx,edx
    0x27ae129: jmp    1ea9810 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::FormationClassTypes>(lua_State*, GameCore::FormationClassTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae120);
}

// XP2 pending 0x27ae130
int32_t IUnit::lGetUpgradeCost(lua_State * L) {
    /* XP2 assembly
    0x27ae130: mov    rsi,QWORD PTR [rip+0x1360509]        # 3b0e640 <GameCore::Cache::Unit::Instance::GetUpgradeCost() const+0x135f080>
    0x27ae137: xor    edx,edx
    0x27ae139: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae130);
}

// XP2 pending 0x27ae140
int32_t IUnit::lGetGreatWorkIndex(lua_State * L) {
    /* XP2 assembly
    0x27ae140: mov    rsi,QWORD PTR [rip+0x1366b49]        # 3b14c90 <GameCore::Cache::Unit::Instance::GetGreatWorkIndex() const+0x13656c0>
    0x27ae147: xor    edx,edx
    0x27ae149: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae140);
}

// XP2 pending 0x27ae150
int32_t IUnit::lGetArchaeologyHomeCity(lua_State * L) {
    /* XP2 assembly
    0x27ae150: mov    rsi,QWORD PTR [rip+0x135d0a1]        # 3b0b1f8 <GameCore::Cache::Unit::Instance::GetArchaeologyHomeCity() const+0x135bc18>
    0x27ae157: xor    edx,edx
    0x27ae159: jmp    1e9d9b0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<unsigned int>(lua_State*, unsigned int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae150);
}

// XP2 pending 0x27ae160
int32_t IUnit::lGetSpyOperation(lua_State * L) {
    /* XP2 assembly
    0x27ae160: mov    rsi,QWORD PTR [rip+0x1369529]        # 3b17690 <GameCore::Cache::Unit::Instance::GetSpyOperation() const+0x1368050>
    0x27ae167: xor    edx,edx
    0x27ae169: jmp    1ec03f0 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::UnitOperationTypes>(lua_State*, GameCore::UnitOperationTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae160);
}

// XP2 pending 0x27ae170
int32_t IUnit::lGetSpyOperationEndTurn(lua_State * L) {
    /* XP2 assembly
    0x27ae170: mov    rsi,QWORD PTR [rip+0x13671f1]        # 3b15368 <GameCore::Cache::Unit::Instance::GetSpyOperationEndTurn() const+0x1365d08>
    0x27ae177: xor    edx,edx
    0x27ae179: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae170);
}

// XP2 pending 0x27ae180
int32_t IUnit::lGetAirSlots(lua_State * L) {
    /* XP2 assembly
    0x27ae180: mov    rsi,QWORD PTR [rip+0x135ba51]        # 3b09bd8 <GameCore::Cache::Unit::Instance::GetAirSlots() const+0x135a568>
    0x27ae187: xor    edx,edx
    0x27ae189: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae180);
}

// XP2 pending 0x27ae190
int32_t IUnit::lGetBarbarianTargetPlayer(lua_State * L) {
    /* XP2 assembly
    0x27ae190: mov    rsi,QWORD PTR [rip+0x1372b51]        # 3b20ce8 <GameCore::Cache::Unit::Instance::GetBarbarianTargetPlayer() const+0x1371668>
    0x27ae197: xor    edx,edx
    0x27ae199: jmp    1ec8f70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae190);
}

// XP2 pending 0x27ae1a0
int32_t IUnit::lGetBarbarianTribeIndex(lua_State * L) {
    /* XP2 assembly
    0x27ae1a0: mov    rsi,QWORD PTR [rip+0x1361d49]        # 3b0fef0 <GameCore::Cache::Unit::Instance::GetBarbarianTribeIndex() const+0x130a570>
    0x27ae1a7: xor    edx,edx
    0x27ae1a9: jmp    1f9c160 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x27ae1a0);
}

// Linux XP2 RVA 0x276ff50
const char* IUnit::GetTypeName() { return "CacheUnit"; }

// Linux XP2 RVA 0x27ace00
void IUnit::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
