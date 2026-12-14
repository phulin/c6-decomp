
#if 0 // XP2 scaffold
// GameCore::Definition::Resource_Distribution
// XP2 pending 0x226c8e0
GameCore::Definition::Resource_Distribution::Resource_Distribution() {
    /* XP2 assembly
    0x226c8e0: push   rbx
    0x226c8e1: mov    rbx,rdi
    0x226c8e4: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c8e9: mov    rax,QWORD PTR [rip+0x18b1118]        # 3b1da08 <vtable for GameCore::Definition::Resource_Distribution+0xf6820>
    0x226c8f0: add    rax,0x10
    0x226c8f4: mov    QWORD PTR [rbx],rax
    0x226c8f7: pop    rbx
    0x226c8f8: ret
    */
    throw "TODO: reconstruct 0x226c8e0";
}
// XP2 pending 0x227fe20
GameCore::Definition::Resource_Distribution::~Resource_Distribution() {
    /* XP2 assembly
    0x227fe20: push   rbx
    0x227fe21: mov    rbx,rdi
    0x227fe24: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227fe29: mov    rdi,rbx
    0x227fe2c: pop    rbx
    0x227fe2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227fe20";
}
// XP2 pending 0x226c900
void GameCore::Definition::Resource_Distribution::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226c900: mov    DWORD PTR [rdi+0x10],esi
    0x226c903: ret
    */
    throw "TODO: reconstruct 0x226c900";
}
// XP2 pending 0x22fe4f0
void GameCore::Definition::Resource_Distribution::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22fe4f0: mov    DWORD PTR [rdi+0x14],esi
    0x22fe4f3: ret
    */
    throw "TODO: reconstruct 0x22fe4f0";
}
// XP2 pending 0x226c910
void GameCore::Definition::Resource_Distribution::SetAverage(int32 average) {
    /* XP2 assembly
    0x226c910: mov    DWORD PTR [rdi+0x18],esi
    0x226c913: ret
    */
    throw "TODO: reconstruct 0x226c910";
}
// XP2 pending 0x226c920
void GameCore::Definition::Resource_Distribution::SetContinents(int32 continents) {
    /* XP2 assembly
    0x226c920: mov    DWORD PTR [rdi+0x1c],esi
    0x226c923: ret
    */
    throw "TODO: reconstruct 0x226c920";
}
// XP2 pending 0x226c930
void GameCore::Definition::Resource_Distribution::SetPercentAdjusted(int32 percentAdjusted) {
    /* XP2 assembly
    0x226c930: mov    DWORD PTR [rdi+0x20],esi
    0x226c933: ret
    */
    throw "TODO: reconstruct 0x226c930";
}
// XP2 pending 0x226c940
void GameCore::Definition::Resource_Distribution::SetPlentiful(int32 plentiful) {
    /* XP2 assembly
    0x226c940: mov    DWORD PTR [rdi+0x24],esi
    0x226c943: ret
    */
    throw "TODO: reconstruct 0x226c940";
}
// XP2 pending 0x226c950
void GameCore::Definition::Resource_Distribution::SetScarce(int32 scarce) {
    /* XP2 assembly
    0x226c950: mov    DWORD PTR [rdi+0x28],esi
    0x226c953: ret
    */
    throw "TODO: reconstruct 0x226c950";
}
// XP2 pending 0x231de90
void GameCore::Definition::Resource_Distribution::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231de90: ret
    */
    throw "TODO: reconstruct 0x231de90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_DistributionCollectionBuilder
