#include "GameCore/Lua/IUnit.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce1050
void IUnit::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetX", lGetX);
    GameCore::Lua::detail::setMethod(L, t, "GetY", lGetY);
    GameCore::Lua::detail::setMethod(L, t, "GetType", lGetType);
    GameCore::Lua::detail::setMethod(L, t, "GetTypeHash", lGetTypeHash);
    GameCore::Lua::detail::setMethod(L, t, "GetLocation", lGetLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetOwner", lGetOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetOriginalOwner", lGetOriginalOwner);
    GameCore::Lua::detail::setMethod(L, t, "GetDamage", lGetDamage);
    GameCore::Lua::detail::setMethod(L, t, "ChangeDamage", lChangeDamage);
    GameCore::Lua::detail::setMethod(L, t, "SetDamage", lSetDamage);
    GameCore::Lua::detail::setMethod(L, t, "GetMaxDamage", lGetMaxDamage);
    GameCore::Lua::detail::setMethod(L, t, "GetMaxMoves", lGetMaxMoves);
    GameCore::Lua::detail::setMethod(L, t, "GetComponentID", lGetComponentID);
    GameCore::Lua::detail::setMethod(L, t, "GetExtraMoves", lGetExtraMoves);
    GameCore::Lua::detail::setMethod(L, t, "ChangeExtraMoves", lChangeExtraMoves);
    GameCore::Lua::detail::setMethod(L, t, "GetMovesRemaining", lGetMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "ChangeMovesRemaining", lChangeMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetName", lGetName);
    GameCore::Lua::detail::setMethod(L, t, "GetDomain", lGetDomain);
    GameCore::Lua::detail::setMethod(L, t, "GetExperience", lGetExperience);
    GameCore::Lua::detail::setMethod(L, t, "SetFortifyTurns", lSetFortifyTurns);
    GameCore::Lua::detail::setMethod(L, t, "GetFortifyTurns", lGetFortifyTurns);
    GameCore::Lua::detail::setMethod(L, t, "GetUpgradeCost", lGetUpgradeCost);
    GameCore::Lua::detail::setMethod(L, t, "IsGreatPerson", lIsGreatPerson);
    GameCore::Lua::detail::setMethod(L, t, "IsDelayedDeath", lIsDelayedDeath);
    GameCore::Lua::detail::setMethod(L, t, "IsDead", lIsDead);
    GameCore::Lua::detail::setMethod(L, t, "IsReadyToAutomate", lIsReadyToAutomate);
    GameCore::Lua::detail::setMethod(L, t, "IsReadyToSelect", lIsReadyToSelect);
    GameCore::Lua::detail::setMethod(L, t, "IsReadyToMove", lIsReadyToMove);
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
    GameCore::Lua::detail::setMethod(L, t, "GetMovementMovesRemaining", lGetMovementMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationMovesRemaining", lGetFormationMovesRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetAttacksRemaining", lGetAttacksRemaining);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationMaxMoves", lGetFormationMaxMoves);
    GameCore::Lua::detail::setMethod(L, t, "GetBuildCharges", lGetBuildCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetDisasterCharges", lGetDisasterCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetParkCharges", lGetParkCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetActionCharges", lGetActionCharges);
    GameCore::Lua::detail::setMethod(L, t, "SetActionCharges", lSetActionCharges);
    GameCore::Lua::detail::setMethod(L, t, "ChangeActionCharges", lChangeActionCharges);
    GameCore::Lua::detail::setMethod(L, t, "IsHero", lIsHero);
    GameCore::Lua::detail::setMethod(L, t, "GetHeroClassType", lGetHeroClassType);
    GameCore::Lua::detail::setMethod(L, t, "GetMilitaryFormation", lGetMilitaryFormation);
    GameCore::Lua::detail::setMethod(L, t, "SetMilitaryFormation", lSetMilitaryFormation);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationClass", lGetFormationClass);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationUnitCount", lGetFormationUnitCount);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationID", lGetFormationID);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationUnits", lGetFormationUnits);
    GameCore::Lua::detail::setMethod(L, t, "GetFormationUnitIDs", lGetFormationUnitIDs);
    GameCore::Lua::detail::setMethod(L, t, "GetReligion", lGetReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetAbility", lGetAbility);
    GameCore::Lua::detail::setMethod(L, t, "GetGreatPerson", lGetGreatPerson);
    GameCore::Lua::detail::setMethod(L, t, "GetProperty", lGetProperty);
    GameCore::Lua::detail::setMethod(L, t, "GetProperties", lGetProperties);
    GameCore::Lua::detail::setMethod(L, t, "SetProperty", lSetProperty);
    GameCore::Lua::detail::setMethod(L, t, "GetOperationType", lGetOperationType);
    GameCore::Lua::detail::setMethod(L, t, "GetOperationParameter", lGetOperationParameter);
    GameCore::Lua::detail::setMethod(L, t, "GetParentID", lGetParentID);
    GameCore::Lua::detail::setMethod(L, t, "GetChildIDs", lGetChildIDs);
}

// XP2 pending 0x2ce1c70
int32_t IUnit::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2ce1c70: push   rbx
    0x2ce1c71: mov    rbx,rdi
    0x2ce1c74: mov    esi,0x1
    0x2ce1c79: mov    edx,0x1
    0x2ce1c7e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1c83: mov    rdi,rax
    0x2ce1c86: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2ce1c8b: mov    rdi,rbx
    0x2ce1c8e: mov    esi,eax
    0x2ce1c90: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1c95: mov    eax,0x1
    0x2ce1c9a: pop    rbx
    0x2ce1c9b: ret
    */
    xp2::unimplemented(0x2ce1c70);
}

// XP2 pending 0x2ce1ca0
int32_t IUnit::lGetX(lua_State * L) {
    /* XP2 assembly
    0x2ce1ca0: push   rbx
    0x2ce1ca1: mov    rbx,rdi
    0x2ce1ca4: mov    esi,0x1
    0x2ce1ca9: mov    edx,0x1
    0x2ce1cae: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1cb3: mov    rdi,rax
    0x2ce1cb6: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2ce1cbb: mov    rdi,rbx
    0x2ce1cbe: mov    esi,eax
    0x2ce1cc0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1cc5: mov    eax,0x1
    0x2ce1cca: pop    rbx
    0x2ce1ccb: ret
    */
    xp2::unimplemented(0x2ce1ca0);
}

// XP2 pending 0x2ce1cd0
int32_t IUnit::lGetY(lua_State * L) {
    /* XP2 assembly
    0x2ce1cd0: push   rbx
    0x2ce1cd1: mov    rbx,rdi
    0x2ce1cd4: mov    esi,0x1
    0x2ce1cd9: mov    edx,0x1
    0x2ce1cde: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1ce3: mov    rdi,rax
    0x2ce1ce6: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2ce1ceb: mov    rdi,rbx
    0x2ce1cee: mov    esi,eax
    0x2ce1cf0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1cf5: mov    eax,0x1
    0x2ce1cfa: pop    rbx
    0x2ce1cfb: ret
    */
    xp2::unimplemented(0x2ce1cd0);
}

// XP2 pending 0x2ce1d00
int32_t IUnit::lGetType(lua_State * L) {
    /* XP2 assembly
    0x2ce1d00: push   rbx
    0x2ce1d01: mov    rbx,rdi
    0x2ce1d04: mov    esi,0x1
    0x2ce1d09: mov    edx,0x1
    0x2ce1d0e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1d13: mov    rdi,rax
    0x2ce1d16: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2ce1d1b: mov    rdi,rbx
    0x2ce1d1e: mov    esi,eax
    0x2ce1d20: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1d25: mov    eax,0x1
    0x2ce1d2a: pop    rbx
    0x2ce1d2b: ret
    */
    xp2::unimplemented(0x2ce1d00);
}

// XP2 pending 0x2ce1d30
int32_t IUnit::lGetTypeHash(lua_State * L) {
    /* XP2 assembly
    0x2ce1d30: push   r15
    0x2ce1d32: push   r14
    0x2ce1d34: push   rbx
    0x2ce1d35: mov    r14,rdi
    0x2ce1d38: mov    esi,0x1
    0x2ce1d3d: mov    edx,0x1
    0x2ce1d42: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1d47: mov    rbx,rax
    0x2ce1d4a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2ce1d4f: mov    r15,rax
    0x2ce1d52: mov    rdi,rbx
    0x2ce1d55: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x2ce1d5a: mov    rdi,r15
    0x2ce1d5d: mov    esi,eax
    0x2ce1d5f: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x2ce1d64: mov    rdi,rax
    0x2ce1d67: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x2ce1d6c: mov    rdi,r14
    0x2ce1d6f: mov    esi,eax
    0x2ce1d71: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1d76: mov    eax,0x1
    0x2ce1d7b: pop    rbx
    0x2ce1d7c: pop    r14
    0x2ce1d7e: pop    r15
    0x2ce1d80: ret
    */
    xp2::unimplemented(0x2ce1d30);
}

// XP2 pending 0x2ce1d90
int32_t IUnit::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2ce1d90: push   rbx
    0x2ce1d91: mov    rbx,rdi
    0x2ce1d94: mov    esi,0x1
    0x2ce1d99: mov    edx,0x1
    0x2ce1d9e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1da3: mov    rdi,rax
    0x2ce1da6: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2ce1dab: mov    rdi,rbx
    0x2ce1dae: mov    rsi,rax
    0x2ce1db1: call   1f65ab0 <Lua::Details::Push(lua_State*, GameCore::PlotCoord const&)@plt>
    0x2ce1db6: mov    eax,0x1
    0x2ce1dbb: pop    rbx
    0x2ce1dbc: ret
    */
    xp2::unimplemented(0x2ce1d90);
}

