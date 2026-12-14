
#if 0 // XP2 scaffold
// GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder
// XP2 pending 0x231f4c0
const char * GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231f4c0: lea    rax,[rip+0xb34c21]        # 2e540e8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e4c8>
    0x231f4c7: ret
    */
    throw "TODO: reconstruct 0x231f4c0";
}
// XP2 pending 0x231f4d0
void GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    /* XP2 assembly
    0x231f4d0: jmp    1f267d0 <GameCore::Definition::Resolution::SetAiChangeCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x231f4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResolutionCollectionBuilder
// XP2 pending 0x2214d40
GameCore::Definition::Resolution * GameCore::Definition::ResolutionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2214d40: push   r14
    0x2214d42: push   rbx
    0x2214d43: push   rax
    0x2214d44: mov    rbx,rdi
    0x2214d47: mov    edi,0xf0
    0x2214d4c: call   1e72570 <operator new(unsigned long)@plt>
    0x2214d51: mov    r14,rax
    0x2214d54: xorps  xmm0,xmm0
    0x2214d57: movaps XMMWORD PTR [r14+0xe0],xmm0
    0x2214d5f: movaps XMMWORD PTR [r14+0xd0],xmm0
    0x2214d67: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x2214d6f: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x2214d77: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x2214d7f: movaps XMMWORD PTR [r14+0x90],xmm0
    0x2214d87: movaps XMMWORD PTR [r14+0x80],xmm0
    0x2214d8f: movaps XMMWORD PTR [r14+0x70],xmm0
    0x2214d94: movaps XMMWORD PTR [r14+0x60],xmm0
    0x2214d99: movaps XMMWORD PTR [r14+0x50],xmm0
    0x2214d9e: movaps XMMWORD PTR [r14+0x40],xmm0
    0x2214da3: movaps XMMWORD PTR [r14+0x30],xmm0
    0x2214da8: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2214dad: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2214db2: movaps XMMWORD PTR [r14],xmm0
    0x2214db6: mov    rdi,r14
    0x2214db9: call   1ec8530 <GameCore::Definition::Resolution::Resolution()@plt>
    0x2214dbe: mov    rax,QWORD PTR [rbx]
    0x2214dc1: xor    esi,esi
    0x2214dc3: mov    rdi,rbx
    0x2214dc6: call   QWORD PTR [rax+0xf8]
    0x2214dcc: mov    rdi,r14
    0x2214dcf: mov    esi,eax
    0x2214dd1: call   1ec72a0 <GameCore::Definition::Resolution::SetDatabaseRowId(int)@plt>
    0x2214dd6: mov    rax,QWORD PTR [rbx]
    0x2214dd9: mov    esi,0x1
    0x2214dde: mov    rdi,rbx
    0x2214de1: call   QWORD PTR [rax+0xd0]
    0x2214de7: cmp    eax,0x5
    0x2214dea: jne    2214df3
    0x2214dec: xor    esi,esi
    0x2214dee: mov    rdi,r14
    0x2214df1: jmp    2214e0a
    0x2214df3: mov    rax,QWORD PTR [rbx]
    0x2214df6: mov    esi,0x1
    0x2214dfb: mov    rdi,rbx
    0x2214dfe: call   QWORD PTR [rax+0xe8]
    0x2214e04: mov    rdi,r14
    0x2214e07: mov    rsi,rax
    0x2214e0a: call   1e144f0 <GameCore::Definition::Resolution::SetAILuaTargetChooser(char const*)@plt>
    0x2214e0f: mov    rax,QWORD PTR [rbx]
    0x2214e12: mov    esi,0x2
    0x2214e17: mov    rdi,rbx
    0x2214e1a: call   QWORD PTR [rax+0xd0]
    0x2214e20: cmp    eax,0x5
    0x2214e23: jne    2214e2c
    0x2214e25: xor    esi,esi
    0x2214e27: mov    rdi,r14
    0x2214e2a: jmp    2214e43
    0x2214e2c: mov    rax,QWORD PTR [rbx]
    0x2214e2f: mov    esi,0x2
    0x2214e34: mov    rdi,rbx
    0x2214e37: call   QWORD PTR [rax+0xe8]
    0x2214e3d: mov    rdi,r14
    0x2214e40: mov    rsi,rax
    0x2214e43: call   1ef6d90 <GameCore::Definition::Resolution::SetAITargetChooser(char const*)@plt>
    0x2214e48: mov    rax,QWORD PTR [rbx]
    0x2214e4b: mov    esi,0x3
    0x2214e50: mov    rdi,rbx
    0x2214e53: call   QWORD PTR [rax+0xd0]
    0x2214e59: cmp    eax,0x5
    0x2214e5c: jne    2214e65
    0x2214e5e: xor    esi,esi
    0x2214e60: mov    rdi,r14
    0x2214e63: jmp    2214e7c
    0x2214e65: mov    rax,QWORD PTR [rbx]
    0x2214e68: mov    esi,0x3
    0x2214e6d: mov    rdi,rbx
    0x2214e70: call   QWORD PTR [rax+0xe8]
    0x2214e76: mov    rdi,r14
    0x2214e79: mov    rsi,rax
    0x2214e7c: call   1e40320 <GameCore::Definition::Resolution::SetEarliestEra(char const*)@plt>
    0x2214e81: mov    rax,QWORD PTR [rbx]
    0x2214e84: mov    esi,0x4
    0x2214e89: mov    rdi,rbx
    0x2214e8c: call   QWORD PTR [rax+0xd0]
    0x2214e92: cmp    eax,0x5
    0x2214e95: jne    2214e9e
    0x2214e97: xor    esi,esi
    0x2214e99: mov    rdi,r14
    0x2214e9c: jmp    2214eb5
    0x2214e9e: mov    rax,QWORD PTR [rbx]
    0x2214ea1: mov    esi,0x4
    0x2214ea6: mov    rdi,rbx
    0x2214ea9: call   QWORD PTR [rax+0xe8]
    0x2214eaf: mov    rdi,r14
    0x2214eb2: mov    rsi,rax
    0x2214eb5: call   1e15700 <GameCore::Definition::Resolution::SetEffect1Description(char const*)@plt>
    0x2214eba: mov    rax,QWORD PTR [rbx]
    0x2214ebd: mov    esi,0x5
    0x2214ec2: mov    rdi,rbx
    0x2214ec5: call   QWORD PTR [rax+0xd0]
    0x2214ecb: cmp    eax,0x5
    0x2214ece: jne    2214ed7
    0x2214ed0: xor    esi,esi
    0x2214ed2: mov    rdi,r14
    0x2214ed5: jmp    2214eee
    0x2214ed7: mov    rax,QWORD PTR [rbx]
    0x2214eda: mov    esi,0x5
    0x2214edf: mov    rdi,rbx
    0x2214ee2: call   QWORD PTR [rax+0xe8]
    0x2214ee8: mov    rdi,r14
    0x2214eeb: mov    rsi,rax
    0x2214eee: call   1f3b6f0 <GameCore::Definition::Resolution::SetEffect2Description(char const*)@plt>
    0x2214ef3: mov    rax,QWORD PTR [rbx]
    0x2214ef6: mov    esi,0x6
    0x2214efb: mov    rdi,rbx
    0x2214efe: call   QWORD PTR [rax+0xf0]
    0x2214f04: movzx  esi,al
    0x2214f07: mov    rdi,r14
    0x2214f0a: call   1e161c0 <GameCore::Definition::Resolution::SetIsInjectionOnly(bool)@plt>
    0x2214f0f: mov    rax,QWORD PTR [rbx]
    0x2214f12: mov    esi,0x7
    0x2214f17: mov    rdi,rbx
    0x2214f1a: call   QWORD PTR [rax+0xd0]
    0x2214f20: cmp    eax,0x5
    0x2214f23: jne    2214f2c
    0x2214f25: xor    esi,esi
    0x2214f27: mov    rdi,r14
    0x2214f2a: jmp    2214f43
    0x2214f2c: mov    rax,QWORD PTR [rbx]
    0x2214f2f: mov    esi,0x7
    0x2214f34: mov    rdi,rbx
    0x2214f37: call   QWORD PTR [rax+0xe8]
    0x2214f3d: mov    rdi,r14
    0x2214f40: mov    rsi,rax
    0x2214f43: call   1e68670 <GameCore::Definition::Resolution::SetLatestEra(char const*)@plt>
    0x2214f48: mov    rax,QWORD PTR [rbx]
    0x2214f4b: mov    esi,0x8
    0x2214f50: mov    rdi,rbx
    0x2214f53: call   QWORD PTR [rax+0xe8]
    0x2214f59: mov    rdi,r14
    0x2214f5c: mov    rsi,rax
    0x2214f5f: call   1ef1260 <GameCore::Definition::Resolution::SetName(char const*)@plt>
    0x2214f64: mov    rax,QWORD PTR [rbx]
    0x2214f67: mov    esi,0x9
    0x2214f6c: mov    rdi,rbx
    0x2214f6f: call   QWORD PTR [rax+0xe8]
    0x2214f75: mov    rdi,r14
    0x2214f78: mov    rsi,rax
    0x2214f7b: call   1e982d0 <GameCore::Definition::Resolution::SetResolutionType(char const*)@plt>
    0x2214f80: mov    rax,QWORD PTR [rbx]
    0x2214f83: mov    esi,0xa
    0x2214f88: mov    rdi,rbx
    0x2214f8b: call   QWORD PTR [rax+0xe8]
    0x2214f91: mov    rdi,r14
    0x2214f94: mov    rsi,rax
    0x2214f97: call   1eadc70 <GameCore::Definition::Resolution::SetTargetKind(char const*)@plt>
    0x2214f9c: mov    rax,QWORD PTR [rbx]
    0x2214f9f: mov    esi,0xb
    0x2214fa4: mov    rdi,rbx
    0x2214fa7: call   QWORD PTR [rax+0xd0]
    0x2214fad: cmp    eax,0x5
    0x2214fb0: jne    2214fb9
    0x2214fb2: xor    esi,esi
    0x2214fb4: mov    rdi,r14
    0x2214fb7: jmp    2214fd0
    0x2214fb9: mov    rax,QWORD PTR [rbx]
    0x2214fbc: mov    esi,0xb
    0x2214fc1: mov    rdi,rbx
    0x2214fc4: call   QWORD PTR [rax+0xe8]
    0x2214fca: mov    rdi,r14
    0x2214fcd: mov    rsi,rax
    0x2214fd0: call   1e017d0 <GameCore::Definition::Resolution::SetValidationLua(char const*)@plt>
    0x2214fd5: mov    rax,r14
    0x2214fd8: add    rsp,0x8
    0x2214fdc: pop    rbx
    0x2214fdd: pop    r14
    0x2214fdf: ret
    0x2214fe0: mov    rbx,rax
    0x2214fe3: mov    rdi,r14
    0x2214fe6: call   1e79f60 <operator delete(void*)@plt>
    0x2214feb: mov    rdi,rbx
    0x2214fee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2214d40";
}
// XP2 pending 0x2215000
const char * GameCore::Definition::ResolutionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215000: lea    rax,[rip+0xc2b65e]        # 2e40665 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xaa45>
    0x2215007: ret
    */
    throw "TODO: reconstruct 0x2215000";
}
// XP2 pending 0x2215010
const char * GameCore::Definition::ResolutionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215010: lea    rax,[rip+0xc2b66f]        # 2e40686 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xaa66>
    0x2215017: ret
    */
    throw "TODO: reconstruct 0x2215010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ResolutionEffectsPropertyBuilder
// XP2 pending 0x231f4f0
const char * GameCore::Definition::ResolutionEffectsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231f4f0: lea    rax,[rip+0xb34c8d]        # 2e54184 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e564>
    0x231f4f7: ret
    */
    throw "TODO: reconstruct 0x231f4f0";
}
// XP2 pending 0x231f580
void GameCore::Definition::ResolutionEffectsPropertyBuilder::AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::ResolutionEffectReferenceCollection && effects) {
    /* XP2 assembly
    0x231f580: jmp    1f38950 <GameCore::Definition::Resolution::SetEffects(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>&&)@plt>
    */
    throw "TODO: reconstruct 0x231f580";
}
#endif // XP2 scaffold
