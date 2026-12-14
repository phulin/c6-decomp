
#if 0 // XP2 scaffold
// GameCore::Operations::CustomParameters
// XP2 pending 0x2a50150
AutoVariableString GameCore::Operations::CustomParameters::toString() const {
    /* XP2 assembly
    0x2a50150: push   r14
    0x2a50152: push   rbx
    0x2a50153: push   rax
    0x2a50154: mov    rbx,rsi
    0x2a50157: mov    r14,rdi
    0x2a5015a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a5015f: mov    esi,0x80
    0x2a50164: mov    rdi,r14
    0x2a50167: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a5016c: mov    edx,DWORD PTR [rbx]
    0x2a5016e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2a50171: mov    r8d,DWORD PTR [rbx+0x10]
    0x2a50175: lea    rsi,[rip+0x506453]        # 2f565cf <GameCore::Map::SparseComponentIDGrid_CurrentVersion+0x83>
    0x2a5017c: xor    eax,eax
    0x2a5017e: mov    rdi,r14
    0x2a50181: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a50186: mov    rax,r14
    0x2a50189: add    rsp,0x8
    0x2a5018d: pop    rbx
    0x2a5018e: pop    r14
    0x2a50190: ret
    0x2a50191: mov    rbx,rax
    0x2a50194: mov    rdi,r14
    0x2a50197: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a5019c: mov    rdi,rbx
    0x2a5019f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a50150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Operations::Node
// XP2 pending 0x2a50030
AutoVariableString GameCore::Operations::Node::toString() const {
    /* XP2 assembly
    0x2a50030: push   r14
    0x2a50032: push   rbx
    0x2a50033: sub    rsp,0x28
    0x2a50037: mov    r14,rsi
    0x2a5003a: mov    rbx,rdi
    0x2a5003d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a50042: mov    esi,0x40
    0x2a50047: mov    rdi,rbx
    0x2a5004a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a5004f: mov    edx,DWORD PTR [r14+0x28]
    0x2a50053: lea    rsi,[rip+0x506544]        # 2f5659e <GameCore::Map::SparseComponentIDGrid_CurrentVersion+0x52>
    0x2a5005a: xor    eax,eax
    0x2a5005c: mov    rdi,rbx
    0x2a5005f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a50064: lea    rdi,[rsp+0x8]
    0x2a50069: mov    rsi,r14
    0x2a5006c: call   1ecb120 <GameCore::Operations::Operation::toString() const@plt>
    0x2a50071: lea    rsi,[rsp+0x8]
    0x2a50076: mov    rdi,rbx
    0x2a50079: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x2a5007e: lea    rdi,[rsp+0x8]
    0x2a50083: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a50088: mov    rax,rbx
    0x2a5008b: add    rsp,0x28
    0x2a5008f: pop    rbx
    0x2a50090: pop    r14
    0x2a50092: ret
    0x2a50093: mov    r14,rax
    0x2a50096: lea    rdi,[rsp+0x8]
    0x2a5009b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a500a0: jmp    2a500a7
    0x2a500a2: jmp    2a500a4
    0x2a500a4: mov    r14,rax
    0x2a500a7: mov    rdi,rbx
    0x2a500aa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a500af: mov    rdi,r14
    0x2a500b2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a50030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Operations::Operation
// XP2 pending 0x2a500c0
AutoVariableString GameCore::Operations::Operation::toString() const {
    /* XP2 assembly
    0x2a500c0: push   r14
    0x2a500c2: push   rbx
    0x2a500c3: sub    rsp,0x28
    0x2a500c7: mov    rbx,rsi
    0x2a500ca: mov    r14,rdi
    0x2a500cd: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a500d2: mov    esi,0x80
    0x2a500d7: mov    rdi,r14
    0x2a500da: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a500df: mov    edx,DWORD PTR [rbx]
    0x2a500e1: mov    ecx,DWORD PTR [rbx+0x4]
    0x2a500e4: lea    rsi,[rip+0x5064c3]        # 2f565ae <GameCore::Map::SparseComponentIDGrid_CurrentVersion+0x62>
    0x2a500eb: xor    eax,eax
    0x2a500ed: mov    rdi,r14
    0x2a500f0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a500f5: add    rbx,0x8
    0x2a500f9: lea    rdi,[rsp+0x8]
    0x2a500fe: mov    rsi,rbx
    0x2a50101: call   1f02e00 <GameCore::Operations::CustomParameters::toString() const@plt>
    0x2a50106: lea    rsi,[rsp+0x8]
    0x2a5010b: mov    rdi,r14
    0x2a5010e: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x2a50113: lea    rdi,[rsp+0x8]
    0x2a50118: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a5011d: mov    rax,r14
    0x2a50120: add    rsp,0x28
    0x2a50124: pop    rbx
    0x2a50125: pop    r14
    0x2a50127: ret
    0x2a50128: mov    rbx,rax
    0x2a5012b: lea    rdi,[rsp+0x8]
    0x2a50130: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a50135: jmp    2a5013c
    0x2a50137: jmp    2a50139
    0x2a50139: mov    rbx,rax
    0x2a5013c: mov    rdi,r14
    0x2a5013f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a50144: mov    rdi,rbx
    0x2a50147: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a500c0";
}
#endif // XP2 scaffold