// XP2 pending 0x2ce1dc0
int32_t IUnit::lGetOwner(lua_State * L) {
    /* XP2 assembly
    0x2ce1dc0: push   rbx
    0x2ce1dc1: mov    rbx,rdi
    0x2ce1dc4: mov    esi,0x1
    0x2ce1dc9: mov    edx,0x1
    0x2ce1dce: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1dd3: mov    rdi,rax
    0x2ce1dd6: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2ce1ddb: mov    rdi,rbx
    0x2ce1dde: mov    esi,eax
    0x2ce1de0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1de5: mov    eax,0x1
    0x2ce1dea: pop    rbx
    0x2ce1deb: ret
    */
    xp2::unimplemented(0x2ce1dc0);
}

// XP2 pending 0x2ce1df0
int32_t IUnit::lGetOriginalOwner(lua_State * L) {
    /* XP2 assembly
    0x2ce1df0: push   rbx
    0x2ce1df1: mov    rbx,rdi
    0x2ce1df4: mov    esi,0x1
    0x2ce1df9: mov    edx,0x1
    0x2ce1dfe: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1e03: mov    rdi,rax
    0x2ce1e06: call   1f7e020 <GameCore::Unit::IInstance::GetOriginalOwner() const@plt>
    0x2ce1e0b: mov    rdi,rbx
    0x2ce1e0e: mov    esi,eax
    0x2ce1e10: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1e15: mov    eax,0x1
    0x2ce1e1a: pop    rbx
    0x2ce1e1b: ret
    */
    xp2::unimplemented(0x2ce1df0);
}

// XP2 pending 0x2ce1e20
int32_t IUnit::lGetDamage(lua_State * L) {
    /* XP2 assembly
    0x2ce1e20: push   rbx
    0x2ce1e21: mov    rbx,rdi
    0x2ce1e24: mov    esi,0x1
    0x2ce1e29: mov    edx,0x1
    0x2ce1e2e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1e33: mov    rdi,rax
    0x2ce1e36: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x2ce1e3b: mov    rdi,rbx
    0x2ce1e3e: mov    esi,eax
    0x2ce1e40: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1e45: mov    eax,0x1
    0x2ce1e4a: pop    rbx
    0x2ce1e4b: ret
    */
    xp2::unimplemented(0x2ce1e20);
}

// XP2 pending 0x2ce1e50
int32_t IUnit::lChangeDamage(lua_State * L) {
    /* XP2 assembly
    0x2ce1e50: push   r14
    0x2ce1e52: push   rbx
    0x2ce1e53: push   rax
    0x2ce1e54: mov    rbx,rdi
    0x2ce1e57: mov    esi,0x1
    0x2ce1e5c: mov    edx,0x1
    0x2ce1e61: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1e66: mov    r14,rax
    0x2ce1e69: mov    esi,0x2
    0x2ce1e6e: mov    rdi,rbx
    0x2ce1e71: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce1e76: mov    rdi,r14
    0x2ce1e79: mov    esi,eax
    0x2ce1e7b: call   1f8ac00 <GameCore::Unit::Instance::ChangeDamage(int)@plt>
    0x2ce1e80: xor    eax,eax
    0x2ce1e82: add    rsp,0x8
    0x2ce1e86: pop    rbx
    0x2ce1e87: pop    r14
    0x2ce1e89: ret
    */
    xp2::unimplemented(0x2ce1e50);
}

// XP2 pending 0x2ce1e90
int32_t IUnit::lSetDamage(lua_State * L) {
    /* XP2 assembly
    0x2ce1e90: push   r14
    0x2ce1e92: push   rbx
    0x2ce1e93: push   rax
    0x2ce1e94: mov    rbx,rdi
    0x2ce1e97: mov    esi,0x1
    0x2ce1e9c: mov    edx,0x1
    0x2ce1ea1: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1ea6: mov    r14,rax
    0x2ce1ea9: mov    esi,0x2
    0x2ce1eae: mov    rdi,rbx
    0x2ce1eb1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce1eb6: mov    rdi,r14
    0x2ce1eb9: mov    esi,eax
    0x2ce1ebb: call   1f4c960 <GameCore::Unit::Instance::SetDamage(int)@plt>
    0x2ce1ec0: xor    eax,eax
    0x2ce1ec2: add    rsp,0x8
    0x2ce1ec6: pop    rbx
    0x2ce1ec7: pop    r14
    0x2ce1ec9: ret
    */
    xp2::unimplemented(0x2ce1e90);
}

// XP2 pending 0x2ce1ed0
int32_t IUnit::lGetMaxDamage(lua_State * L) {
    /* XP2 assembly
    0x2ce1ed0: push   rbx
    0x2ce1ed1: mov    rbx,rdi
    0x2ce1ed4: mov    esi,0x1
    0x2ce1ed9: mov    edx,0x1
    0x2ce1ede: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1ee3: mov    rdi,rax
    0x2ce1ee6: call   1f5a5b0 <GameCore::Unit::Instance::GetMaxDamage() const@plt>
    0x2ce1eeb: mov    rdi,rbx
    0x2ce1eee: mov    esi,eax
    0x2ce1ef0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1ef5: mov    eax,0x1
    0x2ce1efa: pop    rbx
    0x2ce1efb: ret
    */
    xp2::unimplemented(0x2ce1ed0);
}

// XP2 pending 0x2ce1f00
int32_t IUnit::lGetMaxMoves(lua_State * L) {
    /* XP2 assembly
    0x2ce1f00: push   rbx
    0x2ce1f01: mov    rbx,rdi
    0x2ce1f04: mov    esi,0x1
    0x2ce1f09: mov    edx,0x1
    0x2ce1f0e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1f13: mov    rdi,rax
    0x2ce1f16: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x2ce1f1b: mov    rdi,rbx
    0x2ce1f1e: mov    esi,eax
    0x2ce1f20: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1f25: mov    eax,0x1
    0x2ce1f2a: pop    rbx
    0x2ce1f2b: ret
    */
    xp2::unimplemented(0x2ce1f00);
}

// XP2 pending 0x2ce1f30
int32_t IUnit::lGetComponentID(lua_State * L) {
    /* XP2 assembly
    0x2ce1f30: push   r14
    0x2ce1f32: push   rbx
    0x2ce1f33: push   rax
    0x2ce1f34: mov    rbx,rdi
    0x2ce1f37: mov    esi,0x1
    0x2ce1f3c: mov    edx,0x1
    0x2ce1f41: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1f46: mov    r14,rsp
    0x2ce1f49: mov    rdi,r14
    0x2ce1f4c: mov    rsi,rax
    0x2ce1f4f: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce1f54: mov    rdi,rbx
    0x2ce1f57: mov    rsi,r14
    0x2ce1f5a: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2ce1f5f: mov    eax,0x1
    0x2ce1f64: add    rsp,0x8
    0x2ce1f68: pop    rbx
    0x2ce1f69: pop    r14
    0x2ce1f6b: ret
    */
    xp2::unimplemented(0x2ce1f30);
}

// XP2 pending 0x2ce1f70
int32_t IUnit::lGetExtraMoves(lua_State * L) {
    /* XP2 assembly
    0x2ce1f70: push   rbx
    0x2ce1f71: mov    rbx,rdi
    0x2ce1f74: mov    esi,0x1
    0x2ce1f79: mov    edx,0x1
    0x2ce1f7e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1f83: mov    rdi,rax
    0x2ce1f86: call   1f2eec0 <GameCore::Unit::Instance::GetMovementModifiers() const@plt>
    0x2ce1f8b: mov    rdi,rax
    0x2ce1f8e: call   1e47250 <GameCore::Unit::MovementModifiers::GetExtraMoves() const@plt>
    0x2ce1f93: mov    rdi,rbx
    0x2ce1f96: mov    esi,eax
    0x2ce1f98: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce1f9d: mov    eax,0x1
    0x2ce1fa2: pop    rbx
    0x2ce1fa3: ret
    */
    xp2::unimplemented(0x2ce1f70);
}

// XP2 pending 0x2ce1fb0
int32_t IUnit::lChangeExtraMoves(lua_State * L) {
    /* XP2 assembly
    0x2ce1fb0: push   r14
    0x2ce1fb2: push   rbx
    0x2ce1fb3: push   rax
    0x2ce1fb4: mov    rbx,rdi
    0x2ce1fb7: mov    esi,0x1
    0x2ce1fbc: mov    edx,0x1
    0x2ce1fc1: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce1fc6: mov    r14,rax
    0x2ce1fc9: mov    esi,0x2
    0x2ce1fce: mov    rdi,rbx
    0x2ce1fd1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce1fd6: mov    ebx,eax
    0x2ce1fd8: mov    rdi,r14
    0x2ce1fdb: call   1f4fdc0 <GameCore::Unit::Instance::EditMovementModifiers()@plt>
    0x2ce1fe0: mov    rdi,rax
    0x2ce1fe3: mov    esi,ebx
    0x2ce1fe5: call   1e41e60 <GameCore::Unit::MovementModifiers::ChangeExtraMoves(int)@plt>
    0x2ce1fea: mov    eax,0x1
    0x2ce1fef: add    rsp,0x8
    0x2ce1ff3: pop    rbx
    0x2ce1ff4: pop    r14
    0x2ce1ff6: ret
    */
    xp2::unimplemented(0x2ce1fb0);
}

// XP2 pending 0x2ce2000
int32_t IUnit::lGetMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x2ce2000: push   r14
    0x2ce2002: push   rbx
    0x2ce2003: push   rax
    0x2ce2004: mov    rbx,rdi
    0x2ce2007: mov    esi,0x1
    0x2ce200c: mov    edx,0x1
    0x2ce2011: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2016: mov    r14,rsp
    0x2ce2019: mov    rdi,r14
    0x2ce201c: mov    rsi,rax
    0x2ce201f: call   1e750e0 <GameCore::Unit::Instance::GetMovesRemaining() const@plt>
    0x2ce2024: mov    rdi,r14
    0x2ce2027: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2ce202c: mov    rdi,rbx
    0x2ce202f: mov    esi,eax
    0x2ce2031: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2036: mov    eax,0x1
    0x2ce203b: add    rsp,0x8
    0x2ce203f: pop    rbx
    0x2ce2040: pop    r14
    0x2ce2042: ret
    */
    xp2::unimplemented(0x2ce2000);
}

