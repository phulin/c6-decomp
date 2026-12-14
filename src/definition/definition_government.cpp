
#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentCollectionBuilder
// XP2 pending 0x21fab80
GameCore::Definition::Government * GameCore::Definition::GovernmentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fab80: push   r14
    0x21fab82: push   rbx
    0x21fab83: push   rax
    0x21fab84: mov    rbx,rdi
    0x21fab87: mov    edi,0xd0
    0x21fab8c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fab91: mov    r14,rax
    0x21fab94: xorps  xmm0,xmm0
    0x21fab97: movaps XMMWORD PTR [r14+0xc0],xmm0
    0x21fab9f: movaps XMMWORD PTR [r14+0xb0],xmm0
    0x21faba7: movaps XMMWORD PTR [r14+0xa0],xmm0
    0x21fabaf: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21fabb7: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21fabbf: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21fabc4: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21fabc9: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21fabce: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21fabd3: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21fabd8: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21fabdd: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21fabe2: movaps XMMWORD PTR [r14],xmm0
    0x21fabe6: mov    rdi,r14
    0x21fabe9: call   1e8b540 <GameCore::Definition::Government::Government()@plt>
    0x21fabee: mov    rax,QWORD PTR [rbx]
    0x21fabf1: xor    esi,esi
    0x21fabf3: mov    rdi,rbx
    0x21fabf6: call   QWORD PTR [rax+0xf8]
    0x21fabfc: mov    rdi,r14
    0x21fabff: mov    esi,eax
    0x21fac01: call   1e6fa70 <GameCore::Definition::Government::SetDatabaseRowId(int)@plt>
    0x21fac06: mov    rax,QWORD PTR [rbx]
    0x21fac09: mov    esi,0x1
    0x21fac0e: mov    rdi,rbx
    0x21fac11: call   QWORD PTR [rax+0xe8]
    0x21fac17: mov    rdi,r14
    0x21fac1a: mov    rsi,rax
    0x21fac1d: call   1eed270 <GameCore::Definition::Government::SetAccumulatedBonusDesc(char const*)@plt>
    0x21fac22: mov    rax,QWORD PTR [rbx]
    0x21fac25: mov    esi,0x2
    0x21fac2a: mov    rdi,rbx
    0x21fac2d: call   QWORD PTR [rax+0xe8]
    0x21fac33: mov    rdi,r14
    0x21fac36: mov    rsi,rax
    0x21fac39: call   1e74670 <GameCore::Definition::Government::SetAccumulatedBonusShortDesc(char const*)@plt>
    0x21fac3e: mov    rax,QWORD PTR [rbx]
    0x21fac41: mov    esi,0x3
    0x21fac46: mov    rdi,rbx
    0x21fac49: call   QWORD PTR [rax+0xe8]
    0x21fac4f: mov    rdi,r14
    0x21fac52: mov    rsi,rax
    0x21fac55: call   1e47170 <GameCore::Definition::Government::SetBonusType(char const*)@plt>
    0x21fac5a: mov    rax,QWORD PTR [rbx]
    0x21fac5d: mov    esi,0x4
    0x21fac62: mov    rdi,rbx
    0x21fac65: call   QWORD PTR [rax+0xe8]
    0x21fac6b: mov    rdi,r14
    0x21fac6e: mov    rsi,rax
    0x21fac71: call   1e844f0 <GameCore::Definition::Government::SetGovernmentType(char const*)@plt>
    0x21fac76: mov    rax,QWORD PTR [rbx]
    0x21fac79: mov    esi,0x5
    0x21fac7e: mov    rdi,rbx
    0x21fac81: call   QWORD PTR [rax+0xf8]
    0x21fac87: mov    rdi,r14
    0x21fac8a: mov    esi,eax
    0x21fac8c: call   1f1d5a0 <GameCore::Definition::Government::SetInfluencePointsPerTurn(int)@plt>
    0x21fac91: mov    rax,QWORD PTR [rbx]
    0x21fac94: mov    esi,0x6
    0x21fac99: mov    rdi,rbx
    0x21fac9c: call   QWORD PTR [rax+0xf8]
    0x21faca2: mov    rdi,r14
    0x21faca5: mov    esi,eax
    0x21faca7: call   1f08d30 <GameCore::Definition::Government::SetInfluencePointsThreshold(int)@plt>
    0x21facac: mov    rax,QWORD PTR [rbx]
    0x21facaf: mov    esi,0x7
    0x21facb4: mov    rdi,rbx
    0x21facb7: call   QWORD PTR [rax+0xf8]
    0x21facbd: mov    rdi,r14
    0x21facc0: mov    esi,eax
    0x21facc2: call   1e2e6f0 <GameCore::Definition::Government::SetInfluenceTokensPerThreshold(int)@plt>
    0x21facc7: mov    rax,QWORD PTR [rbx]
    0x21facca: mov    esi,0x8
    0x21faccf: mov    rdi,rbx
    0x21facd2: call   QWORD PTR [rax+0xe8]
    0x21facd8: mov    rdi,r14
    0x21facdb: mov    rsi,rax
    0x21facde: call   1f681f0 <GameCore::Definition::Government::SetInherentBonusDesc(char const*)@plt>
    0x21face3: mov    rax,QWORD PTR [rbx]
    0x21face6: mov    esi,0x9
    0x21faceb: mov    rdi,rbx
    0x21facee: call   QWORD PTR [rax+0xe8]
    0x21facf4: mov    rdi,r14
    0x21facf7: mov    rsi,rax
    0x21facfa: call   1ebc750 <GameCore::Definition::Government::SetName(char const*)@plt>
    0x21facff: mov    rax,QWORD PTR [rbx]
    0x21fad02: mov    esi,0xa
    0x21fad07: mov    rdi,rbx
    0x21fad0a: call   QWORD PTR [rax+0xf8]
    0x21fad10: mov    rdi,r14
    0x21fad13: mov    esi,eax
    0x21fad15: call   1e905a0 <GameCore::Definition::Government::SetOtherGovernmentIntolerance(int)@plt>
    0x21fad1a: mov    rax,QWORD PTR [rbx]
    0x21fad1d: mov    esi,0xb
    0x21fad22: mov    rdi,rbx
    0x21fad25: call   QWORD PTR [rax+0xd0]
    0x21fad2b: cmp    eax,0x5
    0x21fad2e: jne    21fad37
    0x21fad30: xor    esi,esi
    0x21fad32: mov    rdi,r14
    0x21fad35: jmp    21fad4e
    0x21fad37: mov    rax,QWORD PTR [rbx]
    0x21fad3a: mov    esi,0xb
    0x21fad3f: mov    rdi,rbx
    0x21fad42: call   QWORD PTR [rax+0xe8]
    0x21fad48: mov    rdi,r14
    0x21fad4b: mov    rsi,rax
    0x21fad4e: call   1ed7d30 <GameCore::Definition::Government::SetPolicyToUnlock(char const*)@plt>
    0x21fad53: mov    rax,QWORD PTR [rbx]
    0x21fad56: mov    esi,0xc
    0x21fad5b: mov    rdi,rbx
    0x21fad5e: call   QWORD PTR [rax+0xd0]
    0x21fad64: cmp    eax,0x5
    0x21fad67: jne    21fad70
    0x21fad69: xor    esi,esi
    0x21fad6b: mov    rdi,r14
    0x21fad6e: jmp    21fad87
    0x21fad70: mov    rax,QWORD PTR [rbx]
    0x21fad73: mov    esi,0xc
    0x21fad78: mov    rdi,rbx
    0x21fad7b: call   QWORD PTR [rax+0xe8]
    0x21fad81: mov    rdi,r14
    0x21fad84: mov    rsi,rax
    0x21fad87: call   1e83f80 <GameCore::Definition::Government::SetPrereqCivic(char const*)@plt>
    0x21fad8c: mov    rax,QWORD PTR [rbx]
    0x21fad8f: mov    esi,0xd
    0x21fad94: mov    rdi,rbx
    0x21fad97: call   QWORD PTR [rax+0xd0]
    0x21fad9d: cmp    eax,0x5
    0x21fada0: jne    21fada9
    0x21fada2: xor    esi,esi
    0x21fada4: mov    rdi,r14
    0x21fada7: jmp    21fadc0
    0x21fada9: mov    rax,QWORD PTR [rbx]
    0x21fadac: mov    esi,0xd
    0x21fadb1: mov    rdi,rbx
    0x21fadb4: call   QWORD PTR [rax+0xe8]
    0x21fadba: mov    rdi,r14
    0x21fadbd: mov    rsi,rax
    0x21fadc0: call   1f91fd0 <GameCore::Definition::Government::SetTier(char const*)@plt>
    0x21fadc5: mov    rax,r14
    0x21fadc8: add    rsp,0x8
    0x21fadcc: pop    rbx
    0x21fadcd: pop    r14
    0x21fadcf: ret
    0x21fadd0: mov    rbx,rax
    0x21fadd3: mov    rdi,r14
    0x21fadd6: call   1e79f60 <operator delete(void*)@plt>
    0x21faddb: mov    rdi,rbx
    0x21fadde: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fab80";
}
// XP2 pending 0x21fadf0
const char * GameCore::Definition::GovernmentCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fadf0: lea    rax,[rip+0xc40893]        # 2e3b68a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5a6a>
    0x21fadf7: ret
    */
    throw "TODO: reconstruct 0x21fadf0";
}
// XP2 pending 0x21fae00
const char * GameCore::Definition::GovernmentCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fae00: lea    rax,[rip+0xc408a4]        # 2e3b6ab <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5a8b>
    0x21fae07: ret
    */
    throw "TODO: reconstruct 0x21fae00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder
