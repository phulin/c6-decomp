
#if 0 // XP2 scaffold
// GameCore::Exports::UnitExperience
// XP2 pending 0x2c93f60
GameCore::Exports::UnitExperience::UnitExperience(GameCore::Unit::Experience * pkExperience) {
    /* XP2 assembly
    0x2c93f60: push   r14
    0x2c93f62: push   rbx
    0x2c93f63: push   rax
    0x2c93f64: mov    r14,rsi
    0x2c93f67: mov    rbx,rdi
    0x2c93f6a: call   1ed98b0 <GameCore::Interfaces::IUnitExperience1::IUnitExperience1()@plt>
    0x2c93f6f: mov    rax,QWORD PTR [rip+0xe7721a]        # 3b0b190 <vtable for GameCore::Exports::UnitExperience+0x1a690>
    0x2c93f76: add    rax,0x10
    0x2c93f7a: mov    QWORD PTR [rbx],rax
    0x2c93f7d: mov    QWORD PTR [rbx+0x8],r14
    0x2c93f81: mov    DWORD PTR [rbx+0x10],0x1
    0x2c93f88: add    rsp,0x8
    0x2c93f8c: pop    rbx
    0x2c93f8d: pop    r14
    0x2c93f8f: ret
    */
    throw "TODO: reconstruct 0x2c93f60";
}
// XP2 pending 0x2c93f90
GameCore::Exports::UnitExperience::~UnitExperience() {
    /* XP2 assembly
    0x2c93f90: ret
    */
    throw "TODO: reconstruct 0x2c93f90";
}
// XP2 pending 0x2c93fa0
void * GameCore::Exports::UnitExperience::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c93fa0: push   r15
    0x2c93fa2: push   r14
    0x2c93fa4: push   rbx
    0x2c93fa5: mov    r15,rdx
    0x2c93fa8: mov    rbx,rsi
    0x2c93fab: mov    r14,rdi
    0x2c93fae: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c93fb3: mov    rcx,rdx
    0x2c93fb6: mov    rdi,rbx
    0x2c93fb9: mov    rsi,r15
    0x2c93fbc: mov    rdx,rax
    0x2c93fbf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c93fc4: test   al,al
    0x2c93fc6: jne    2c93fe2
    0x2c93fc8: call   1e7c190 <GameCore::Interfaces::IUnitExperience1::GetInterfaceId()@plt>
    0x2c93fcd: mov    rcx,rdx
    0x2c93fd0: mov    rdi,rbx
    0x2c93fd3: mov    rsi,r15
    0x2c93fd6: mov    rdx,rax
    0x2c93fd9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c93fde: test   al,al
    0x2c93fe0: je     2c93fec
    0x2c93fe2: mov    rdi,r14
    0x2c93fe5: call   1e5c790 <GameCore::Exports::UnitExperience::IncrementReference()@plt>
    0x2c93fea: jmp    2c93fef
    0x2c93fec: xor    r14d,r14d
    0x2c93fef: mov    rax,r14
    0x2c93ff2: pop    rbx
    0x2c93ff3: pop    r14
    0x2c93ff5: pop    r15
    0x2c93ff7: ret
    */
    throw "TODO: reconstruct 0x2c93fa0";
}
// XP2 pending 0x2c94010
void GameCore::Exports::UnitExperience::FillCache(GameCore::UnitExperience::Reflection::Constants1 * pkBuffer) {
    /* XP2 assembly
    0x2c94010: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c94014: jmp    1e488b0 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::UnitExperience::Reflection::Constants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c94010";
}
// XP2 pending 0x2c94020
void GameCore::Exports::UnitExperience::FillCache(GameCore::UnitExperience::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2c94020: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c94024: jmp    1f377b0 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::UnitExperience::Reflection::Variants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c94020";
}
// XP2 pending 0x2c94030
uint GameCore::Exports::UnitExperience::GetPromotionListSize() {
    /* XP2 assembly
    0x2c94030: mov    rax,QWORD PTR [rdi+0x8]
    0x2c94034: mov    eax,DWORD PTR [rax+0x48]
    0x2c94037: ret
    */
    throw "TODO: reconstruct 0x2c94030";
}
// XP2 pending 0x2c94040
void GameCore::Exports::UnitExperience::GetPromotionList(bool * pkBuffer, uint uiBufferSize) {
    /* XP2 assembly
    0x2c94040: push   rbp
    0x2c94041: push   r15
    0x2c94043: push   r14
    0x2c94045: push   rbx
    0x2c94046: push   rax
    0x2c94047: mov    ebx,edx
    0x2c94049: mov    r14,rsi
    0x2c9404c: mov    r15,rdi
    0x2c9404f: call   1e082c0 <GameCore::Exports::UnitExperience::GetPromotionListSize()@plt>
    0x2c94054: mov    ebp,eax
    0x2c94056: cmp    ebp,ebx
    0x2c94058: cmova  ebp,ebx
    0x2c9405b: test   ebp,ebp
    0x2c9405d: je     2c94083
    0x2c9405f: mov    rdi,QWORD PTR [r15+0x8]
    0x2c94063: add    rdi,0x30
    0x2c94067: call   1ea6220 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front()@plt>
    0x2c9406c: mov    edx,ebp
    0x2c9406e: mov    rdi,r14
    0x2c94071: mov    rsi,rax
    0x2c94074: add    rsp,0x8
    0x2c94078: pop    rbx
    0x2c94079: pop    r14
    0x2c9407b: pop    r15
    0x2c9407d: pop    rbp
    0x2c9407e: jmp    1e25e30 <memcpy@plt>
    0x2c94083: add    rsp,0x8
    0x2c94087: pop    rbx
    0x2c94088: pop    r14
    0x2c9408a: pop    r15
    0x2c9408c: pop    rbp
    0x2c9408d: ret
    */
    throw "TODO: reconstruct 0x2c94040";
}
// XP2 pending 0x2c94000
void GameCore::Exports::UnitExperience::Destroy() {
    /* XP2 assembly
    0x2c94000: jmp    1f368a0 <GameCore::Exports::UnitExperience::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c94000";
}
// XP2 pending 0x2c940d0
unsigned int GameCore::Exports::UnitExperience::IncrementReference() {
    /* XP2 assembly
    0x2c940d0: mov    eax,DWORD PTR [rdi+0x10]
    0x2c940d3: add    eax,0x1
    0x2c940d6: mov    DWORD PTR [rdi+0x10],eax
    0x2c940d9: ret
    */
    throw "TODO: reconstruct 0x2c940d0";
}
// XP2 pending 0x2c940e0
unsigned int GameCore::Exports::UnitExperience::DecrementReference() {
    /* XP2 assembly
    0x2c940e0: mov    eax,DWORD PTR [rdi+0x10]
    0x2c940e3: cmp    eax,0x1
    0x2c940e6: jne    2c940f5
    0x2c940e8: push   rax
    0x2c940e9: call   1e671f0 <GameCore::Exports::UnitExperience::operator delete(void*)@plt>
    0x2c940ee: xor    eax,eax
    0x2c940f0: add    rsp,0x8
    0x2c940f4: ret
    0x2c940f5: add    eax,0xffffffff
    0x2c940f8: mov    DWORD PTR [rdi+0x10],eax
    0x2c940fb: ret
    */
    throw "TODO: reconstruct 0x2c940e0";
}
// XP2 pending 0x2c93f40
void GameCore::Exports::UnitExperience::operator delete(void * p) {
    /* XP2 assembly
    0x2c93f40: push   rax
    0x2c93f41: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c93f46: pop    rax
    0x2c93f47: ret
    0x2c93f48: mov    rdi,rax
    0x2c93f4b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c93f40";
}
// XP2 pending 0x2c93f50
void * GameCore::Exports::UnitExperience::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c93f50: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c93f50";
}
#endif // XP2 scaffold