// XP2 pending 0x2ce2050
int32_t IUnit::lGetName(lua_State * L) {
    /* XP2 assembly
    0x2ce2050: push   rbx
    0x2ce2051: mov    rbx,rdi
    0x2ce2054: mov    esi,0x1
    0x2ce2059: mov    edx,0x1
    0x2ce205e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2063: mov    rcx,QWORD PTR [rax]
    0x2ce2066: mov    rdi,rax
    0x2ce2069: call   QWORD PTR [rcx+0x30]
    0x2ce206c: mov    rdi,rbx
    0x2ce206f: mov    rsi,rax
    0x2ce2072: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ce2077: mov    eax,0x1
    0x2ce207c: pop    rbx
    0x2ce207d: ret
    */
    xp2::unimplemented(0x2ce2050);
}

// XP2 pending 0x2ce2080
int32_t IUnit::lGetDomain(lua_State * L) {
    /* XP2 assembly
    0x2ce2080: push   rbx
    0x2ce2081: mov    rbx,rdi
    0x2ce2084: mov    esi,0x1
    0x2ce2089: mov    edx,0x1
    0x2ce208e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2093: mov    rdi,rax
    0x2ce2096: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2ce209b: mov    rdi,rbx
    0x2ce209e: mov    esi,eax
    0x2ce20a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce20a5: mov    eax,0x1
    0x2ce20aa: pop    rbx
    0x2ce20ab: ret
    */
    xp2::unimplemented(0x2ce2080);
}

// XP2 pending 0x2ce20b0
int32_t IUnit::lGetExperience(lua_State * L) {
    /* XP2 assembly
    0x2ce20b0: push   rbx
    0x2ce20b1: mov    rbx,rdi
    0x2ce20b4: mov    esi,0x1
    0x2ce20b9: mov    edx,0x1
    0x2ce20be: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce20c3: mov    rdi,rax
    0x2ce20c6: call   1f402a0 <GameCore::Unit::Instance::EditExperience()@plt>
    0x2ce20cb: mov    rdi,rbx
    0x2ce20ce: mov    rsi,rax
    0x2ce20d1: call   1fa1e60 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>::Push(lua_State*, GameCore::Unit::Experience*)@plt>
    0x2ce20d6: mov    eax,0x1
    0x2ce20db: pop    rbx
    0x2ce20dc: ret
    */
    xp2::unimplemented(0x2ce20b0);
}

// XP2 pending 0x2ce20e0
int32_t IUnit::lSetFortifyTurns(lua_State * L) {
    /* XP2 assembly
    0x2ce20e0: push   r14
    0x2ce20e2: push   rbx
    0x2ce20e3: push   rax
    0x2ce20e4: mov    rbx,rdi
    0x2ce20e7: mov    esi,0x1
    0x2ce20ec: mov    edx,0x1
    0x2ce20f1: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce20f6: mov    r14,rax
    0x2ce20f9: mov    esi,0x2
    0x2ce20fe: mov    rdi,rbx
    0x2ce2101: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce2106: mov    rdi,r14
    0x2ce2109: mov    esi,eax
    0x2ce210b: call   1e93610 <GameCore::Unit::Instance::SetFortifyTurns(int)@plt>
    0x2ce2110: xor    eax,eax
    0x2ce2112: add    rsp,0x8
    0x2ce2116: pop    rbx
    0x2ce2117: pop    r14
    0x2ce2119: ret
    */
    xp2::unimplemented(0x2ce20e0);
}

// XP2 pending 0x2ce2120
int32_t IUnit::lGetFortifyTurns(lua_State * L) {
    /* XP2 assembly
    0x2ce2120: push   rbx
    0x2ce2121: mov    rbx,rdi
    0x2ce2124: mov    esi,0x1
    0x2ce2129: mov    edx,0x1
    0x2ce212e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2133: mov    rdi,rax
    0x2ce2136: call   1f58db0 <GameCore::Unit::Instance::GetFortifyTurns() const@plt>
    0x2ce213b: mov    rdi,rbx
    0x2ce213e: mov    esi,eax
    0x2ce2140: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2145: mov    eax,0x1
    0x2ce214a: pop    rbx
    0x2ce214b: ret
    */
    xp2::unimplemented(0x2ce2120);
}

// XP2 pending 0x2ce2150
int32_t IUnit::lGetUpgradeCost(lua_State * L) {
    /* XP2 assembly
    0x2ce2150: push   r14
    0x2ce2152: push   rbx
    0x2ce2153: push   rax
    0x2ce2154: mov    rbx,rdi
    0x2ce2157: mov    esi,0x1
    0x2ce215c: mov    edx,0x1
    0x2ce2161: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2166: mov    r14,rax
    0x2ce2169: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x2ce216e: mov    rdi,rax
    0x2ce2171: mov    rsi,r14
    0x2ce2174: call   1ea9580 <GameCore::Unit::Upgrade::Manager::GetUpgradeCost(GameCore::Unit::Instance const*) const@plt>
    0x2ce2179: mov    rdi,rbx
    0x2ce217c: mov    esi,eax
    0x2ce217e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2183: mov    eax,0x1
    0x2ce2188: add    rsp,0x8
    0x2ce218c: pop    rbx
    0x2ce218d: pop    r14
    0x2ce218f: ret
    */
    xp2::unimplemented(0x2ce2150);
}

// XP2 pending 0x2ce2190
int32_t IUnit::lIsGreatPerson(lua_State * L) {
    /* XP2 assembly
    0x2ce2190: push   rbx
    0x2ce2191: mov    rbx,rdi
    0x2ce2194: mov    esi,0x1
    0x2ce2199: mov    edx,0x1
    0x2ce219e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce21a3: mov    rdi,rax
    0x2ce21a6: call   1f06700 <GameCore::Unit::Instance::IsGreatPerson() const@plt>
    0x2ce21ab: movzx  esi,al
    0x2ce21ae: mov    rdi,rbx
    0x2ce21b1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce21b6: mov    eax,0x1
    0x2ce21bb: pop    rbx
    0x2ce21bc: ret
    */
    xp2::unimplemented(0x2ce2190);
}

// XP2 pending 0x2ce21c0
int32_t IUnit::lIsDelayedDeath(lua_State * L) {
    /* XP2 assembly
    0x2ce21c0: push   rbx
    0x2ce21c1: mov    rbx,rdi
    0x2ce21c4: mov    esi,0x1
    0x2ce21c9: mov    edx,0x1
    0x2ce21ce: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce21d3: mov    rdi,rax
    0x2ce21d6: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2ce21db: movzx  esi,al
    0x2ce21de: mov    rdi,rbx
    0x2ce21e1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce21e6: mov    eax,0x1
    0x2ce21eb: pop    rbx
    0x2ce21ec: ret
    */
    xp2::unimplemented(0x2ce21c0);
}

// XP2 pending 0x2ce21f0
int32_t IUnit::lIsDead(lua_State * L) {
    /* XP2 assembly
    0x2ce21f0: push   rbx
    0x2ce21f1: mov    rbx,rdi
    0x2ce21f4: mov    esi,0x1
    0x2ce21f9: mov    edx,0x1
    0x2ce21fe: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2203: mov    rdi,rax
    0x2ce2206: call   1f7c490 <GameCore::Unit::Instance::IsDead() const@plt>
    0x2ce220b: movzx  esi,al
    0x2ce220e: mov    rdi,rbx
    0x2ce2211: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2216: mov    eax,0x1
    0x2ce221b: pop    rbx
    0x2ce221c: ret
    */
    xp2::unimplemented(0x2ce21f0);
}

// XP2 pending 0x2ce2220
int32_t IUnit::lIsReadyToAutomate(lua_State * L) {
    /* XP2 assembly
    0x2ce2220: push   rbx
    0x2ce2221: mov    rbx,rdi
    0x2ce2224: mov    esi,0x1
    0x2ce2229: mov    edx,0x1
    0x2ce222e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2233: mov    rdi,rax
    0x2ce2236: call   1f98dd0 <GameCore::Unit::Instance::IsReadyToAutomate() const@plt>
    0x2ce223b: movzx  esi,al
    0x2ce223e: mov    rdi,rbx
    0x2ce2241: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2246: mov    eax,0x1
    0x2ce224b: pop    rbx
    0x2ce224c: ret
    */
    xp2::unimplemented(0x2ce2220);
}

// XP2 pending 0x2ce2250
int32_t IUnit::lIsReadyToSelect(lua_State * L) {
    /* XP2 assembly
    0x2ce2250: push   rbx
    0x2ce2251: mov    rbx,rdi
    0x2ce2254: mov    esi,0x1
    0x2ce2259: mov    edx,0x1
    0x2ce225e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2263: mov    rdi,rax
    0x2ce2266: call   1f6aeb0 <GameCore::Unit::Instance::IsReadyToSelect() const@plt>
    0x2ce226b: movzx  esi,al
    0x2ce226e: mov    rdi,rbx
    0x2ce2271: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2276: mov    eax,0x1
    0x2ce227b: pop    rbx
    0x2ce227c: ret
    */
    xp2::unimplemented(0x2ce2250);
}

// XP2 pending 0x2ce2280
int32_t IUnit::lIsReadyToMove(lua_State * L) {
    /* XP2 assembly
    0x2ce2280: push   rbx
    0x2ce2281: mov    rbx,rdi
    0x2ce2284: mov    esi,0x1
    0x2ce2289: mov    edx,0x1
    0x2ce228e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2293: mov    rdi,rax
    0x2ce2296: call   1e356f0 <GameCore::Unit::Instance::IsReadyToMove() const@plt>
    0x2ce229b: movzx  esi,al
    0x2ce229e: mov    rdi,rbx
    0x2ce22a1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce22a6: mov    eax,0x1
    0x2ce22ab: pop    rbx
    0x2ce22ac: ret
    */
    xp2::unimplemented(0x2ce2280);
}

