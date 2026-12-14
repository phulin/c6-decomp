
#if 0 // XP2 scaffold
// GameCore::Definition::Route_ResourceCostCollectionBuilder
// XP2 pending 0x2216b20
GameCore::Definition::Route_ResourceCost * GameCore::Definition::Route_ResourceCostCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2216b20: push   r14
    0x2216b22: push   rbx
    0x2216b23: push   rax
    0x2216b24: mov    r14,rdi
    0x2216b27: mov    edi,0x40
    0x2216b2c: call   1e72570 <operator new(unsigned long)@plt>
    0x2216b31: mov    rbx,rax
    0x2216b34: xorps  xmm0,xmm0
    0x2216b37: movaps XMMWORD PTR [rbx+0x30],xmm0
    0x2216b3b: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x2216b3f: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2216b43: movaps XMMWORD PTR [rbx],xmm0
    0x2216b46: mov    rdi,rbx
    0x2216b49: call   1ed0b20 <GameCore::Definition::Route_ResourceCost::Route_ResourceCost()@plt>
    0x2216b4e: mov    rax,QWORD PTR [r14]
    0x2216b51: xor    esi,esi
    0x2216b53: mov    rdi,r14
    0x2216b56: call   QWORD PTR [rax+0xf8]
    0x2216b5c: mov    rdi,rbx
    0x2216b5f: mov    esi,eax
    0x2216b61: call   1ebe950 <GameCore::Definition::Route_ResourceCost::SetDatabaseRowId(int)@plt>
    0x2216b66: mov    rax,QWORD PTR [r14]
    0x2216b69: mov    esi,0x1
    0x2216b6e: mov    rdi,r14
    0x2216b71: call   QWORD PTR [rax+0xf8]
    0x2216b77: mov    rdi,rbx
    0x2216b7a: mov    esi,eax
    0x2216b7c: call   1f8b6c0 <GameCore::Definition::Route_ResourceCost::SetBuildWithUnitCost(int)@plt>
    0x2216b81: mov    rax,QWORD PTR [r14]
    0x2216b84: mov    esi,0x2
    0x2216b89: mov    rdi,r14
    0x2216b8c: call   QWORD PTR [rax+0xe8]
    0x2216b92: mov    rdi,rbx
    0x2216b95: mov    rsi,rax
    0x2216b98: call   1f187a0 <GameCore::Definition::Route_ResourceCost::SetResourceType(char const*)@plt>
    0x2216b9d: mov    rax,QWORD PTR [r14]
    0x2216ba0: mov    esi,0x3
    0x2216ba5: mov    rdi,r14
    0x2216ba8: call   QWORD PTR [rax+0xe8]
    0x2216bae: mov    rdi,rbx
    0x2216bb1: mov    rsi,rax
    0x2216bb4: call   1f0f1a0 <GameCore::Definition::Route_ResourceCost::SetRouteType(char const*)@plt>
    0x2216bb9: mov    rax,rbx
    0x2216bbc: add    rsp,0x8
    0x2216bc0: pop    rbx
    0x2216bc1: pop    r14
    0x2216bc3: ret
    0x2216bc4: mov    r14,rax
    0x2216bc7: mov    rdi,rbx
    0x2216bca: call   1e79f60 <operator delete(void*)@plt>
    0x2216bcf: mov    rdi,r14
    0x2216bd2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2216b20";
}
// XP2 pending 0x2216be0
const char * GameCore::Definition::Route_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2216be0: lea    rax,[rip+0xc2a448]        # 2e4102f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb40f>
    0x2216be7: ret
    */
    throw "TODO: reconstruct 0x2216be0";
}
// XP2 pending 0x2216bf0
const char * GameCore::Definition::Route_ResourceCostCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2216bf0: lea    rax,[rip+0xc2a461]        # 2e41058 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xb438>
    0x2216bf7: ret
    */
    throw "TODO: reconstruct 0x2216bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder
// XP2 pending 0x23209a0
const char * GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23209a0: lea    rax,[rip+0xb344ac]        # 2e54e53 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f233>
    0x23209a7: ret
    */
    throw "TODO: reconstruct 0x23209a0";
}
// XP2 pending 0x23209c0
void GameCore::Definition::Route_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23209c0: jmp    1e792b0 <GameCore::Definition::Route_ResourceCost::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x23209c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder
// XP2 pending 0x23209e0
const char * GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23209e0: lea    rax,[rip+0xb3450c]        # 2e54ef3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f2d3>
    0x23209e7: ret
    */
    throw "TODO: reconstruct 0x23209e0";
}
// XP2 pending 0x2320a40
void GameCore::Definition::Route_ResourceCostRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320a40: jmp    1f8b520 <GameCore::Definition::Route_ResourceCost::SetRouteReference(GameCore::Definition::Route const*)@plt>
    */
    throw "TODO: reconstruct 0x2320a40";
}
#endif // XP2 scaffold
