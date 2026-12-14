
#if 0 // XP2 scaffold
// GameCore::Player::TreeManagement
// XP2 pending 0x2ba0aa0
GameCore::Player::TreeManagement::TreeManagement() {
    /* XP2 assembly
    0x2ba0aa0: push   rbx
    0x2ba0aa1: mov    rbx,rdi
    0x2ba0aa4: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2ba0aa9: mov    QWORD PTR [rbx+0x18],0x0
    0x2ba0ab1: pop    rbx
    0x2ba0ab2: ret
    */
    throw "TODO: reconstruct 0x2ba0aa0";
}
// XP2 pending 0x2ba0ac0
GameCore::Player::TreeManagement::~TreeManagement() {
    /* XP2 assembly
    0x2ba0ac0: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2ba0ac0";
}
// XP2 pending 0x2ba0ad0
void GameCore::Player::TreeManagement::CompleteItem(int item) {
    /* XP2 assembly
    0x2ba0ad0: push   rbx
    0x2ba0ad1: mov    rbx,rdi
    0x2ba0ad4: movsxd rsi,esi
    0x2ba0ad7: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2ba0adc: mov    eax,DWORD PTR [rax]
    0x2ba0ade: mov    ecx,DWORD PTR [rbx+0x1c]
    0x2ba0ae1: cmp    eax,ecx
    0x2ba0ae3: cmovl  eax,ecx
    0x2ba0ae6: mov    DWORD PTR [rbx+0x1c],eax
    0x2ba0ae9: pop    rbx
    0x2ba0aea: ret
    */
    throw "TODO: reconstruct 0x2ba0ad0";
}
// XP2 pending 0x2ba0af0
int GameCore::Player::TreeManagement::GetPercentThroughTree() const {
    /* XP2 assembly
    0x2ba0af0: mov    ecx,DWORD PTR [rdi+0x18]
    0x2ba0af3: test   ecx,ecx
    0x2ba0af5: je     2ba0aff
    0x2ba0af7: imul   eax,DWORD PTR [rdi+0x1c],0x64
    0x2ba0afb: cdq
    0x2ba0afc: idiv   ecx
    0x2ba0afe: ret
    0x2ba0aff: xor    eax,eax
    0x2ba0b01: ret
    */
    throw "TODO: reconstruct 0x2ba0af0";
}
// XP2 pending 0x2ba0a40
AutoVariableString GameCore::Player::TreeManagement::toString() const {
    /* XP2 assembly
    0x2ba0a40: push   r14
    0x2ba0a42: push   rbx
    0x2ba0a43: push   rax
    0x2ba0a44: mov    r14,rsi
    0x2ba0a47: mov    rbx,rdi
    0x2ba0a4a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ba0a4f: mov    esi,0x20
    0x2ba0a54: mov    rdi,rbx
    0x2ba0a57: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ba0a5c: mov    ecx,DWORD PTR [r14+0x18]
    0x2ba0a60: mov    edx,DWORD PTR [r14+0x1c]
    0x2ba0a64: lea    rsi,[rip+0x3c903d]        # 2f69aa8 <Serialization::CurrentVersion+0x4>
    0x2ba0a6b: xor    eax,eax
    0x2ba0a6d: mov    rdi,rbx
    0x2ba0a70: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2ba0a75: mov    rax,rbx
    0x2ba0a78: add    rsp,0x8
    0x2ba0a7c: pop    rbx
    0x2ba0a7d: pop    r14
    0x2ba0a7f: ret
    0x2ba0a80: mov    r14,rax
    0x2ba0a83: mov    rdi,rbx
    0x2ba0a86: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ba0a8b: mov    rdi,r14
    0x2ba0a8e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ba0a40";
}
#endif // XP2 scaffold