// XP2 pending 0x2ce22b0
int32_t IUnit::lIsEmbarked(lua_State * L) {
    /* XP2 assembly
    0x2ce22b0: push   rbx
    0x2ce22b1: mov    rbx,rdi
    0x2ce22b4: mov    esi,0x1
    0x2ce22b9: mov    edx,0x1
    0x2ce22be: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce22c3: mov    rdi,rax
    0x2ce22c6: call   1e0c1a0 <GameCore::Unit::CInstance::IsEmbarked() const@plt>
    0x2ce22cb: movzx  esi,al
    0x2ce22ce: mov    rdi,rbx
    0x2ce22d1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce22d6: mov    eax,0x1
    0x2ce22db: pop    rbx
    0x2ce22dc: ret
    */
    xp2::unimplemented(0x2ce22b0);
}

// XP2 pending 0x2ce22e0
int32_t IUnit::lIsHuman(lua_State * L) {
    /* XP2 assembly
    0x2ce22e0: push   rbx
    0x2ce22e1: mov    rbx,rdi
    0x2ce22e4: mov    esi,0x1
    0x2ce22e9: mov    edx,0x1
    0x2ce22ee: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce22f3: mov    rdi,rax
    0x2ce22f6: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x2ce22fb: movzx  esi,al
    0x2ce22fe: mov    rdi,rbx
    0x2ce2301: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2306: mov    eax,0x1
    0x2ce230b: pop    rbx
    0x2ce230c: ret
    */
    xp2::unimplemented(0x2ce22e0);
}

// XP2 pending 0x2ce2310
int32_t IUnit::lHasPendingOperations(lua_State * L) {
    /* XP2 assembly
    0x2ce2310: push   rbx
    0x2ce2311: mov    rbx,rdi
    0x2ce2314: mov    esi,0x1
    0x2ce2319: mov    edx,0x1
    0x2ce231e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2323: mov    rdi,rax
    0x2ce2326: call   1f66b90 <GameCore::Unit::Instance::HasPendingOperations() const@plt>
    0x2ce232b: movzx  esi,al
    0x2ce232e: mov    rdi,rbx
    0x2ce2331: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2336: mov    eax,0x1
    0x2ce233b: pop    rbx
    0x2ce233c: ret
    */
    xp2::unimplemented(0x2ce2310);
}

// XP2 pending 0x2ce2340
int32_t IUnit::lHasMovedIntoZOC(lua_State * L) {
    /* XP2 assembly
    0x2ce2340: push   rbx
    0x2ce2341: mov    rbx,rdi
    0x2ce2344: mov    esi,0x1
    0x2ce2349: mov    edx,0x1
    0x2ce234e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2353: mov    rdi,rax
    0x2ce2356: call   1f4d760 <GameCore::Unit::Instance::HasMovedIntoZOC() const@plt>
    0x2ce235b: movzx  esi,al
    0x2ce235e: mov    rdi,rbx
    0x2ce2361: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2366: mov    eax,0x1
    0x2ce236b: pop    rbx
    0x2ce236c: ret
    */
    xp2::unimplemented(0x2ce2340);
}

// XP2 pending 0x2ce2370
int32_t IUnit::lHasHiddenVisibility(lua_State * L) {
    /* XP2 assembly
    0x2ce2370: push   rbx
    0x2ce2371: mov    rbx,rdi
    0x2ce2374: mov    esi,0x1
    0x2ce2379: mov    edx,0x1
    0x2ce237e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2383: mov    rdi,rax
    0x2ce2386: call   1e764f0 <GameCore::Unit::Instance::HasHiddenVisibility() const@plt>
    0x2ce238b: movzx  esi,al
    0x2ce238e: mov    rdi,rbx
    0x2ce2391: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce2396: mov    eax,0x1
    0x2ce239b: pop    rbx
    0x2ce239c: ret
    */
    xp2::unimplemented(0x2ce2370);
}

// XP2 pending 0x2ce23a0
int32_t IUnit::lIgnoresZOC(lua_State * L) {
    /* XP2 assembly
    0x2ce23a0: push   rbx
    0x2ce23a1: mov    rbx,rdi
    0x2ce23a4: mov    esi,0x1
    0x2ce23a9: mov    edx,0x1
    0x2ce23ae: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce23b3: mov    rdi,rax
    0x2ce23b6: call   1eeee90 <GameCore::Unit::Instance::IgnoresZOC() const@plt>
    0x2ce23bb: movzx  esi,al
    0x2ce23be: mov    rdi,rbx
    0x2ce23c1: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2ce23c6: mov    eax,0x1
    0x2ce23cb: pop    rbx
    0x2ce23cc: ret
    */
    xp2::unimplemented(0x2ce23a0);
}

// XP2 pending 0x2ce23d0
int32_t IUnit::lGetCombat(lua_State * L) {
    /* XP2 assembly
    0x2ce23d0: push   r14
    0x2ce23d2: push   rbx
    0x2ce23d3: push   rax
    0x2ce23d4: mov    rbx,rdi
    0x2ce23d7: mov    esi,0x1
    0x2ce23dc: mov    edx,0x1
    0x2ce23e1: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce23e6: mov    r14,rax
    0x2ce23e9: mov    rdi,rbx
    0x2ce23ec: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce23f1: cmp    eax,0x2
    0x2ce23f4: jl     2ce2408
    0x2ce23f6: mov    esi,0x2
    0x2ce23fb: mov    rdi,rbx
    0x2ce23fe: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ce2403: movzx  esi,al
    0x2ce2406: jmp    2ce240a
    0x2ce2408: xor    esi,esi
    0x2ce240a: mov    rdi,r14
    0x2ce240d: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2ce2412: mov    rdi,rbx
    0x2ce2415: mov    esi,eax
    0x2ce2417: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce241c: mov    eax,0x1
    0x2ce2421: add    rsp,0x8
    0x2ce2425: pop    rbx
    0x2ce2426: pop    r14
    0x2ce2428: ret
    */
    xp2::unimplemented(0x2ce23d0);
}

// XP2 pending 0x2ce2430
int32_t IUnit::lGetRangedCombat(lua_State * L) {
    /* XP2 assembly
    0x2ce2430: push   rbx
    0x2ce2431: mov    rbx,rdi
    0x2ce2434: mov    esi,0x1
    0x2ce2439: mov    edx,0x1
    0x2ce243e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2443: mov    rdi,rax
    0x2ce2446: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2ce244b: mov    rdi,rbx
    0x2ce244e: mov    esi,eax
    0x2ce2450: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2455: mov    eax,0x1
    0x2ce245a: pop    rbx
    0x2ce245b: ret
    */
    xp2::unimplemented(0x2ce2430);
}

// XP2 pending 0x2ce2460
int32_t IUnit::lGetBombardCombat(lua_State * L) {
    /* XP2 assembly
    0x2ce2460: push   rbx
    0x2ce2461: mov    rbx,rdi
    0x2ce2464: mov    esi,0x1
    0x2ce2469: mov    edx,0x1
    0x2ce246e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2473: mov    rdi,rax
    0x2ce2476: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2ce247b: mov    rdi,rbx
    0x2ce247e: mov    esi,eax
    0x2ce2480: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2485: mov    eax,0x1
    0x2ce248a: pop    rbx
    0x2ce248b: ret
    */
    xp2::unimplemented(0x2ce2460);
}

// XP2 pending 0x2ce2490
int32_t IUnit::lGetAntiAirCombat(lua_State * L) {
    /* XP2 assembly
    0x2ce2490: push   rbx
    0x2ce2491: mov    rbx,rdi
    0x2ce2494: mov    esi,0x1
    0x2ce2499: mov    edx,0x1
    0x2ce249e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce24a3: mov    rdi,rax
    0x2ce24a6: call   1e16070 <GameCore::Unit::Instance::GetAntiAirCombat() const@plt>
    0x2ce24ab: mov    rdi,rbx
    0x2ce24ae: mov    esi,eax
    0x2ce24b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce24b5: mov    eax,0x1
    0x2ce24ba: pop    rbx
    0x2ce24bb: ret
    */
    xp2::unimplemented(0x2ce2490);
}

// XP2 pending 0x2ce24c0
int32_t IUnit::lGetRange(lua_State * L) {
    /* XP2 assembly
    0x2ce24c0: push   rbx
    0x2ce24c1: mov    rbx,rdi
    0x2ce24c4: mov    esi,0x1
    0x2ce24c9: mov    edx,0x1
    0x2ce24ce: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce24d3: mov    rdi,rax
    0x2ce24d6: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2ce24db: mov    rdi,rbx
    0x2ce24de: mov    esi,eax
    0x2ce24e0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce24e5: mov    eax,0x1
    0x2ce24ea: pop    rbx
    0x2ce24eb: ret
    */
    xp2::unimplemented(0x2ce24c0);
}

// XP2 pending 0x2ce24f0
int32_t IUnit::lGetMovementMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x2ce24f0: push   r14
    0x2ce24f2: push   rbx
    0x2ce24f3: push   rax
    0x2ce24f4: mov    rbx,rdi
    0x2ce24f7: mov    esi,0x1
    0x2ce24fc: mov    edx,0x1
    0x2ce2501: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2506: mov    r14,rsp
    0x2ce2509: mov    rdi,r14
    0x2ce250c: mov    rsi,rax
    0x2ce250f: call   1fb8c98 <GameCore::Unit::Instance::GetMovementMovesRemaining() const@plt>
    0x2ce2514: mov    rdi,r14
    0x2ce2517: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce251c: cvtss2sd xmm0,xmm0
    0x2ce2520: mov    rdi,rbx
    0x2ce2523: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce2528: mov    eax,0x1
    0x2ce252d: add    rsp,0x8
    0x2ce2531: pop    rbx
    0x2ce2532: pop    r14
    0x2ce2534: ret
    */
    xp2::unimplemented(0x2ce24f0);
}

