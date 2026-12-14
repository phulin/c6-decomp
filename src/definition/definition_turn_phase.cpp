
#if 0 // XP2 scaffold
// GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder
// XP2 pending 0x2323790
const char * GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323790: lea    rax,[rip+0xb33ca1]        # 2e57438 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21818>
    0x2323797: ret
    */
    throw "TODO: reconstruct 0x2323790";
}
// XP2 pending 0x2323800
void GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * activeSegment) {
    /* XP2 assembly
    0x2323800: jmp    1fa4570 <GameCore::Definition::TurnPhase::SetActiveSegment(GameCore::Definition::TurnSegment const*)@plt>
    */
    throw "TODO: reconstruct 0x2323800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnPhaseCollectionBuilder
// XP2 pending 0x221a820
GameCore::Definition::TurnPhase * GameCore::Definition::TurnPhaseCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221a820: push   r15
    0x221a822: push   r14
    0x221a824: push   rbx
    0x221a825: sub    rsp,0x10
    0x221a829: mov    rbx,rdi
    0x221a82c: mov    edi,0x70
    0x221a831: call   1e72570 <operator new(unsigned long)@plt>
    0x221a836: mov    r14,rax
    0x221a839: xorps  xmm0,xmm0
    0x221a83c: movaps XMMWORD PTR [r14+0x60],xmm0
    0x221a841: movaps XMMWORD PTR [r14+0x50],xmm0
    0x221a846: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221a84b: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221a850: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221a855: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221a85a: movaps XMMWORD PTR [r14],xmm0
    0x221a85e: mov    rdi,r14
    0x221a861: call   1f87c60 <GameCore::Definition::TurnPhase::TurnPhase()@plt>
    0x221a866: mov    rax,QWORD PTR [rbx]
    0x221a869: xor    esi,esi
    0x221a86b: mov    rdi,rbx
    0x221a86e: call   QWORD PTR [rax+0xf8]
    0x221a874: mov    rdi,r14
    0x221a877: mov    esi,eax
    0x221a879: call   1f263b0 <GameCore::Definition::TurnPhase::SetDatabaseRowId(int)@plt>
    0x221a87e: mov    rax,QWORD PTR [rbx]
    0x221a881: mov    esi,0x1
    0x221a886: mov    rdi,rbx
    0x221a889: call   QWORD PTR [rax+0xe8]
    0x221a88f: mov    rdi,r14
    0x221a892: mov    rsi,rax
    0x221a895: call   1f4bbc0 <GameCore::Definition::TurnPhase::SetActiveSegmentType(char const*)@plt>
    0x221a89a: mov    rax,QWORD PTR [rbx]
    0x221a89d: mov    esi,0x2
    0x221a8a2: mov    rdi,rbx
    0x221a8a5: call   QWORD PTR [rax+0xd0]
    0x221a8ab: cmp    eax,0x5
    0x221a8ae: jne    221a8ca
    0x221a8b0: mov    QWORD PTR [rsp],0x0
    0x221a8b8: lea    r15,[rsp+0x8]
    0x221a8bd: mov    rsi,rsp
    0x221a8c0: mov    rdi,r15
    0x221a8c3: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x221a8c8: jmp    221a8ee
    0x221a8ca: mov    rax,QWORD PTR [rbx]
    0x221a8cd: mov    esi,0x2
    0x221a8d2: mov    rdi,rbx
    0x221a8d5: call   QWORD PTR [rax+0xf8]
    0x221a8db: mov    DWORD PTR [rsp],eax
    0x221a8de: lea    r15,[rsp+0x8]
    0x221a8e3: mov    rsi,rsp
    0x221a8e6: mov    rdi,r15
    0x221a8e9: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x221a8ee: mov    rdi,r14
    0x221a8f1: mov    rsi,r15
    0x221a8f4: call   1f84a40 <GameCore::Definition::TurnPhase::SetID(GameCore::Optional<int> const&)@plt>
    0x221a8f9: mov    rax,QWORD PTR [rbx]
    0x221a8fc: mov    esi,0x3
    0x221a901: mov    rdi,rbx
    0x221a904: call   QWORD PTR [rax+0xd0]
    0x221a90a: cmp    eax,0x5
    0x221a90d: jne    221a916
    0x221a90f: xor    esi,esi
    0x221a911: mov    rdi,r14
    0x221a914: jmp    221a92d
    0x221a916: mov    rax,QWORD PTR [rbx]
    0x221a919: mov    esi,0x3
    0x221a91e: mov    rdi,rbx
    0x221a921: call   QWORD PTR [rax+0xe8]
    0x221a927: mov    rdi,r14
    0x221a92a: mov    rsi,rax
    0x221a92d: call   1eee660 <GameCore::Definition::TurnPhase::SetInactiveSegmentType(char const*)@plt>
    0x221a932: mov    rax,QWORD PTR [rbx]
    0x221a935: mov    esi,0x4
    0x221a93a: mov    rdi,rbx
    0x221a93d: call   QWORD PTR [rax+0xf8]
    0x221a943: mov    rdi,r14
    0x221a946: mov    esi,eax
    0x221a948: call   1f55540 <GameCore::Definition::TurnPhase::SetPhaseOrder(int)@plt>
    0x221a94d: mov    rax,QWORD PTR [rbx]
    0x221a950: mov    esi,0x5
    0x221a955: mov    rdi,rbx
    0x221a958: call   QWORD PTR [rax+0xe8]
    0x221a95e: mov    rdi,r14
    0x221a961: mov    rsi,rax
    0x221a964: call   1f9a4d0 <GameCore::Definition::TurnPhase::SetTurnMode(char const*)@plt>
    0x221a969: mov    rax,QWORD PTR [rbx]
    0x221a96c: mov    esi,0x6
    0x221a971: mov    rdi,rbx
    0x221a974: call   QWORD PTR [rax+0xe8]
    0x221a97a: mov    rdi,r14
    0x221a97d: mov    rsi,rax
    0x221a980: call   1e8c910 <GameCore::Definition::TurnPhase::SetTurnPhaseType(char const*)@plt>
    0x221a985: mov    rax,r14
    0x221a988: add    rsp,0x10
    0x221a98c: pop    rbx
    0x221a98d: pop    r14
    0x221a98f: pop    r15
    0x221a991: ret
    0x221a992: mov    rbx,rax
    0x221a995: mov    rdi,r14
    0x221a998: call   1e79f60 <operator delete(void*)@plt>
    0x221a99d: mov    rdi,rbx
    0x221a9a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221a820";
}
// XP2 pending 0x221a9b0
const char * GameCore::Definition::TurnPhaseCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221a9b0: lea    rax,[rip+0xc27be2]        # 2e42599 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc979>
    0x221a9b7: ret
    */
    throw "TODO: reconstruct 0x221a9b0";
}
// XP2 pending 0x221a9c0
const char * GameCore::Definition::TurnPhaseCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221a9c0: lea    rax,[rip+0xc27bf2]        # 2e425b9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc999>
    0x221a9c7: ret
    */
    throw "TODO: reconstruct 0x221a9c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder
// XP2 pending 0x2323830
const char * GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323830: lea    rax,[rip+0xb33ca3]        # 2e574da <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x218ba>
    0x2323837: ret
    */
    throw "TODO: reconstruct 0x2323830";
}
// XP2 pending 0x2323840
void GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * inactiveSegment) {
    /* XP2 assembly
    0x2323840: jmp    1e75ca0 <GameCore::Definition::TurnPhase::SetInactiveSegment(GameCore::Definition::TurnSegment const*)@plt>
    */
    throw "TODO: reconstruct 0x2323840";
}
#endif // XP2 scaffold