// XP2 pending 0x2215cb0
GameCore::Definition::Resource_Distribution * GameCore::Definition::Resource_DistributionCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x2215cb0: push   r14
    0x2215cb2: push   rbx
    0x2215cb3: push   rax
    0x2215cb4: mov    rbx,rdi
    0x2215cb7: mov    edi,0x30
    0x2215cbc: call   1e72570 <operator new(unsigned long)@plt>
    0x2215cc1: mov    r14,rax
    0x2215cc4: xorps  xmm0,xmm0
    0x2215cc7: movaps XMMWORD PTR [r14+0x20],xmm0
    0x2215ccc: movaps XMMWORD PTR [r14+0x10],xmm0
    0x2215cd1: movaps XMMWORD PTR [r14],xmm0
    0x2215cd5: mov    rdi,r14
    0x2215cd8: call   1ed7be0 <GameCore::Definition::Resource_Distribution::Resource_Distribution()@plt>
    0x2215cdd: mov    rax,QWORD PTR [rbx]
    0x2215ce0: xor    esi,esi
    0x2215ce2: mov    rdi,rbx
    0x2215ce5: call   QWORD PTR [rax+0xf8]
    0x2215ceb: mov    rdi,r14
    0x2215cee: mov    esi,eax
    0x2215cf0: call   1ea3c50 <GameCore::Definition::Resource_Distribution::SetDatabaseRowId(int)@plt>
    0x2215cf5: mov    rax,QWORD PTR [rbx]
    0x2215cf8: mov    esi,0x1
    0x2215cfd: mov    rdi,rbx
    0x2215d00: call   QWORD PTR [rax+0xf8]
    0x2215d06: mov    rdi,r14
    0x2215d09: mov    esi,eax
    0x2215d0b: call   1f72f20 <GameCore::Definition::Resource_Distribution::SetAverage(int)@plt>
    0x2215d10: mov    rax,QWORD PTR [rbx]
    0x2215d13: mov    esi,0x2
    0x2215d18: mov    rdi,rbx
    0x2215d1b: call   QWORD PTR [rax+0xf8]
    0x2215d21: mov    rdi,r14
    0x2215d24: mov    esi,eax
    0x2215d26: call   1f11b70 <GameCore::Definition::Resource_Distribution::SetContinents(int)@plt>
    0x2215d2b: mov    rax,QWORD PTR [rbx]
    0x2215d2e: mov    esi,0x3
    0x2215d33: mov    rdi,rbx
    0x2215d36: call   QWORD PTR [rax+0xf8]
    0x2215d3c: mov    rdi,r14
    0x2215d3f: mov    esi,eax
    0x2215d41: call   1f7ad70 <GameCore::Definition::Resource_Distribution::SetPercentAdjusted(int)@plt>
    0x2215d46: mov    rax,QWORD PTR [rbx]
    0x2215d49: mov    esi,0x4
    0x2215d4e: mov    rdi,rbx
    0x2215d51: call   QWORD PTR [rax+0xf8]
    0x2215d57: mov    rdi,r14
    0x2215d5a: mov    esi,eax
    0x2215d5c: call   1ef2570 <GameCore::Definition::Resource_Distribution::SetPlentiful(int)@plt>
    0x2215d61: mov    rax,QWORD PTR [rbx]
    0x2215d64: mov    esi,0x5
    0x2215d69: mov    rdi,rbx
    0x2215d6c: call   QWORD PTR [rax+0xf8]
    0x2215d72: mov    rdi,r14
    0x2215d75: mov    esi,eax
    0x2215d77: call   1ed9c70 <GameCore::Definition::Resource_Distribution::SetScarce(int)@plt>
    0x2215d7c: mov    rax,r14
    0x2215d7f: add    rsp,0x8
    0x2215d83: pop    rbx
    0x2215d84: pop    r14
    0x2215d86: ret
    0x2215d87: mov    rbx,rax
    0x2215d8a: mov    rdi,r14
    0x2215d8d: call   1e79f60 <operator delete(void*)@plt>
    0x2215d92: mov    rdi,rbx
    0x2215d95: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2215cb0";
}
// XP2 pending 0x2215da0
const char * GameCore::Definition::Resource_DistributionCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x2215da0: lea    rax,[rip+0xc2adc6]        # 2e40b6d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xaf4d>
    0x2215da7: ret
    */
    throw "TODO: reconstruct 0x2215da0";
}
// XP2 pending 0x2215db0
const char * GameCore::Definition::Resource_DistributionCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x2215db0: lea    rax,[rip+0xc2ade1]        # 2e40b98 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xaf78>
    0x2215db7: ret
    */
    throw "TODO: reconstruct 0x2215db0";
}
#endif // XP2 scaffold