// XP2 pending 0x2ce2540
int32_t IUnit::lGetFormationMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x2ce2540: push   r14
    0x2ce2542: push   rbx
    0x2ce2543: push   rax
    0x2ce2544: mov    rbx,rdi
    0x2ce2547: mov    esi,0x1
    0x2ce254c: mov    edx,0x1
    0x2ce2551: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2556: mov    r14,rsp
    0x2ce2559: mov    rdi,r14
    0x2ce255c: mov    rsi,rax
    0x2ce255f: call   1f462c0 <GameCore::Unit::Instance::GetFormationMovesRemaining() const@plt>
    0x2ce2564: mov    rdi,r14
    0x2ce2567: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ce256c: cvtss2sd xmm0,xmm0
    0x2ce2570: mov    rdi,rbx
    0x2ce2573: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2ce2578: mov    eax,0x1
    0x2ce257d: add    rsp,0x8
    0x2ce2581: pop    rbx
    0x2ce2582: pop    r14
    0x2ce2584: ret
    */
    xp2::unimplemented(0x2ce2540);
}

// XP2 pending 0x2ce2590
int32_t IUnit::lGetAttacksRemaining(lua_State * L) {
    /* XP2 assembly
    0x2ce2590: push   rbx
    0x2ce2591: mov    rbx,rdi
    0x2ce2594: mov    esi,0x1
    0x2ce2599: mov    edx,0x1
    0x2ce259e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce25a3: mov    rdi,rax
    0x2ce25a6: call   1f6f0b0 <GameCore::Unit::Instance::GetAttacksRemaining() const@plt>
    0x2ce25ab: mov    rdi,rbx
    0x2ce25ae: mov    esi,eax
    0x2ce25b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce25b5: mov    eax,0x1
    0x2ce25ba: pop    rbx
    0x2ce25bb: ret
    */
    xp2::unimplemented(0x2ce2590);
}

// XP2 pending 0x2ce25c0
int32_t IUnit::lGetFormationMaxMoves(lua_State * L) {
    /* XP2 assembly
    0x2ce25c0: push   rbx
    0x2ce25c1: mov    rbx,rdi
    0x2ce25c4: mov    esi,0x1
    0x2ce25c9: mov    edx,0x1
    0x2ce25ce: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce25d3: mov    rdi,rax
    0x2ce25d6: call   1eec360 <GameCore::Unit::Instance::GetFormationMaxMoves() const@plt>
    0x2ce25db: mov    rdi,rbx
    0x2ce25de: mov    esi,eax
    0x2ce25e0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce25e5: mov    eax,0x1
    0x2ce25ea: pop    rbx
    0x2ce25eb: ret
    */
    xp2::unimplemented(0x2ce25c0);
}

// XP2 pending 0x2ce25f0
int32_t IUnit::lGetBuildCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce25f0: push   rbx
    0x2ce25f1: mov    rbx,rdi
    0x2ce25f4: mov    esi,0x1
    0x2ce25f9: mov    edx,0x1
    0x2ce25fe: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2603: mov    rdi,rax
    0x2ce2606: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2ce260b: mov    rdi,rbx
    0x2ce260e: mov    esi,eax
    0x2ce2610: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2615: mov    eax,0x1
    0x2ce261a: pop    rbx
    0x2ce261b: ret
    */
    xp2::unimplemented(0x2ce25f0);
}

// XP2 pending 0x2ce2620
int32_t IUnit::lGetDisasterCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce2620: push   rbx
    0x2ce2621: mov    rbx,rdi
    0x2ce2624: mov    esi,0x1
    0x2ce2629: mov    edx,0x1
    0x2ce262e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2633: mov    rdi,rax
    0x2ce2636: call   1e391b0 <GameCore::Unit::Instance::GetDisasterCharges() const@plt>
    0x2ce263b: mov    rdi,rbx
    0x2ce263e: mov    esi,eax
    0x2ce2640: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2645: mov    eax,0x1
    0x2ce264a: pop    rbx
    0x2ce264b: ret
    */
    xp2::unimplemented(0x2ce2620);
}

// XP2 pending 0x2ce2650
int32_t IUnit::lGetParkCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce2650: push   rbx
    0x2ce2651: mov    rbx,rdi
    0x2ce2654: mov    esi,0x1
    0x2ce2659: mov    edx,0x1
    0x2ce265e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2663: mov    rdi,rax
    0x2ce2666: call   1fb4090 <GameCore::Unit::Instance::GetParkCharges() const@plt>
    0x2ce266b: mov    rdi,rbx
    0x2ce266e: mov    esi,eax
    0x2ce2670: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2675: mov    eax,0x1
    0x2ce267a: pop    rbx
    0x2ce267b: ret
    */
    xp2::unimplemented(0x2ce2650);
}

// XP2 pending 0x2ce2680
int32_t IUnit::lGetActionCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce2680: push   rbx
    0x2ce2681: mov    rbx,rdi
    0x2ce2684: mov    esi,0x1
    0x2ce2689: mov    edx,0x1
    0x2ce268e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2693: mov    rdi,rax
    0x2ce2696: call   1f2d4d0 <GameCore::Unit::Instance::GetActionCharges() const@plt>
    0x2ce269b: mov    rdi,rbx
    0x2ce269e: mov    esi,eax
    0x2ce26a0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce26a5: mov    eax,0x1
    0x2ce26aa: pop    rbx
    0x2ce26ab: ret
    */
    xp2::unimplemented(0x2ce2680);
}

// XP2 pending 0x2ce26b0
int32_t IUnit::lGetHeroClassType(lua_State * L) {
    /* XP2 assembly
    0x2ce26b0: push   rbx
    0x2ce26b1: mov    rbx,rdi
    0x2ce26b4: mov    esi,0x1
    0x2ce26b9: mov    edx,0x1
    0x2ce26be: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce26c3: mov    rdi,rax
    0x2ce26c6: call   1f09dc0 <GameCore::Unit::Instance::GetHero() const@plt>
    0x2ce26cb: mov    rdi,rax
    0x2ce26ce: call   1ec0f50 <GameCore::Unit::Hero::GetClass() const@plt>
    0x2ce26d3: mov    rdi,rbx
    0x2ce26d6: mov    esi,eax
    0x2ce26d8: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce26dd: mov    eax,0x1
    0x2ce26e2: pop    rbx
    0x2ce26e3: ret
    */
    xp2::unimplemented(0x2ce26b0);
}

// XP2 pending 0x2ce26f0
int32_t IUnit::lGetMilitaryFormation(lua_State * L) {
    /* XP2 assembly
    0x2ce26f0: push   rbx
    0x2ce26f1: mov    rbx,rdi
    0x2ce26f4: mov    esi,0x1
    0x2ce26f9: mov    edx,0x1
    0x2ce26fe: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2703: mov    rdi,rax
    0x2ce2706: call   1f7c000 <GameCore::Unit::Instance::GetMilitaryFormation() const@plt>
    0x2ce270b: mov    rdi,rbx
    0x2ce270e: mov    esi,eax
    0x2ce2710: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2715: mov    eax,0x1
    0x2ce271a: pop    rbx
    0x2ce271b: ret
    */
    xp2::unimplemented(0x2ce26f0);
}

// XP2 pending 0x2ce2720
int32_t IUnit::lSetMilitaryFormation(lua_State * L) {
    /* XP2 assembly
    0x2ce2720: push   r14
    0x2ce2722: push   rbx
    0x2ce2723: push   rax
    0x2ce2724: mov    rbx,rdi
    0x2ce2727: mov    esi,0x1
    0x2ce272c: mov    edx,0x1
    0x2ce2731: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2736: mov    r14,rax
    0x2ce2739: mov    esi,0x2
    0x2ce273e: mov    rdi,rbx
    0x2ce2741: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ce2746: mov    rdi,r14
    0x2ce2749: mov    esi,eax
    0x2ce274b: call   1ea1dc0 <GameCore::Unit::Instance::SetMilitaryFormation(GameCore::MilitaryFormationTypes)@plt>
    0x2ce2750: xor    eax,eax
    0x2ce2752: add    rsp,0x8
    0x2ce2756: pop    rbx
    0x2ce2757: pop    r14
    0x2ce2759: ret
    */
    xp2::unimplemented(0x2ce2720);
}

// XP2 pending 0x2ce2760
int32_t IUnit::lGetFormationClass(lua_State * L) {
    /* XP2 assembly
    0x2ce2760: push   rbx
    0x2ce2761: mov    rbx,rdi
    0x2ce2764: mov    esi,0x1
    0x2ce2769: mov    edx,0x1
    0x2ce276e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2773: mov    rdi,rax
    0x2ce2776: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2ce277b: mov    rdi,rbx
    0x2ce277e: mov    esi,eax
    0x2ce2780: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2785: mov    eax,0x1
    0x2ce278a: pop    rbx
    0x2ce278b: ret
    */
    xp2::unimplemented(0x2ce2760);
}

// XP2 pending 0x2ce2790
int32_t IUnit::lGetFormationUnitCount(lua_State * L) {
    /* XP2 assembly
    0x2ce2790: push   rbx
    0x2ce2791: mov    rbx,rdi
    0x2ce2794: mov    esi,0x1
    0x2ce2799: mov    edx,0x1
    0x2ce279e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce27a3: mov    rdi,rax
    0x2ce27a6: call   1e0af60 <GameCore::Unit::Instance::GetFormationUnitCount() const@plt>
    0x2ce27ab: mov    rdi,rbx
    0x2ce27ae: mov    esi,eax
    0x2ce27b0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce27b5: mov    eax,0x1
    0x2ce27ba: pop    rbx
    0x2ce27bb: ret
    */
    xp2::unimplemented(0x2ce2790);
}

