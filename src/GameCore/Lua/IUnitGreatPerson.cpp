#include "GameCore/Lua/IUnitGreatPerson.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce4660
void IUnitGreatPerson::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetIndividual", lGetIndividual);
    GameCore::Lua::detail::setMethod(L, t, "GetClass", lGetClass);
    GameCore::Lua::detail::setMethod(L, t, "GetActionCharges", lGetActionCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetIndividualHash", lGetIndividualHash);
}

// XP2 pending 0x2ce4720
int32_t IUnitGreatPerson::lGetIndividualHash(lua_State * L) {
    /* XP2 assembly
    0x2ce4720: push   r15
    0x2ce4722: push   r14
    0x2ce4724: push   rbx
    0x2ce4725: mov    r14,rdi
    0x2ce4728: mov    esi,0x1
    0x2ce472d: mov    edx,0x1
    0x2ce4732: call   1e1b430 <GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::GetInstance(lua_State*, int, bool)@plt>
    0x2ce4737: mov    rbx,rax
    0x2ce473a: mov    rdi,rbx
    0x2ce473d: call   1e934a0 <GameCore::Unit::GreatPerson::IsGreatPerson() const@plt>
    0x2ce4742: test   al,al
    0x2ce4744: je     2ce476f
    0x2ce4746: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x2ce474b: mov    r15,rax
    0x2ce474e: mov    rdi,rbx
    0x2ce4751: call   1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    0x2ce4756: mov    rdi,r15
    0x2ce4759: mov    esi,eax
    0x2ce475b: call   1f75080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::Find(unsigned int) const@plt>
    0x2ce4760: mov    rdi,rax
    0x2ce4763: call   1f2b1a0 <GameCore::Definition::GreatPersonIndividual::GetTypeHash() const@plt>
    0x2ce4768: mov    rdi,r14
    0x2ce476b: mov    esi,eax
    0x2ce476d: jmp    2ce4777
    0x2ce476f: mov    esi,0xffffffff
    0x2ce4774: mov    rdi,r14
    0x2ce4777: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ce477c: mov    eax,0x1
    0x2ce4781: pop    rbx
    0x2ce4782: pop    r14
    0x2ce4784: pop    r15
    0x2ce4786: ret
    */
    xp2::unimplemented(0x2ce4720);
}

// XP2 pending 0x2ce47a0
int32_t IUnitGreatPerson::lGetIndividual(lua_State * L) {
    /* XP2 assembly
    0x2ce47a0: mov    rsi,QWORD PTR [rip+0xe35d99]        # 3b1a540 <GameCore::Unit::GreatPerson::GetIndividual() const+0x16f0250>
    0x2ce47a7: xor    edx,edx
    0x2ce47a9: jmp    1e65ac0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::BasicLuaMethod<GameCore::GreatPersonIndividualTypes>(lua_State*, GameCore::GreatPersonIndividualTypes (GameCore::Unit::GreatPerson::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce47a0);
}

// XP2 pending 0x2ce47b0
int32_t IUnitGreatPerson::lGetClass(lua_State * L) {
    /* XP2 assembly
    0x2ce47b0: mov    rsi,QWORD PTR [rip+0xe2b6a9]        # 3b0fe60 <GameCore::Unit::GreatPerson::GetClass() const+0x16e6110>
    0x2ce47b7: xor    edx,edx
    0x2ce47b9: jmp    1ec4d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::BasicLuaMethod<GameCore::GreatPersonClassTypes>(lua_State*, GameCore::GreatPersonClassTypes (GameCore::Unit::GreatPerson::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce47b0);
}

// XP2 pending 0x2ce47c0
int32_t IUnitGreatPerson::lGetActionCharges(lua_State * L) {
    /* XP2 assembly
    0x2ce47c0: mov    rsi,QWORD PTR [rip+0xe36871]        # 3b1b038 <GameCore::Unit::GreatPerson::GetActionCharges() const+0x1317b08>
    0x2ce47c7: xor    edx,edx
    0x2ce47c9: jmp    1fa6f30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>::BasicLuaMethod<int>(lua_State*, int (GameCore::Unit::GreatPerson::*)() const)@plt>
    */
    xp2::unimplemented(0x2ce47c0);
}

} // namespace GameCore::Lua
