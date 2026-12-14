
#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ConsumptionCollectionBuilder
// XP2 pending 0x2215b20
GameCore::Definition::Resource_Consumption * GameCore::Definition::Resource_ConsumptionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2215b20: push   r14
    0x2215b22: push   rbx
    0x2215b23: push   rax
    0x2215b24: mov    rbx,rdi
    0x2215b27: mov    edi,0x60
    0x2215b2c: call   1e72570 <operator new(unsigned long)@plt>
    0x2215b31: mov    r14,rax
    0x2215b34: xorps  xmm0,xmm0
    0x2215b37: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2215b3c: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2215b41: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2215b46: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2215b4b: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2215b50: movaps XMMWORD PTR [r14],xmm0
    0x2215b54: mov    rdi,r14
    0x2215b57: call   1f47930 <GameCore::Definition::Resource_Consumption::Resource_Consumption()@plt>
    0x2215b5c: mov    rax,QWORD PTR [rbx]
    0x2215b5f: xor    esi,esi
    0x2215b61: mov    rdi,rbx
    0x2215b64: call   QWORD PTR [rax+0xf8]
    0x2215b6a: mov    rdi,r14
    0x2215b6d: mov    esi,eax
    0x2215b6f: call   1fb7960 <GameCore::Definition::Resource_Consumption::SetDatabaseRowId(int)@plt>
    0x2215b74: mov    rax,QWORD PTR [rbx]
    0x2215b77: mov    esi,0x1
    0x2215b7c: mov    rdi,rbx
    0x2215b7f: call   QWORD PTR [rax+0xf0]
    0x2215b85: movzx  esi,al
    0x2215b88: mov    rdi,r14
    0x2215b8b: call   1e11040 <GameCore::Definition::Resource_Consumption::SetIsAccumulate(bool)@plt>
    0x2215b90: mov    rax,QWORD PTR [rbx]
    0x2215b93: mov    esi,0x2
    0x2215b98: mov    rdi,rbx
    0x2215b9b: call   QWORD PTR [rax+0xf8]
    0x2215ba1: mov    rdi,r14
    0x2215ba4: mov    esi,eax
    0x2215ba6: call   1e09910 <GameCore::Definition::Resource_Consumption::SetBaseExtractionRate(int)@plt>
    0x2215bab: mov    rax,QWORD PTR [rbx]
    0x2215bae: mov    esi,0x3
    0x2215bb3: mov    rdi,rbx
    0x2215bb6: call   QWORD PTR [rax+0xf8]
    0x2215bbc: mov    rdi,r14
    0x2215bbf: mov    esi,eax
    0x2215bc1: call   1e95690 <GameCore::Definition::Resource_Consumption::SetCO2perkWh(int)@plt>
    0x2215bc6: mov    rax,QWORD PTR [rbx]
    0x2215bc9: mov    esi,0x4
    0x2215bce: mov    rdi,rbx
    0x2215bd1: call   QWORD PTR [rax+0xf8]
    0x2215bd7: mov    rdi,r14
    0x2215bda: mov    esi,eax
    0x2215bdc: call   1ef75b0 <GameCore::Definition::Resource_Consumption::SetImprovedExtractionRate(int)@plt>
    0x2215be1: mov    rax,QWORD PTR [rbx]
    0x2215be4: mov    esi,0x5
    0x2215be9: mov    rdi,rbx
    0x2215bec: call   QWORD PTR [rax+0xd0]
    0x2215bf2: cmp    eax,0x5
    0x2215bf5: jne    2215bfe
    0x2215bf7: xor    esi,esi
    0x2215bf9: mov    rdi,r14
    0x2215bfc: jmp    2215c15
    0x2215bfe: mov    rax,QWORD PTR [rbx]
    0x2215c01: mov    esi,0x5
    0x2215c06: mov    rdi,rbx
    0x2215c09: call   QWORD PTR [rax+0xe8]
    0x2215c0f: mov    rdi,r14
    0x2215c12: mov    rsi,rax
    0x2215c15: call   1f593a0 <GameCore::Definition::Resource_Consumption::SetObsoleteTech(char const*)@plt>
    0x2215c1a: mov    rax,QWORD PTR [rbx]
    0x2215c1d: mov    esi,0x6
    0x2215c22: mov    rdi,rbx
    0x2215c25: call   QWORD PTR [rax+0xf8]
    0x2215c2b: mov    rdi,r14
    0x2215c2e: mov    esi,eax
    0x2215c30: call   1e057f0 <GameCore::Definition::Resource_Consumption::SetPowerProvided(int)@plt>
    0x2215c35: mov    rax,QWORD PTR [rbx]
    0x2215c38: mov    esi,0x7
    0x2215c3d: mov    rdi,rbx
    0x2215c40: call   QWORD PTR [rax+0xe8]
    0x2215c46: mov    rdi,r14
    0x2215c49: mov    rsi,rax
    0x2215c4c: call   1f20da0 <GameCore::Definition::Resource_Consumption::SetResourceType(char const*)@plt>
    0x2215c51: mov    rax,QWORD PTR [rbx]
    0x2215c54: mov    esi,0x8
    0x2215c59: mov    rdi,rbx
    0x2215c5c: call   QWORD PTR [rax+0xf8]
    0x2215c62: mov    rdi,r14
    0x2215c65: mov    esi,eax
    0x2215c67: call   1e34510 <GameCore::Definition::Resource_Consumption::SetStockpileCap(int)@plt>
    0x2215c6c: mov    rax,r14
    0x2215c6f: add    rsp,0x8
    0x2215c73: pop    rbx
    0x2215c74: pop    r14
    0x2215c76: ret
    0x2215c77: mov    rbx,rax
    0x2215c7a: mov    rdi,r14
    0x2215c7d: call   1e79f60 <operator delete(void*)@plt>
    0x2215c82: mov    rdi,rbx
    0x2215c85: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2215b20";
}
// XP2 pending 0x2215c90
const char * GameCore::Definition::Resource_ConsumptionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215c90: lea    rax,[rip+0xc2adfa]        # 2e40a91 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xae71>
    0x2215c97: ret
    */
    throw "TODO: reconstruct 0x2215c90";
}
// XP2 pending 0x2215ca0
const char * GameCore::Definition::Resource_ConsumptionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215ca0: lea    rax,[rip+0xc2ae14]        # 2e40abb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xae9b>
    0x2215ca7: ret
    */
    throw "TODO: reconstruct 0x2215ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder
// XP2 pending 0x23204b0
const char * GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23204b0: lea    rax,[rip+0xb344d2]        # 2e54989 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ed69>
    0x23204b7: ret
    */
    throw "TODO: reconstruct 0x23204b0";
}
// XP2 pending 0x23204d0
void GameCore::Definition::Resource_ConsumptionResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23204d0: jmp    1f2f6f0 <GameCore::Definition::Resource_Consumption::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    throw "TODO: reconstruct 0x23204d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder
// XP2 pending 0x23204f0
const char * GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23204f0: lea    rax,[rip+0xb34533]        # 2e54a2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ee0a>
    0x23204f7: ret
    */
    throw "TODO: reconstruct 0x23204f0";
}
// XP2 pending 0x2320500
void GameCore::Definition::Resource_ConsumptionTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Consumption * resource_Consumption, const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x2320500: jmp    1e1e780 <GameCore::Definition::Resource_Consumption::SetTechnologyReference(GameCore::Definition::Technology const*)@plt>
    */
    throw "TODO: reconstruct 0x2320500";
}
#endif // XP2 scaffold