// XP2 pending 0x2ce27c0
int32_t IUnit::lGetFormationID(lua_State * L) {
    /* XP2 assembly
    0x2ce27c0: push   rbx
    0x2ce27c1: mov    rbx,rdi
    0x2ce27c4: mov    esi,0x1
    0x2ce27c9: mov    edx,0x1
    0x2ce27ce: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce27d3: mov    rdi,rax
    0x2ce27d6: call   1e077e0 <GameCore::Unit::Instance::GetFormationID() const@plt>
    0x2ce27db: mov    rdi,rbx
    0x2ce27de: mov    esi,eax
    0x2ce27e0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce27e5: mov    eax,0x1
    0x2ce27ea: pop    rbx
    0x2ce27eb: ret
    */
    xp2::unimplemented(0x2ce27c0);
}

// XP2 pending 0x2ce27f0
int32_t IUnit::lGetFormationUnits(lua_State * L) {
    /* XP2 assembly
    0x2ce27f0: push   rbp
    0x2ce27f1: push   r15
    0x2ce27f3: push   r14
    0x2ce27f5: push   r13
    0x2ce27f7: push   r12
    0x2ce27f9: push   rbx
    0x2ce27fa: sub    rsp,0x18
    0x2ce27fe: mov    r14,rdi
    0x2ce2801: mov    r13d,0x1
    0x2ce2807: mov    esi,0x1
    0x2ce280c: mov    edx,0x1
    0x2ce2811: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2816: mov    rdi,rax
    0x2ce2819: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2ce281e: mov    rbx,rax
    0x2ce2821: test   rbx,rbx
    0x2ce2824: je     2ce28f1
    0x2ce282a: mov    rdi,rbx
    0x2ce282d: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce2832: mov    rdi,rax
    0x2ce2835: call   1e5bb90 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::size() const@plt>
    0x2ce283a: xor    edx,edx
    0x2ce283c: mov    rdi,r14
    0x2ce283f: mov    esi,eax
    0x2ce2841: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce2846: mov    QWORD PTR [rsp],rbx
    0x2ce284a: mov    rdi,rbx
    0x2ce284d: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce2852: mov    rbp,rax
    0x2ce2855: mov    rdi,rbp
    0x2ce2858: call   1fb20f0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::begin() const@plt>
    0x2ce285d: mov    rbx,rax
    0x2ce2860: mov    rdi,rbp
    0x2ce2863: call   1e4bad0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::end() const@plt>
    0x2ce2868: mov    r12,rax
    0x2ce286b: cmp    rbx,r12
    0x2ce286e: je     2ce28f4
    0x2ce2874: mov    QWORD PTR [rsp+0x8],r14
    0x2ce2879: mov    r15d,0x1
    0x2ce287f: lea    r13,[rsp+0x10]
    0x2ce2884: mov    rbp,QWORD PTR [rsp]
    0x2ce2888: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ce2890: mov    r14d,DWORD PTR [rbx]
    0x2ce2893: mov    rdi,rbp
    0x2ce2896: call   1f9d130 <GameCore::Formation::Instance::GetOwner() const@plt>
    0x2ce289b: mov    rdi,r13
    0x2ce289e: mov    esi,eax
    0x2ce28a0: mov    edx,r14d
    0x2ce28a3: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce28a8: mov    rdi,r13
    0x2ce28ab: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2ce28b0: test   rax,rax
    0x2ce28b3: je     2ce28e0
    0x2ce28b5: mov    rbp,QWORD PTR [rsp+0x8]
    0x2ce28ba: mov    rdi,rbp
    0x2ce28bd: mov    rsi,rax
    0x2ce28c0: call   1f911e0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2ce28c5: lea    r14d,[r15+0x1]
    0x2ce28c9: mov    esi,0xfffffffe
    0x2ce28ce: mov    rdi,rbp
    0x2ce28d1: mov    rbp,QWORD PTR [rsp]
    0x2ce28d5: mov    edx,r15d
    0x2ce28d8: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce28dd: mov    r15d,r14d
    0x2ce28e0: add    rbx,0x4
    0x2ce28e4: cmp    r12,rbx
    0x2ce28e7: jne    2ce2890
    0x2ce28e9: mov    r13d,0x1
    0x2ce28ef: jmp    2ce28f4
    0x2ce28f1: xor    r13d,r13d
    0x2ce28f4: mov    eax,r13d
    0x2ce28f7: add    rsp,0x18
    0x2ce28fb: pop    rbx
    0x2ce28fc: pop    r12
    0x2ce28fe: pop    r13
    0x2ce2900: pop    r14
    0x2ce2902: pop    r15
    0x2ce2904: pop    rbp
    0x2ce2905: ret
    */
    xp2::unimplemented(0x2ce27f0);
}

// XP2 pending 0x2ce2910
int32_t IUnit::lGetFormationUnitIDs(lua_State * L) {
    /* XP2 assembly
    0x2ce2910: push   rbp
    0x2ce2911: push   r15
    0x2ce2913: push   r14
    0x2ce2915: push   r13
    0x2ce2917: push   r12
    0x2ce2919: push   rbx
    0x2ce291a: sub    rsp,0x18
    0x2ce291e: mov    r12,rdi
    0x2ce2921: mov    r15d,0x1
    0x2ce2927: mov    esi,0x1
    0x2ce292c: mov    edx,0x1
    0x2ce2931: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2936: mov    rdi,rax
    0x2ce2939: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2ce293e: mov    rbx,rax
    0x2ce2941: test   rbx,rbx
    0x2ce2944: je     2ce29f3
    0x2ce294a: mov    rdi,rbx
    0x2ce294d: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce2952: mov    rdi,rax
    0x2ce2955: call   1e5bb90 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::size() const@plt>
    0x2ce295a: xor    edx,edx
    0x2ce295c: mov    rdi,r12
    0x2ce295f: mov    esi,eax
    0x2ce2961: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce2966: mov    rdi,rbx
    0x2ce2969: call   1f1a390 <GameCore::Formation::Instance::GetUnits() const@plt>
    0x2ce296e: mov    r14,rax
    0x2ce2971: mov    rdi,r14
    0x2ce2974: call   1fb20f0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::begin() const@plt>
    0x2ce2979: mov    rbp,rax
    0x2ce297c: mov    rdi,r14
    0x2ce297f: call   1e4bad0 <Types::Vector<unsigned int, Types::LinearAlloc::DefaultInline<unsigned int, 4u, 1u, 51u> >::end() const@plt>
    0x2ce2984: mov    r13,rax
    0x2ce2987: cmp    rbp,r13
    0x2ce298a: je     2ce29f6
    0x2ce298c: mov    r14d,0x1
    0x2ce2992: mov    QWORD PTR [rsp+0x8],rbx
    0x2ce2997: nop    WORD PTR [rax+rax*1+0x0]
    0x2ce29a0: mov    r15d,DWORD PTR [rbp+0x0]
    0x2ce29a4: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ce29a9: call   1f9d130 <GameCore::Formation::Instance::GetOwner() const@plt>
    0x2ce29ae: lea    rbx,[rsp+0x10]
    0x2ce29b3: mov    rdi,rbx
    0x2ce29b6: mov    esi,eax
    0x2ce29b8: mov    edx,r15d
    0x2ce29bb: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2ce29c0: mov    rdi,r12
    0x2ce29c3: mov    rsi,rbx
    0x2ce29c6: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2ce29cb: lea    ebx,[r14+0x1]
    0x2ce29cf: mov    esi,0xfffffffe
    0x2ce29d4: mov    rdi,r12
    0x2ce29d7: mov    edx,r14d
    0x2ce29da: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce29df: add    rbp,0x4
    0x2ce29e3: mov    r14d,ebx
    0x2ce29e6: cmp    r13,rbp
    0x2ce29e9: jne    2ce29a0
    0x2ce29eb: mov    r15d,0x1
    0x2ce29f1: jmp    2ce29f6
    0x2ce29f3: xor    r15d,r15d
    0x2ce29f6: mov    eax,r15d
    0x2ce29f9: add    rsp,0x18
    0x2ce29fd: pop    rbx
    0x2ce29fe: pop    r12
    0x2ce2a00: pop    r13
    0x2ce2a02: pop    r14
    0x2ce2a04: pop    r15
    0x2ce2a06: pop    rbp
    0x2ce2a07: ret
    */
    xp2::unimplemented(0x2ce2910);
}

// XP2 pending 0x2ce2a10
int32_t IUnit::lGetReligion(lua_State * L) {
    /* XP2 assembly
    0x2ce2a10: push   rbx
    0x2ce2a11: mov    rbx,rdi
    0x2ce2a14: mov    esi,0x1
    0x2ce2a19: mov    edx,0x1
    0x2ce2a1e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2a23: mov    rdi,rax
    0x2ce2a26: call   1fa0230 <GameCore::Unit::Instance::EditReligion()@plt>
    0x2ce2a2b: mov    rdi,rbx
    0x2ce2a2e: mov    rsi,rax
    0x2ce2a31: call   1f35a70 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>::Push(lua_State*, GameCore::Unit::Religion*)@plt>
    0x2ce2a36: mov    eax,0x1
    0x2ce2a3b: pop    rbx
    0x2ce2a3c: ret
    */
    xp2::unimplemented(0x2ce2a10);
}

// XP2 pending 0x2ce2a40
int32_t IUnit::lGetAbility(lua_State * L) {
    /* XP2 assembly
    0x2ce2a40: push   rbx
    0x2ce2a41: mov    rbx,rdi
    0x2ce2a44: mov    esi,0x1
    0x2ce2a49: mov    edx,0x1
    0x2ce2a4e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2a53: mov    rdi,rbx
    0x2ce2a56: mov    rsi,rax
    0x2ce2a59: call   1fb0df0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>::Push(lua_State*, GameCore::Unit::Instance*)@plt>
    0x2ce2a5e: mov    eax,0x1
    0x2ce2a63: pop    rbx
    0x2ce2a64: ret
    */
    xp2::unimplemented(0x2ce2a40);
}

