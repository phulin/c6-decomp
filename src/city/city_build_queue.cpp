
#if 0 // XP2 scaffold
// GameCore::City::BuildQueueType
// XP2 pending 0x270bae0
GameCore::City::BuildQueueType & GameCore::City::BuildQueueType::operator=(const GameCore::City::BuildQueueType &) {
    /* XP2 assembly
    0x270bae0: push   rbx
    0x270bae1: mov    rbx,rdi
    0x270bae4: call   1e54c60 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::operator=(GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8> const&)@plt>
    0x270bae9: mov    rax,rbx
    0x270baec: pop    rbx
    0x270baed: ret
    */
    throw "TODO: reconstruct 0x270bae0";
}
// XP2 pending 0x270bbc0
GameCore::City::BuildQueueType::BuildQueueType() {
    /* XP2 assembly
    0x270bbc0: jmp    1f3b0c0 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::Queue()@plt>
    */
    throw "TODO: reconstruct 0x270bbc0";
}
// XP2 pending 0x285f3c0
GameCore::City::BuildQueueType & GameCore::City::BuildQueueType::operator=(GameCore::City::BuildQueueType &&) {
    /* XP2 assembly
    0x285f3c0: push   rbx
    0x285f3c1: mov    rbx,rdi
    0x285f3c4: call   1ecf550 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::operator=(GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>&&)@plt>
    0x285f3c9: mov    rax,rbx
    0x285f3cc: pop    rbx
    0x285f3cd: ret
    */
    throw "TODO: reconstruct 0x285f3c0";
}
// XP2 pending 0x28607e0
AutoVariableString GameCore::City::BuildQueueType::toString() const {
    /* XP2 assembly
    0x28607e0: push   r14
    0x28607e2: push   rbx
    0x28607e3: push   rax
    0x28607e4: mov    r14,rsi
    0x28607e7: mov    rbx,rdi
    0x28607ea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28607ef: mov    esi,0x20
    0x28607f4: mov    rdi,rbx
    0x28607f7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28607fc: mov    rdi,r14
    0x28607ff: call   1e9c2c0 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::GetSize() const@plt>
    0x2860804: mov    ecx,eax
    0x2860806: lea    rsi,[rip+0x6c092c]        # 2f21139 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xbc9>
    0x286080d: xor    eax,eax
    0x286080f: mov    rdi,rbx
    0x2860812: mov    edx,ecx
    0x2860814: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2860819: mov    rax,rbx
    0x286081c: add    rsp,0x8
    0x2860820: pop    rbx
    0x2860821: pop    r14
    0x2860823: ret
    0x2860824: mov    r14,rax
    0x2860827: mov    rdi,rbx
    0x286082a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286082f: mov    rdi,r14
    0x2860832: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28607e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::FeatureOverride
// XP2 pending 0x2860840
AutoVariableString GameCore::City::FeatureOverride::toString() const {
    /* XP2 assembly
    0x2860840: push   r14
    0x2860842: push   rbx
    0x2860843: push   rax
    0x2860844: mov    r14,rsi
    0x2860847: mov    rbx,rdi
    0x286084a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x286084f: mov    esi,0x20
    0x2860854: mov    rdi,rbx
    0x2860857: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x286085c: mov    edx,DWORD PTR [r14]
    0x286085f: mov    ecx,DWORD PTR [r14+0x4]
    0x2860863: lea    rsi,[rip+0x6c08d7]        # 2f21141 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xbd1>
    0x286086a: xor    eax,eax
    0x286086c: mov    rdi,rbx
    0x286086f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2860874: mov    rax,rbx
    0x2860877: add    rsp,0x8
    0x286087b: pop    rbx
    0x286087c: pop    r14
    0x286087e: ret
    0x286087f: mov    r14,rax
    0x2860882: mov    rdi,rbx
    0x2860885: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x286088a: mov    rdi,r14
    0x286088d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2860840";
}
#endif // XP2 scaffold
