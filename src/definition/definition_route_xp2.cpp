
#if 0 // XP2 scaffold
// GameCore::Definition::Route_XP2CollectionBuilder
// XP2 pending 0x2216da0
GameCore::Definition::Route_XP2 * GameCore::Definition::Route_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216da0: push   r14
    0x2216da2: push   rbx
    0x2216da3: push   rax
    0x2216da4: mov    r14,rdi
    0x2216da7: mov    edi,0x50
    0x2216dac: call   1e72570 <operator new(unsigned long)@plt>
    0x2216db1: mov    rbx,rax
    0x2216db4: xorps  xmm0,xmm0
    0x2216db7: movaps XMMWORD PTR [rbx+0x40],xmm0
    0x2216dbb: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2216dbf: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2216dc3: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2216dc7: movaps XMMWORD PTR [rbx],xmm0
    0x2216dca: mov    rdi,rbx
    0x2216dcd: call   1e415f0 <GameCore::Definition::Route_XP2::Route_XP2()@plt>
    0x2216dd2: mov    rax,QWORD PTR [r14]
    0x2216dd5: xor    esi,esi
    0x2216dd7: mov    rdi,r14
    0x2216dda: call   QWORD PTR [rax+0xf8]
    0x2216de0: mov    rdi,rbx
    0x2216de3: mov    esi,eax
    0x2216de5: call   1e18080 <GameCore::Definition::Route_XP2::SetDatabaseRowId(int)@plt>
    0x2216dea: mov    rax,QWORD PTR [r14]
    0x2216ded: mov    esi,0x1
    0x2216df2: mov    rdi,r14
    0x2216df5: call   QWORD PTR [rax+0xf0]
    0x2216dfb: movzx  esi,al
    0x2216dfe: mov    rdi,rbx
    0x2216e01: call   1f41a40 <GameCore::Definition::Route_XP2::SetIsBuildOnlyWithUnit(bool)@plt>
    0x2216e06: mov    rax,QWORD PTR [r14]
    0x2216e09: mov    esi,0x2
    0x2216e0e: mov    rdi,r14
    0x2216e11: call   QWORD PTR [rax+0xf8]
    0x2216e17: mov    rdi,rbx
    0x2216e1a: mov    esi,eax
    0x2216e1c: call   1ee0fd0 <GameCore::Definition::Route_XP2::SetBuildWithUnitChargeCost(int)@plt>
    0x2216e21: mov    rax,QWORD PTR [r14]
    0x2216e24: mov    esi,0x3
    0x2216e29: mov    rdi,r14
    0x2216e2c: call   QWORD PTR [rax+0xd0]
    0x2216e32: cmp    eax,0x5
    0x2216e35: jne    2216e3e
    0x2216e37: xor    esi,esi
    0x2216e39: mov    rdi,rbx
    0x2216e3c: jmp    2216e55
    0x2216e3e: mov    rax,QWORD PTR [r14]
    0x2216e41: mov    esi,0x3
    0x2216e46: mov    rdi,r14
    0x2216e49: call   QWORD PTR [rax+0xe8]
    0x2216e4f: mov    rdi,rbx
    0x2216e52: mov    rsi,rax
    0x2216e55: call   1fa6ef0 <GameCore::Definition::Route_XP2::SetPrereqTech(char const*)@plt>
    0x2216e5a: mov    rax,QWORD PTR [r14]
    0x2216e5d: mov    esi,0x4
    0x2216e62: mov    rdi,r14
    0x2216e65: call   QWORD PTR [rax+0xe8]
    0x2216e6b: mov    rdi,rbx
    0x2216e6e: mov    rsi,rax
    0x2216e71: call   1e503b0 <GameCore::Definition::Route_XP2::SetRouteType(char const*)@plt>
    0x2216e76: mov    rax,rbx
    0x2216e79: add    rsp,0x8
    0x2216e7d: pop    rbx
    0x2216e7e: pop    r14
    0x2216e80: ret
    0x2216e81: mov    r14,rax
    0x2216e84: mov    rdi,rbx
    0x2216e87: call   1e79f60 <operator delete(void*)@plt>
    0x2216e8c: mov    rdi,r14
    0x2216e8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2216da0";
}
// XP2 pending 0x2216ea0
const char * GameCore::Definition::Route_XP2CollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216ea0: lea    rax,[rip+0xc2a289]        # 2e41130 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb510>
    0x2216ea7: ret
    */
    throw "TODO: reconstruct 0x2216ea0";
}
// XP2 pending 0x2216eb0
const char * GameCore::Definition::Route_XP2CollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216eb0: lea    rax,[rip+0xc2a299]        # 2e41150 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb530>
    0x2216eb7: ret
    */
    throw "TODO: reconstruct 0x2216eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder
// XP2 pending 0x2320ac0
const char * GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320ac0: lea    rax,[rip+0xb345f2]        # 2e550b9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f499>
    0x2320ac7: ret
    */
    throw "TODO: reconstruct 0x2320ac0";
}
// XP2 pending 0x2320ae0
void GameCore::Definition::Route_XP2PrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2320ae0: jmp    1e8d000 <GameCore::Definition::Route_XP2::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2320ae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_XP2RouteReferencePropertyBuilder
// XP2 pending 0x2320b00
const char * GameCore::Definition::Route_XP2RouteReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320b00: lea    rax,[rip+0xb3464c]        # 2e55153 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f533>
    0x2320b07: ret
    */
    throw "TODO: reconstruct 0x2320b00";
}
// XP2 pending 0x2320b10
void GameCore::Definition::Route_XP2RouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320b10: jmp    1e46150 <GameCore::Definition::Route_XP2::SetRouteReference(GameCore::Definition::Route const*)@plt>
    */
    throw "TODO: reconstruct 0x2320b10";
}
#endif // XP2 scaffold