// XP2 pending 0x22949a0
const char * GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22949a0: lea    rax,[rip+0xbb8655]        # 2e4cffc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x173dc>
    0x22949a7: ret
    */
    throw "TODO: reconstruct 0x22949a0";
}
// XP2 pending 0x2294a50
void GameCore::Definition::GovernmentGovernmentSlotsReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference) {
    /* XP2 assembly
    0x2294a50: jmp    1fb4910 <GameCore::Definition::Government::SetGovernmentSlotsReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>&&)@plt>
    */
    throw "TODO: reconstruct 0x2294a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder
// XP2 pending 0x2294d40
const char * GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294d40: lea    rax,[rip+0xbb8355]        # 2e4d09c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1747c>
    0x2294d47: ret
    */
    throw "TODO: reconstruct 0x2294d40";
}
// XP2 pending 0x2294d50
void GameCore::Definition::GovernmentPolicyToUnlockReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Policy * policyToUnlockReference) {
    /* XP2 assembly
    0x2294d50: jmp    1e8fdc0 <GameCore::Definition::Government::SetPolicyToUnlockReference(GameCore::Definition::Policy const*)@plt>
    */
    throw "TODO: reconstruct 0x2294d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder
// XP2 pending 0x2294d70
const char * GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294d70: lea    rax,[rip+0xbb83bc]        # 2e4d133 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17513>
    0x2294d77: ret
    */
    throw "TODO: reconstruct 0x2294d70";
}
// XP2 pending 0x2294d80
void GameCore::Definition::GovernmentPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government * government, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2294d80: jmp    1f662d0 <GameCore::Definition::Government::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    throw "TODO: reconstruct 0x2294d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder
// XP2 pending 0x2294da0
const char * GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294da0: lea    rax,[rip+0xbb841d]        # 2e4d1c4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x175a4>
    0x2294da7: ret
    */
    throw "TODO: reconstruct 0x2294da0";
}
// XP2 pending 0x2294db0
void GameCore::Definition::GovernmentStartingGovernmentCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Government * government, GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    /* XP2 assembly
    0x2294db0: jmp    1ebe260 <GameCore::Definition::Government::SetStartingGovernmentCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>&&)@plt>
    */
    throw "TODO: reconstruct 0x2294db0";
}
#endif // XP2 scaffold