// XP2 pending 0x2ce2a70
int32_t IUnit::lGetGreatPerson(lua_State * L) {
    /* XP2 assembly
    0x2ce2a70: push   rbx
    0x2ce2a71: mov    rbx,rdi
    0x2ce2a74: mov    esi,0x1
    0x2ce2a79: mov    edx,0x1
    0x2ce2a7e: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2a83: mov    rdi,rax
    0x2ce2a86: call   1ec10d0 <GameCore::Unit::Instance::EditGreatPerson()@plt>
    0x2ce2a8b: mov    rdi,rbx
    0x2ce2a8e: mov    rsi,rax
    0x2ce2a91: call   1e8f810 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::Push(lua_State*, GameCore::Unit::GreatPerson*)@plt>
    0x2ce2a96: mov    eax,0x1
    0x2ce2a9b: pop    rbx
    0x2ce2a9c: ret
    */
    xp2::unimplemented(0x2ce2a70);
}

// XP2 pending 0x2ce2aa0
int32_t IUnit::lGetProperty(lua_State * L) {
    /* XP2 assembly
    0x2ce2aa0: push   rbx
    0x2ce2aa1: mov    rbx,rdi
    0x2ce2aa4: mov    esi,0x1
    0x2ce2aa9: mov    edx,0x1
    0x2ce2aae: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2ab3: mov    rdi,rax
    0x2ce2ab6: call   1f16310 <GameCore::Unit::IInstance::GetDynamicProperties() const@plt>
    0x2ce2abb: mov    esi,0x2
    0x2ce2ac0: mov    rdi,rbx
    0x2ce2ac3: mov    rdx,rax
    0x2ce2ac6: pop    rbx
    0x2ce2ac7: jmp    1f32fa0 <GameCore::Lua::Utility::GetProperty(lua_State*, int, Data::TypedVariantKeyedContainer const&)@plt>
    */
    xp2::unimplemented(0x2ce2aa0);
}

// XP2 pending 0x2ce2ad0
int32_t IUnit::lGetProperties(lua_State * L) {
    /* XP2 assembly
    0x2ce2ad0: push   r15
    0x2ce2ad2: push   r14
    0x2ce2ad4: push   rbx
    0x2ce2ad5: mov    r15,rdi
    0x2ce2ad8: mov    esi,0x1
    0x2ce2add: mov    edx,0x1
    0x2ce2ae2: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2ae7: mov    rdi,rax
    0x2ce2aea: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x2ce2aef: mov    r14,rax
    0x2ce2af2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ce2af7: mov    rbx,QWORD PTR [rax]
    0x2ce2afa: mov    ecx,0x1
    0x2ce2aff: mov    rdi,rax
    0x2ce2b02: mov    rsi,r15
    0x2ce2b05: mov    rdx,r14
    0x2ce2b08: call   QWORD PTR [rbx+0xa8]
    0x2ce2b0e: mov    eax,0x1
    0x2ce2b13: pop    rbx
    0x2ce2b14: pop    r14
    0x2ce2b16: pop    r15
    0x2ce2b18: ret
    */
    xp2::unimplemented(0x2ce2ad0);
}

// XP2 pending 0x2ce2b20
int32_t IUnit::lSetProperty(lua_State * L) {
    /* XP2 assembly
    0x2ce2b20: push   r14
    0x2ce2b22: push   rbx
    0x2ce2b23: sub    rsp,0x18
    0x2ce2b27: mov    rbx,rdi
    0x2ce2b2a: mov    esi,0x1
    0x2ce2b2f: mov    edx,0x1
    0x2ce2b34: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2b39: mov    r14,rax
    0x2ce2b3c: mov    rdi,r14
    0x2ce2b3f: call   1ed45b0 <GameCore::Unit::Instance::EditDynamicProperties()@plt>
    0x2ce2b44: lea    rcx,[rsp+0x4]
    0x2ce2b49: mov    esi,0x2
    0x2ce2b4e: mov    rdi,rbx
    0x2ce2b51: mov    rdx,rax
    0x2ce2b54: call   1f2b0c0 <GameCore::Lua::Utility::SetProperty(lua_State*, int, Data::TypedVariantKeyedContainer&, unsigned int*)@plt>
    0x2ce2b59: add    eax,0xfffffffd
    0x2ce2b5c: cmp    eax,0x1
    0x2ce2b5f: ja     2ce2b91
    0x2ce2b61: lea    rdi,[rsp+0x8]
    0x2ce2b66: mov    esi,0xbba42db5
    0x2ce2b6b: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2ce2b70: lea    rbx,[rsp+0x10]
    0x2ce2b75: mov    rdi,rbx
    0x2ce2b78: mov    rsi,r14
    0x2ce2b7b: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce2b80: mov    edx,DWORD PTR [rsp+0x4]
    0x2ce2b84: mov    rdi,QWORD PTR [rsp+0x8]
    0x2ce2b89: mov    rsi,rbx
    0x2ce2b8c: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2ce2b91: xor    eax,eax
    0x2ce2b93: add    rsp,0x18
    0x2ce2b97: pop    rbx
    0x2ce2b98: pop    r14
    0x2ce2b9a: ret
    */
    xp2::unimplemented(0x2ce2b20);
}

// XP2 pending 0x2ce2ba0
int32_t IUnit::lGetOperationType(lua_State * L) {
    /* XP2 assembly
    0x2ce2ba0: push   r14
    0x2ce2ba2: push   rbx
    0x2ce2ba3: push   rax
    0x2ce2ba4: mov    r14,rdi
    0x2ce2ba7: mov    esi,0x1
    0x2ce2bac: mov    edx,0x1
    0x2ce2bb1: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2bb6: mov    rdi,rax
    0x2ce2bb9: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x2ce2bbe: mov    rbx,rax
    0x2ce2bc1: mov    rdi,rbx
    0x2ce2bc4: call   1f22ec0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::GetSize() const@plt>
    0x2ce2bc9: test   eax,eax
    0x2ce2bcb: je     2ce2be3
    0x2ce2bcd: mov    rdi,rbx
    0x2ce2bd0: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2bd5: mov    edi,DWORD PTR [rax]
    0x2ce2bd7: call   1e30480 <GameCore::Types::GetHash(GameCore::UnitOperationTypes)@plt>
    0x2ce2bdc: mov    rdi,r14
    0x2ce2bdf: mov    esi,eax
    0x2ce2be1: jmp    2ce2beb
    0x2ce2be3: mov    esi,0xffffffff
    0x2ce2be8: mov    rdi,r14
    0x2ce2beb: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2bf0: mov    eax,0x1
    0x2ce2bf5: add    rsp,0x8
    0x2ce2bf9: pop    rbx
    0x2ce2bfa: pop    r14
    0x2ce2bfc: ret
    */
    xp2::unimplemented(0x2ce2ba0);
}

// XP2 pending 0x2ce2c00
int32_t IUnit::lGetOperationParameter(lua_State * L) {
    /* XP2 assembly
    0x2ce2c00: push   rbp
    0x2ce2c01: push   r15
    0x2ce2c03: push   r14
    0x2ce2c05: push   r13
    0x2ce2c07: push   r12
    0x2ce2c09: push   rbx
    0x2ce2c0a: push   rax
    0x2ce2c0b: mov    rbx,rdi
    0x2ce2c0e: mov    esi,0x1
    0x2ce2c13: mov    edx,0x1
    0x2ce2c18: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2c1d: mov    r14,rax
    0x2ce2c20: mov    rdi,rbx
    0x2ce2c23: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ce2c28: xor    r15d,r15d
    0x2ce2c2b: cmp    eax,0x2
    0x2ce2c2e: jl     2ce2d53
    0x2ce2c34: mov    esi,0x2
    0x2ce2c39: mov    rdi,rbx
    0x2ce2c3c: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2ce2c41: mov    ebp,eax
    0x2ce2c43: mov    rdi,r14
    0x2ce2c46: call   1e43a20 <GameCore::Unit::Instance::GetOperationQueue() const@plt>
    0x2ce2c4b: mov    r13,rax
    0x2ce2c4e: mov    rdi,r13
    0x2ce2c51: call   1f22ec0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::GetSize() const@plt>
    0x2ce2c56: test   eax,eax
    0x2ce2c58: je     2ce2d53
    0x2ce2c5e: mov    DWORD PTR [rsp+0x4],ebp
    0x2ce2c62: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2ce2c67: mov    rbp,rax
    0x2ce2c6a: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce2c6e: mov    r12,QWORD PTR [rax+0x88]
    0x2ce2c75: mov    rdi,r13
    0x2ce2c78: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2c7d: mov    esi,DWORD PTR [rax]
    0x2ce2c7f: mov    rdi,rbp
    0x2ce2c82: call   r12
    0x2ce2c85: mov    rbp,rax
    0x2ce2c88: test   rbp,rbp
    0x2ce2c8b: je     2ce2d53
    0x2ce2c91: mov    eax,DWORD PTR [rsp+0x4]
    0x2ce2c95: cmp    eax,0x2e3e9c6b
    0x2ce2c9a: jle    2ce2d09
    0x2ce2c9c: cmp    eax,0x7d835547
    0x2ce2ca1: je     2ce2d2d
    0x2ce2ca7: cmp    eax,0x513d5f37
    0x2ce2cac: je     2ce2d17
    0x2ce2cae: cmp    eax,0x2e3e9c6c
    0x2ce2cb3: jne    2ce2d53
    0x2ce2cb9: mov    rax,QWORD PTR [rbp+0x0]
    0x2ce2cbd: mov    r12,QWORD PTR [rax+0x70]
    0x2ce2cc1: mov    rdi,r13
    0x2ce2cc4: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2cc9: mov    rdi,rbp
    0x2ce2ccc: mov    rsi,r14
    0x2ce2ccf: mov    rdx,rax
    0x2ce2cd2: call   r12
    0x2ce2cd5: mov    rbp,rax
    0x2ce2cd8: test   rbp,rbp
    0x2ce2cdb: je     2ce2d53
    0x2ce2cdd: mov    rdi,rbp
    0x2ce2ce0: call   1fb8a58 <GameCore::Map::Plot::Instance::GetX() const@plt>
    0x2ce2ce5: mov    rdi,rbx
    0x2ce2ce8: mov    esi,eax
    0x2ce2cea: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2cef: mov    rdi,rbp
    0x2ce2cf2: call   1fb8910 <GameCore::Map::Plot::Instance::GetY() const@plt>
    0x2ce2cf7: mov    rdi,rbx
    0x2ce2cfa: mov    esi,eax
    0x2ce2cfc: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2d01: mov    r15d,0x2
    0x2ce2d07: jmp    2ce2d53
    0x2ce2d09: cmp    eax,0xa783eab4
    0x2ce2d0e: je     2ce2d3a
    0x2ce2d10: cmp    eax,0xb7da8da
    0x2ce2d15: jne    2ce2d53
    0x2ce2d17: mov    rdi,r13
    0x2ce2d1a: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2d1f: mov    edi,DWORD PTR [rax]
    0x2ce2d21: call   1e30480 <GameCore::Types::GetHash(GameCore::UnitOperationTypes)@plt>
    0x2ce2d26: mov    rdi,rbx
    0x2ce2d29: mov    esi,eax
    0x2ce2d2b: jmp    2ce2d48
    0x2ce2d2d: mov    rdi,r13
    0x2ce2d30: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2d35: mov    esi,DWORD PTR [rax+0x4]
    0x2ce2d38: jmp    2ce2d45
    0x2ce2d3a: mov    rdi,r13
    0x2ce2d3d: call   1f2bfa0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const@plt>
    0x2ce2d42: mov    esi,DWORD PTR [rax+0x1c]
    0x2ce2d45: mov    rdi,rbx
    0x2ce2d48: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce2d4d: mov    r15d,0x1
    0x2ce2d53: mov    eax,r15d
    0x2ce2d56: add    rsp,0x8
    0x2ce2d5a: pop    rbx
    0x2ce2d5b: pop    r12
    0x2ce2d5d: pop    r13
    0x2ce2d5f: pop    r14
    0x2ce2d61: pop    r15
    0x2ce2d63: pop    rbp
    0x2ce2d64: ret
    */
    xp2::unimplemented(0x2ce2c00);
}

