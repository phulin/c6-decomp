
#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeedCollectionBuilder
// XP2 pending 0x21f9b50
GameCore::Definition::GameSpeed * GameCore::Definition::GameSpeedCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21f9b50: push   r14
    0x21f9b52: push   rbx
    0x21f9b53: push   rax
    0x21f9b54: mov    rbx,rdi
    0x21f9b57: mov    edi,0x88
    0x21f9b5c: call   1e72570 <operator new(unsigned long)@plt>
    0x21f9b61: mov    r14,rax
    0x21f9b64: xorps  xmm0,xmm0
    0x21f9b67: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21f9b6c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21f9b71: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21f9b76: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21f9b7b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21f9b80: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21f9b85: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21f9b8a: movaps XMMWORD PTR [r14],xmm0
    0x21f9b8e: mov    QWORD PTR [r14+0x80],0x0
    0x21f9b99: mov    rdi,r14
    0x21f9b9c: call   1fa9c30 <GameCore::Definition::GameSpeed::GameSpeed()@plt>
    0x21f9ba1: mov    rax,QWORD PTR [rbx]
    0x21f9ba4: xor    esi,esi
    0x21f9ba6: mov    rdi,rbx
    0x21f9ba9: call   QWORD PTR [rax+0xf8]
    0x21f9baf: mov    rdi,r14
    0x21f9bb2: mov    esi,eax
    0x21f9bb4: call   1f10470 <GameCore::Definition::GameSpeed::SetDatabaseRowId(int)@plt>
    0x21f9bb9: mov    rax,QWORD PTR [rbx]
    0x21f9bbc: mov    esi,0x1
    0x21f9bc1: mov    rdi,rbx
    0x21f9bc4: call   QWORD PTR [rax+0xf8]
    0x21f9bca: mov    rdi,r14
    0x21f9bcd: mov    esi,eax
    0x21f9bcf: call   1e80410 <GameCore::Definition::GameSpeed::SetCivicUnlockMaxCost(int)@plt>
    0x21f9bd4: mov    rax,QWORD PTR [rbx]
    0x21f9bd7: mov    esi,0x2
    0x21f9bdc: mov    rdi,rbx
    0x21f9bdf: call   QWORD PTR [rax+0xf8]
    0x21f9be5: mov    rdi,r14
    0x21f9be8: mov    esi,eax
    0x21f9bea: call   1e7f290 <GameCore::Definition::GameSpeed::SetCivicUnlockMinCost(int)@plt>
    0x21f9bef: mov    rax,QWORD PTR [rbx]
    0x21f9bf2: mov    esi,0x3
    0x21f9bf7: mov    rdi,rbx
    0x21f9bfa: call   QWORD PTR [rax+0xf8]
    0x21f9c00: mov    rdi,r14
    0x21f9c03: mov    esi,eax
    0x21f9c05: call   1f45240 <GameCore::Definition::GameSpeed::SetCivicUnlockPerTurnDrop(int)@plt>
    0x21f9c0a: mov    rax,QWORD PTR [rbx]
    0x21f9c0d: mov    esi,0x4
    0x21f9c12: mov    rdi,rbx
    0x21f9c15: call   QWORD PTR [rax+0xf8]
    0x21f9c1b: mov    rdi,r14
    0x21f9c1e: mov    esi,eax
    0x21f9c20: call   1f57ab0 <GameCore::Definition::GameSpeed::SetCostMultiplier(int)@plt>
    0x21f9c25: mov    rax,QWORD PTR [rbx]
    0x21f9c28: mov    esi,0x5
    0x21f9c2d: mov    rdi,rbx
    0x21f9c30: call   QWORD PTR [rax+0xd0]
    0x21f9c36: cmp    eax,0x5
    0x21f9c39: jne    21f9c42
    0x21f9c3b: xor    esi,esi
    0x21f9c3d: mov    rdi,r14
    0x21f9c40: jmp    21f9c59
    0x21f9c42: mov    rax,QWORD PTR [rbx]
    0x21f9c45: mov    esi,0x5
    0x21f9c4a: mov    rdi,rbx
    0x21f9c4d: call   QWORD PTR [rax+0xe8]
    0x21f9c53: mov    rdi,r14
    0x21f9c56: mov    rsi,rax
    0x21f9c59: call   1e83320 <GameCore::Definition::GameSpeed::SetDescription(char const*)@plt>
    0x21f9c5e: mov    rax,QWORD PTR [rbx]
    0x21f9c61: mov    esi,0x6
    0x21f9c66: mov    rdi,rbx
    0x21f9c69: call   QWORD PTR [rax+0xe8]
    0x21f9c6f: mov    rdi,r14
    0x21f9c72: mov    rsi,rax
    0x21f9c75: call   1f11ae0 <GameCore::Definition::GameSpeed::SetGameSpeedType(char const*)@plt>
    0x21f9c7a: mov    rax,QWORD PTR [rbx]
    0x21f9c7d: mov    esi,0x7
    0x21f9c82: mov    rdi,rbx
    0x21f9c85: call   QWORD PTR [rax+0xd0]
    0x21f9c8b: cmp    eax,0x5
    0x21f9c8e: jne    21f9c97
    0x21f9c90: xor    esi,esi
    0x21f9c92: mov    rdi,r14
    0x21f9c95: jmp    21f9cae
    0x21f9c97: mov    rax,QWORD PTR [rbx]
    0x21f9c9a: mov    esi,0x7
    0x21f9c9f: mov    rdi,rbx
    0x21f9ca2: call   QWORD PTR [rax+0xe8]
    0x21f9ca8: mov    rdi,r14
    0x21f9cab: mov    rsi,rax
    0x21f9cae: call   1efa4b0 <GameCore::Definition::GameSpeed::SetName(char const*)@plt>
    0x21f9cb3: mov    rax,r14
    0x21f9cb6: add    rsp,0x8
    0x21f9cba: pop    rbx
    0x21f9cbb: pop    r14
    0x21f9cbd: ret
    0x21f9cbe: mov    rbx,rax
    0x21f9cc1: mov    rdi,r14
    0x21f9cc4: call   1e79f60 <operator delete(void*)@plt>
    0x21f9cc9: mov    rdi,rbx
    0x21f9ccc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21f9b50";
}
// XP2 pending 0x21f9ce0
const char * GameCore::Definition::GameSpeedCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21f9ce0: lea    rax,[rip+0xc41479]        # 2e3b160 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5540>
    0x21f9ce7: ret
    */
    throw "TODO: reconstruct 0x21f9ce0";
}
// XP2 pending 0x21f9cf0
const char * GameCore::Definition::GameSpeedCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21f9cf0: lea    rax,[rip+0xc41489]        # 2e3b180 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5560>
    0x21f9cf7: ret
    */
    throw "TODO: reconstruct 0x21f9cf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder
// XP2 pending 0x2293a50
const char * GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293a50: lea    rax,[rip+0xbb91f4]        # 2e4cc4b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1702b>
    0x2293a57: ret
    */
    throw "TODO: reconstruct 0x2293a50";
}
// XP2 pending 0x2293b10
void GameCore::Definition::GameSpeedGameSpeedScalingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection) {
    /* XP2 assembly
    0x2293b10: jmp    1e9b200 <GameCore::Definition::GameSpeed::SetGameSpeedScalingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>&&)@plt>
    */
    throw "TODO: reconstruct 0x2293b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder
// XP2 pending 0x2293e00
const char * GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293e00: lea    rax,[rip+0xbb8ede]        # 2e4cce5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x170c5>
    0x2293e07: ret
    */
    throw "TODO: reconstruct 0x2293e00";
}
// XP2 pending 0x2293e90
void GameCore::Definition::GameSpeedGameSpeedTurnCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection) {
    /* XP2 assembly
    0x2293e90: jmp    1e9e080 <GameCore::Definition::GameSpeed::SetGameSpeedTurnCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>&&)@plt>
    */
    throw "TODO: reconstruct 0x2293e90";
}
#endif // XP2 scaffold
