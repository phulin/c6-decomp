
#if 0 // XP2 scaffold
// GameCore::Definition::GovernorCannotAssignCollectionBuilder
// XP2 pending 0x21fb780
GameCore::Definition::GovernorCannotAssign * GameCore::Definition::GovernorCannotAssignCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21fb780: push   r14
    0x21fb782: push   rbx
    0x21fb783: push   rax
    0x21fb784: mov    r14,rdi
    0x21fb787: mov    edi,0x30
    0x21fb78c: call   1e72570 <operator new(unsigned long)@plt>
    0x21fb791: mov    rbx,rax
    0x21fb794: xorps  xmm0,xmm0
    0x21fb797: movaps XMMWORD PTR [rbx+0x20],xmm0
    0x21fb79b: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x21fb79f: movaps XMMWORD PTR [rbx],xmm0
    0x21fb7a2: mov    rdi,rbx
    0x21fb7a5: call   1f741b0 <GameCore::Definition::GovernorCannotAssign::GovernorCannotAssign()@plt>
    0x21fb7aa: mov    rax,QWORD PTR [r14]
    0x21fb7ad: xor    esi,esi
    0x21fb7af: mov    rdi,r14
    0x21fb7b2: call   QWORD PTR [rax+0xf8]
    0x21fb7b8: mov    rdi,rbx
    0x21fb7bb: mov    esi,eax
    0x21fb7bd: call   1e8e380 <GameCore::Definition::GovernorCannotAssign::SetDatabaseRowId(int)@plt>
    0x21fb7c2: mov    rax,QWORD PTR [r14]
    0x21fb7c5: mov    esi,0x1
    0x21fb7ca: mov    rdi,r14
    0x21fb7cd: call   QWORD PTR [rax+0xf0]
    0x21fb7d3: movzx  esi,al
    0x21fb7d6: mov    rdi,rbx
    0x21fb7d9: call   1ec6aa0 <GameCore::Definition::GovernorCannotAssign::SetIsCannotAssign(bool)@plt>
    0x21fb7de: mov    rax,QWORD PTR [r14]
    0x21fb7e1: mov    esi,0x2
    0x21fb7e6: mov    rdi,r14
    0x21fb7e9: call   QWORD PTR [rax+0xe8]
    0x21fb7ef: mov    rdi,rbx
    0x21fb7f2: mov    rsi,rax
    0x21fb7f5: call   1e1bc60 <GameCore::Definition::GovernorCannotAssign::SetGovernorType(char const*)@plt>
    0x21fb7fa: mov    rax,rbx
    0x21fb7fd: add    rsp,0x8
    0x21fb801: pop    rbx
    0x21fb802: pop    r14
    0x21fb804: ret
    0x21fb805: mov    r14,rax
    0x21fb808: mov    rdi,rbx
    0x21fb80b: call   1e79f60 <operator delete(void*)@plt>
    0x21fb810: mov    rdi,r14
    0x21fb813: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21fb780";
}
// XP2 pending 0x21fb820
const char * GameCore::Definition::GovernorCannotAssignCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21fb820: lea    rax,[rip+0xc402c7]        # 2e3baee <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5ece>
    0x21fb827: ret
    */
    throw "TODO: reconstruct 0x21fb820";
}
// XP2 pending 0x21fb830
const char * GameCore::Definition::GovernorCannotAssignCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21fb830: lea    rax,[rip+0xc402e2]        # 2e3bb19 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x5ef9>
    0x21fb837: ret
    */
    throw "TODO: reconstruct 0x21fb830";
}
#endif // XP2 scaffold