// XP2 pending 0x2ce2d70
int32_t IUnit::lGetParentID(lua_State * L) {
    /* XP2 assembly
    0x2ce2d70: push   r15
    0x2ce2d72: push   r14
    0x2ce2d74: push   r12
    0x2ce2d76: push   rbx
    0x2ce2d77: sub    rsp,0x18
    0x2ce2d7b: mov    r14,rdi
    0x2ce2d7e: mov    esi,0x1
    0x2ce2d83: mov    edx,0x1
    0x2ce2d88: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2d8d: mov    rbx,rax
    0x2ce2d90: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x2ce2d95: mov    r15,rax
    0x2ce2d98: lea    r12,[rsp+0x10]
    0x2ce2d9d: mov    rdi,r12
    0x2ce2da0: mov    rsi,rbx
    0x2ce2da3: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce2da8: mov    rdi,r15
    0x2ce2dab: mov    rsi,r12
    0x2ce2dae: call   1e96e10 <GameCore::ObjectPairing::Manager::GetParent(GameCore::Player::ComponentID const&) const@plt>
    0x2ce2db3: lea    rbx,[rsp+0x8]
    0x2ce2db8: mov    rdi,rbx
    0x2ce2dbb: mov    rsi,rax
    0x2ce2dbe: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2ce2dc3: mov    rdi,rbx
    0x2ce2dc6: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ce2dcb: mov    ecx,eax
    0x2ce2dcd: xor    eax,eax
    0x2ce2dcf: test   cl,cl
    0x2ce2dd1: je     2ce2de5
    0x2ce2dd3: lea    rsi,[rsp+0x8]
    0x2ce2dd8: mov    rdi,r14
    0x2ce2ddb: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2ce2de0: mov    eax,0x1
    0x2ce2de5: add    rsp,0x18
    0x2ce2de9: pop    rbx
    0x2ce2dea: pop    r12
    0x2ce2dec: pop    r14
    0x2ce2dee: pop    r15
    0x2ce2df0: ret
    */
    xp2::unimplemented(0x2ce2d70);
}

// XP2 pending 0x2ce2e00
int32_t IUnit::lGetChildIDs(lua_State * L) {
    /* XP2 assembly
    0x2ce2e00: push   rbp
    0x2ce2e01: push   r15
    0x2ce2e03: push   r14
    0x2ce2e05: push   r13
    0x2ce2e07: push   r12
    0x2ce2e09: push   rbx
    0x2ce2e0a: push   rax
    0x2ce2e0b: mov    r15,rdi
    0x2ce2e0e: mov    esi,0x1
    0x2ce2e13: mov    edx,0x1
    0x2ce2e18: call   1f981b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnit, GameCore::Unit::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce2e1d: mov    rbx,rax
    0x2ce2e20: call   1f1d1a0 <GameCore::ObjectPairing::Manager::GetInstance()@plt>
    0x2ce2e25: mov    rbp,rax
    0x2ce2e28: mov    r14,rsp
    0x2ce2e2b: mov    rdi,r14
    0x2ce2e2e: mov    rsi,rbx
    0x2ce2e31: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2ce2e36: mov    rdi,rbp
    0x2ce2e39: mov    rsi,r14
    0x2ce2e3c: call   1ef8d50 <GameCore::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const@plt>
    0x2ce2e41: mov    r14,rax
    0x2ce2e44: mov    rdi,r14
    0x2ce2e47: call   1e73360 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::empty() const@plt>
    0x2ce2e4c: xor    r12d,r12d
    0x2ce2e4f: test   al,al
    0x2ce2e51: jne    2ce2ec2
    0x2ce2e53: mov    rdi,r14
    0x2ce2e56: call   1f2cbd0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::size() const@plt>
    0x2ce2e5b: xor    edx,edx
    0x2ce2e5d: mov    rdi,r15
    0x2ce2e60: mov    esi,eax
    0x2ce2e62: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2ce2e67: mov    rdi,r14
    0x2ce2e6a: call   1e28ea0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin() const@plt>
    0x2ce2e6f: mov    rbx,rax
    0x2ce2e72: mov    rdi,r14
    0x2ce2e75: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x2ce2e7a: mov    r12d,0x1
    0x2ce2e80: cmp    rbx,rax
    0x2ce2e83: je     2ce2ec2
    0x2ce2e85: mov    r12d,0x1
    0x2ce2e8b: mov    ebp,0x1
    0x2ce2e90: mov    rdi,r15
    0x2ce2e93: mov    rsi,rbx
    0x2ce2e96: call   1e220b0 <Lua::Details::Push(lua_State*, GameCore::Player::ComponentID const&)@plt>
    0x2ce2e9b: lea    r13d,[rbp+0x1]
    0x2ce2e9f: mov    esi,0xfffffffe
    0x2ce2ea4: mov    rdi,r15
    0x2ce2ea7: mov    edx,ebp
    0x2ce2ea9: call   1e68e70 <lua_rawseti(lua_State*, int, int)@plt>
    0x2ce2eae: add    rbx,0x8
    0x2ce2eb2: mov    rdi,r14
    0x2ce2eb5: call   1fa32c0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end() const@plt>
    0x2ce2eba: mov    ebp,r13d
    0x2ce2ebd: cmp    rbx,rax
    0x2ce2ec0: jne    2ce2e90
    0x2ce2ec2: mov    eax,r12d
    0x2ce2ec5: add    rsp,0x8
    0x2ce2ec9: pop    rbx
    0x2ce2eca: pop    r12
    0x2ce2ecc: pop    r13
    0x2ce2ece: pop    r14
    0x2ce2ed0: pop    r15
    0x2ce2ed2: pop    rbp
    0x2ce2ed3: ret
    */
    xp2::unimplemented(0x2ce2e00);
}

// XP2 pending 0x2ce2ef0
int32_t IUnit::lChangeMovesRemaining(lua_State * L) {
    /* XP2 assembly
    0x2ce2ef0: mov    rsi,QWORD PTR [rip+0xe31771]        # 3b14668 <GameCore::Unit::Instance::ChangeMovesRemaining(FixedPointT<8u>)+0xeece78>
    0x2ce2ef7: xor    edx,edx
    0x2ce2ef9: jmp    1f97fc0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnit, GameCore::Unit::Instance>::BasicLuaMethod<bool, FixedPointT<8u> >(lua_State*, bool (GameCore::Unit::Instance::*)(FixedPointT<8u>))@plt>
    */
    xp2::unimplemented(0x2ce2ef0);
}

// XP2 pending 0x2ce2f00
int32_t IUnit::lSetActionCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce2f00: mov    rsi,QWORD PTR [rip+0xe2b2c1]        # 3b0e1c8 <GameCore::Unit::Instance::SetActionCharges(int)+0x14b3008>
    0x2ce2f07: xor    edx,edx
    0x2ce2f09: jmp    1f36c30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnit, GameCore::Unit::Instance>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Instance::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce2f00);
}

// XP2 pending 0x2ce2f10
int32_t IUnit::lChangeActionCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce2f10: mov    rsi,QWORD PTR [rip+0xe2dec1]        # 3b10dd8 <GameCore::Unit::Instance::ChangeActionCharges(int)+0xee81d8>
    0x2ce2f17: xor    edx,edx
    0x2ce2f19: jmp    1f36c30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnit, GameCore::Unit::Instance>::BasicLuaMethod<int>(lua_State*, void (GameCore::Unit::Instance::*)(int))@plt>
    */
    xp2::unimplemented(0x2ce2f10);
}

// XP2 pending 0x2ce2f20
int32_t IUnit::lIsHero(lua_State * L) {
    /* XP2 assembly
    0x2ce2f20: mov    rsi,QWORD PTR [rip+0xe31149]        # 3b14070 <GameCore::Unit::Instance::IsHero() const+0x14b9140>
    0x2ce2f27: xor    edx,edx
    0x2ce2f29: jmp    1f1ecf0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnit, GameCore::Unit::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Unit::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce2f20);
}

} // namespace GameCore::Lua
