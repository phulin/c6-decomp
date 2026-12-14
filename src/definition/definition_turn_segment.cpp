
#if 0 // XP2 scaffold
// GameCore::Definition::TurnSegmentCollectionBuilder
// XP2 pending 0x221aad0
GameCore::Definition::TurnSegment * GameCore::Definition::TurnSegmentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x221aad0: push   r14
    0x221aad2: push   rbx
    0x221aad3: push   rax
    0x221aad4: mov    rbx,rdi
    0x221aad7: mov    edi,0x58
    0x221aadc: call   1e72570 <operator new(unsigned long)@plt>
    0x221aae1: mov    r14,rax
    0x221aae4: xorps  xmm0,xmm0
    0x221aae7: movaps XMMWORD PTR [r14+0x40],xmm0
    0x221aaec: movaps XMMWORD PTR [r14+0x30],xmm0
    0x221aaf1: movaps XMMWORD PTR [r14+0x20],xmm0
    0x221aaf6: movaps XMMWORD PTR [r14+0x10],xmm0
    0x221aafb: movaps XMMWORD PTR [r14],xmm0
    0x221aaff: mov    QWORD PTR [r14+0x50],0x0
    0x221ab07: mov    rdi,r14
    0x221ab0a: call   1e66540 <GameCore::Definition::TurnSegment::TurnSegment()@plt>
    0x221ab0f: mov    rax,QWORD PTR [rbx]
    0x221ab12: xor    esi,esi
    0x221ab14: mov    rdi,rbx
    0x221ab17: call   QWORD PTR [rax+0xf8]
    0x221ab1d: mov    rdi,r14
    0x221ab20: mov    esi,eax
    0x221ab22: call   1e945e0 <GameCore::Definition::TurnSegment::SetDatabaseRowId(int)@plt>
    0x221ab27: mov    rax,QWORD PTR [rbx]
    0x221ab2a: mov    esi,0x1
    0x221ab2f: mov    rdi,rbx
    0x221ab32: call   QWORD PTR [rax+0xf0]
    0x221ab38: movzx  esi,al
    0x221ab3b: mov    rdi,r14
    0x221ab3e: call   1ec86a0 <GameCore::Definition::TurnSegment::SetIsAllowStrategicCommands(bool)@plt>
    0x221ab43: mov    rax,QWORD PTR [rbx]
    0x221ab46: mov    esi,0x2
    0x221ab4b: mov    rdi,rbx
    0x221ab4e: call   QWORD PTR [rax+0xf0]
    0x221ab54: movzx  esi,al
    0x221ab57: mov    rdi,r14
    0x221ab5a: call   1e2d250 <GameCore::Definition::TurnSegment::SetIsAllowTacticalCommands(bool)@plt>
    0x221ab5f: mov    rax,QWORD PTR [rbx]
    0x221ab62: mov    esi,0x3
    0x221ab67: mov    rdi,rbx
    0x221ab6a: call   QWORD PTR [rax+0xf0]
    0x221ab70: movzx  esi,al
    0x221ab73: mov    rdi,r14
    0x221ab76: call   1e63300 <GameCore::Definition::TurnSegment::SetIsAllowTurnUnready(bool)@plt>
    0x221ab7b: mov    rax,QWORD PTR [rbx]
    0x221ab7e: mov    esi,0x4
    0x221ab83: mov    rdi,rbx
    0x221ab86: call   QWORD PTR [rax+0xd0]
    0x221ab8c: cmp    eax,0x5
    0x221ab8f: jne    221ab98
    0x221ab91: xor    esi,esi
    0x221ab93: mov    rdi,r14
    0x221ab96: jmp    221abaf
    0x221ab98: mov    rax,QWORD PTR [rbx]
    0x221ab9b: mov    esi,0x4
    0x221aba0: mov    rdi,rbx
    0x221aba3: call   QWORD PTR [rax+0xe8]
    0x221aba9: mov    rdi,r14
    0x221abac: mov    rsi,rax
    0x221abaf: call   1f759d0 <GameCore::Definition::TurnSegment::SetName(char const*)@plt>
    0x221abb4: mov    rax,QWORD PTR [rbx]
    0x221abb7: mov    esi,0x5
    0x221abbc: mov    rdi,rbx
    0x221abbf: call   QWORD PTR [rax+0xd0]
    0x221abc5: cmp    eax,0x5
    0x221abc8: jne    221abd1
    0x221abca: xor    esi,esi
    0x221abcc: mov    rdi,r14
    0x221abcf: jmp    221abe8
    0x221abd1: mov    rax,QWORD PTR [rbx]
    0x221abd4: mov    esi,0x5
    0x221abd9: mov    rdi,rbx
    0x221abdc: call   QWORD PTR [rax+0xe8]
    0x221abe2: mov    rdi,r14
    0x221abe5: mov    rsi,rax
    0x221abe8: call   1f75670 <GameCore::Definition::TurnSegment::SetSound(char const*)@plt>
    0x221abed: mov    rax,QWORD PTR [rbx]
    0x221abf0: mov    esi,0x6
    0x221abf5: mov    rdi,rbx
    0x221abf8: call   QWORD PTR [rax+0xf8]
    0x221abfe: mov    rdi,r14
    0x221ac01: mov    esi,eax
    0x221ac03: call   1e30bd0 <GameCore::Definition::TurnSegment::SetTimeLimit_Base(int)@plt>
    0x221ac08: mov    rax,QWORD PTR [rbx]
    0x221ac0b: mov    esi,0x7
    0x221ac10: mov    rdi,rbx
    0x221ac13: call   QWORD PTR [rax+0xf8]
    0x221ac19: mov    rdi,r14
    0x221ac1c: mov    esi,eax
    0x221ac1e: call   1f4c590 <GameCore::Definition::TurnSegment::SetTimeLimit_PerCity(int)@plt>
    0x221ac23: mov    rax,QWORD PTR [rbx]
    0x221ac26: mov    esi,0x8
    0x221ac2b: mov    rdi,rbx
    0x221ac2e: call   QWORD PTR [rax+0xf8]
    0x221ac34: mov    rdi,r14
    0x221ac37: mov    esi,eax
    0x221ac39: call   1e57640 <GameCore::Definition::TurnSegment::SetTimeLimit_PerUnit(int)@plt>
    0x221ac3e: mov    rax,QWORD PTR [rbx]
    0x221ac41: mov    esi,0x9
    0x221ac46: mov    rdi,rbx
    0x221ac49: call   QWORD PTR [rax+0xe8]
    0x221ac4f: mov    rdi,r14
    0x221ac52: mov    rsi,rax
    0x221ac55: call   1f4f7e0 <GameCore::Definition::TurnSegment::SetTurnSegmentType(char const*)@plt>
    0x221ac5a: mov    rax,r14
    0x221ac5d: add    rsp,0x8
    0x221ac61: pop    rbx
    0x221ac62: pop    r14
    0x221ac64: ret
    0x221ac65: mov    rbx,rax
    0x221ac68: mov    rdi,r14
    0x221ac6b: call   1e79f60 <operator delete(void*)@plt>
    0x221ac70: mov    rdi,rbx
    0x221ac73: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x221aad0";
}
// XP2 pending 0x221ac80
const char * GameCore::Definition::TurnSegmentCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x221ac80: lea    rax,[rip+0xc279af]        # 2e42636 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xca16>
    0x221ac87: ret
    */
    throw "TODO: reconstruct 0x221ac80";
}
// XP2 pending 0x221ac90
const char * GameCore::Definition::TurnSegmentCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x221ac90: lea    rax,[rip+0xc279c1]        # 2e42658 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xca38>
    0x221ac97: ret
    */
    throw "TODO: reconstruct 0x221ac90";
}
#endif // XP2 scaffold
