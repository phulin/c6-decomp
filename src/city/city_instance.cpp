
#if 0 // XP2 scaffold
// GameCore::City::DynamicAdjacencyBonus
// XP2 pending 0x289c9e0
GameCore::City::DynamicAdjacencyBonus::DynamicAdjacencyBonus() {
    /* XP2 assembly
    0x289c9e0: add    rdi,0x28
    0x289c9e4: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    throw "TODO: reconstruct 0x289c9e0";
}
// XP2 pending 0x289ca20
GameCore::City::DynamicAdjacencyBonus::~DynamicAdjacencyBonus() {
    /* XP2 assembly
    0x289ca20: add    rdi,0x28
    0x289ca24: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x289ca20";
}
// XP2 pending 0x28a9560
GameCore::City::DynamicAdjacencyBonus::DynamicAdjacencyBonus(GameCore::City::DynamicAdjacencyBonus &&) {
    /* XP2 assembly
    0x28a9560: mov    eax,DWORD PTR [rsi+0x20]
    0x28a9563: mov    DWORD PTR [rdi+0x20],eax
    0x28a9566: movups xmm0,XMMWORD PTR [rsi]
    0x28a9569: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x28a956d: movups XMMWORD PTR [rdi+0x10],xmm1
    0x28a9571: movups XMMWORD PTR [rdi],xmm0
    0x28a9574: add    rdi,0x28
    0x28a9578: add    rsi,0x28
    0x28a957c: jmp    1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    */
    throw "TODO: reconstruct 0x28a9560";
}
// XP2 pending 0x28a96d0
GameCore::City::DynamicAdjacencyBonus & GameCore::City::DynamicAdjacencyBonus::operator=(GameCore::City::DynamicAdjacencyBonus &&) {
    /* XP2 assembly
    0x28a96d0: push   rbx
    0x28a96d1: mov    rbx,rdi
    0x28a96d4: mov    eax,DWORD PTR [rsi+0x20]
    0x28a96d7: mov    DWORD PTR [rbx+0x20],eax
    0x28a96da: movups xmm0,XMMWORD PTR [rsi]
    0x28a96dd: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x28a96e1: movups XMMWORD PTR [rbx+0x10],xmm1
    0x28a96e5: movups XMMWORD PTR [rbx],xmm0
    0x28a96e8: lea    rdi,[rbx+0x28]
    0x28a96ec: add    rsi,0x28
    0x28a96f0: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x28a96f5: mov    rax,rbx
    0x28a96f8: pop    rbx
    0x28a96f9: ret
    */
    throw "TODO: reconstruct 0x28a96d0";
}
// XP2 pending 0x28b8f90
GameCore::City::DynamicAdjacencyBonus::DynamicAdjacencyBonus(const GameCore::City::DynamicAdjacencyBonus &) {
    /* XP2 assembly
    0x28b8f90: mov    eax,DWORD PTR [rsi+0x20]
    0x28b8f93: mov    DWORD PTR [rdi+0x20],eax
    0x28b8f96: movups xmm0,XMMWORD PTR [rsi]
    0x28b8f99: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x28b8f9d: movups XMMWORD PTR [rdi+0x10],xmm1
    0x28b8fa1: movups XMMWORD PTR [rdi],xmm0
    0x28b8fa4: add    rdi,0x28
    0x28b8fa8: add    rsi,0x28
    0x28b8fac: jmp    1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    */
    throw "TODO: reconstruct 0x28b8f90";
}
// XP2 pending 0x28b90e0
GameCore::City::DynamicAdjacencyBonus & GameCore::City::DynamicAdjacencyBonus::operator=(const GameCore::City::DynamicAdjacencyBonus &) {
    /* XP2 assembly
    0x28b90e0: push   rbx
    0x28b90e1: mov    rbx,rdi
    0x28b90e4: mov    eax,DWORD PTR [rsi+0x20]
    0x28b90e7: mov    DWORD PTR [rbx+0x20],eax
    0x28b90ea: movups xmm0,XMMWORD PTR [rsi]
    0x28b90ed: movups xmm1,XMMWORD PTR [rsi+0x10]
    0x28b90f1: movups XMMWORD PTR [rbx+0x10],xmm1
    0x28b90f5: movups XMMWORD PTR [rbx],xmm0
    0x28b90f8: lea    rdi,[rbx+0x28]
    0x28b90fc: add    rsi,0x28
    0x28b9100: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x28b9105: mov    rax,rbx
    0x28b9108: pop    rbx
    0x28b9109: ret
    */
    throw "TODO: reconstruct 0x28b90e0";
}
// XP2 pending 0x289ccd0
AutoVariableString GameCore::City::DynamicAdjacencyBonus::toString() const {
    /* XP2 assembly
    0x289ccd0: push   r14
    0x289ccd2: push   rbx
    0x289ccd3: push   rax
    0x289ccd4: mov    rbx,rsi
    0x289ccd7: mov    r14,rdi
    0x289ccda: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289ccdf: mov    esi,0x100
    0x289cce4: mov    rdi,r14
    0x289cce7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289ccec: mov    edx,DWORD PTR [rbx]
    0x289ccee: mov    ecx,DWORD PTR [rbx+0x4]
    0x289ccf1: mov    r8d,DWORD PTR [rbx+0x8]
    0x289ccf5: movzx  r9d,BYTE PTR [rbx+0x11]
    0x289ccfa: mov    r10d,DWORD PTR [rbx+0x18]
    0x289ccfe: mov    r11d,DWORD PTR [rbx+0x1c]
    0x289cd02: mov    ebx,DWORD PTR [rbx+0x20]
    0x289cd05: sub    rsp,0x8
    0x289cd09: lea    rsi,[rip+0x686bca]        # 2f238da <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xaca>
    0x289cd10: mov    eax,0x0
    0x289cd15: mov    rdi,r14
    0x289cd18: push   rbx
    0x289cd19: push   r11
    0x289cd1b: push   r10
    0x289cd1d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289cd22: add    rsp,0x20
    0x289cd26: mov    rax,r14
    0x289cd29: add    rsp,0x8
    0x289cd2d: pop    rbx
    0x289cd2e: pop    r14
    0x289cd30: ret
    0x289cd31: mov    rbx,rax
    0x289cd34: mov    rdi,r14
    0x289cd37: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289cd3c: mov    rdi,rbx
    0x289cd3f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x289ccd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::HappinessModifiers
// XP2 pending 0x289cdc0
AutoVariableString GameCore::City::HappinessModifiers::toString() const {
    /* XP2 assembly
    0x289cdc0: push   r14
    0x289cdc2: push   rbx
    0x289cdc3: push   rax
    0x289cdc4: mov    rbx,rsi
    0x289cdc7: mov    r14,rdi
    0x289cdca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289cdcf: mov    esi,0x100
    0x289cdd4: mov    rdi,r14
    0x289cdd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289cddc: mov    edx,DWORD PTR [rbx]
    0x289cdde: mov    ecx,DWORD PTR [rbx+0x4]
    0x289cde1: mov    r8d,DWORD PTR [rbx+0x8]
    0x289cde5: mov    r9d,DWORD PTR [rbx+0xc]
    0x289cde9: mov    eax,DWORD PTR [rbx+0x10]
    0x289cdec: mov    DWORD PTR [rsp],eax
    0x289cdef: lea    rsi,[rip+0x686b96]        # 2f2398c <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xb7c>
    0x289cdf6: xor    eax,eax
    0x289cdf8: mov    rdi,r14
    0x289cdfb: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289ce00: mov    rax,r14
    0x289ce03: add    rsp,0x8
    0x289ce07: pop    rbx
    0x289ce08: pop    r14
    0x289ce0a: ret
    0x289ce0b: mov    rbx,rax
    0x289ce0e: mov    rdi,r14
    0x289ce11: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289ce16: mov    rdi,rbx
    0x289ce19: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x289cdc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::ImprovementValidTerrain
// XP2 pending 0x289ce80
AutoVariableString GameCore::City::ImprovementValidTerrain::toString() const {
    /* XP2 assembly
    0x289ce80: push   r14
    0x289ce82: push   rbx
    0x289ce83: push   rax
    0x289ce84: mov    r14,rsi
    0x289ce87: mov    rbx,rdi
    0x289ce8a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289ce8f: mov    esi,0x100
    0x289ce94: mov    rdi,rbx
    0x289ce97: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289ce9c: mov    edx,DWORD PTR [r14]
    0x289ce9f: mov    ecx,DWORD PTR [r14+0x4]
    0x289cea3: lea    rsi,[rip+0x686bb0]        # 2f23a5a <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xc4a>
    0x289ceaa: xor    eax,eax
    0x289ceac: mov    rdi,rbx
    0x289ceaf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289ceb4: mov    rax,rbx
    0x289ceb7: add    rsp,0x8
    0x289cebb: pop    rbx
    0x289cebc: pop    r14
    0x289cebe: ret
    0x289cebf: mov    r14,rax
    0x289cec2: mov    rdi,rbx
    0x289cec5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289ceca: mov    rdi,r14
    0x289cecd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x289ce80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TerrainClassYieldImprovementModifiers
// XP2 pending 0x289cee0
AutoVariableString GameCore::City::TerrainClassYieldImprovementModifiers::toString() const {
    /* XP2 assembly
    0x289cee0: push   r14
    0x289cee2: push   rbx
    0x289cee3: push   rax
    0x289cee4: mov    rbx,rsi
    0x289cee7: mov    r14,rdi
    0x289ceea: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289ceef: mov    esi,0x100
    0x289cef4: mov    rdi,r14
    0x289cef7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289cefc: mov    edx,DWORD PTR [rbx]
    0x289cefe: mov    ecx,DWORD PTR [rbx+0x4]
    0x289cf01: mov    r8d,DWORD PTR [rbx+0x8]
    0x289cf05: lea    rsi,[rip+0x686b77]        # 2f23a83 <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xc73>
    0x289cf0c: xor    eax,eax
    0x289cf0e: mov    rdi,r14
    0x289cf11: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289cf16: mov    rax,r14
    0x289cf19: add    rsp,0x8
    0x289cf1d: pop    rbx
    0x289cf1e: pop    r14
    0x289cf20: ret
    0x289cf21: mov    rbx,rax
    0x289cf24: mov    rdi,r14
    0x289cf27: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289cf2c: mov    rdi,rbx
    0x289cf2f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x289cee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TerrainModifiers
// XP2 pending 0x289ce20
AutoVariableString GameCore::City::TerrainModifiers::toString() const {
    /* XP2 assembly
    0x289ce20: push   r14
    0x289ce22: push   rbx
    0x289ce23: push   rax
    0x289ce24: mov    rbx,rsi
    0x289ce27: mov    r14,rdi
    0x289ce2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289ce2f: mov    esi,0x100
    0x289ce34: mov    rdi,r14
    0x289ce37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289ce3c: mov    edx,DWORD PTR [rbx]
    0x289ce3e: mov    ecx,DWORD PTR [rbx+0x4]
    0x289ce41: mov    r8d,DWORD PTR [rbx+0x8]
    0x289ce45: mov    r9d,DWORD PTR [rbx+0xc]
    0x289ce49: lea    rsi,[rip+0x686ba6]        # 2f239f6 <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xbe6>
    0x289ce50: xor    eax,eax
    0x289ce52: mov    rdi,r14
    0x289ce55: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289ce5a: mov    rax,r14
    0x289ce5d: add    rsp,0x8
    0x289ce61: pop    rbx
    0x289ce62: pop    r14
    0x289ce64: ret
    0x289ce65: mov    rbx,rax
    0x289ce68: mov    rdi,r14
    0x289ce6b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289ce70: mov    rdi,rbx
    0x289ce73: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x289ce20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::YieldPerTerrainType
// XP2 pending 0x289cb10
GameCore::City::YieldPerTerrainType::YieldPerTerrainType() {
    /* XP2 assembly
    0x289cb10: add    rdi,0x8
    0x289cb14: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x289cb10";
}
// XP2 pending 0x289e660
GameCore::City::YieldPerTerrainType & GameCore::City::YieldPerTerrainType::operator=(const GameCore::City::YieldPerTerrainType &) {
    /* XP2 assembly
    0x289e660: push   rbx
    0x289e661: mov    rbx,rdi
    0x289e664: mov    rax,QWORD PTR [rsi]
    0x289e667: mov    QWORD PTR [rbx],rax
    0x289e66a: lea    rdi,[rbx+0x8]
    0x289e66e: add    rsi,0x8
    0x289e672: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x289e677: mov    rax,rbx
    0x289e67a: pop    rbx
    0x289e67b: ret
    */
    throw "TODO: reconstruct 0x289e660";
}
// XP2 pending 0x289e770
GameCore::City::YieldPerTerrainType::YieldPerTerrainType(const GameCore::City::YieldPerTerrainType &) {
    /* XP2 assembly
    0x289e770: mov    rax,QWORD PTR [rsi]
    0x289e773: mov    QWORD PTR [rdi],rax
    0x289e776: add    rdi,0x8
    0x289e77a: add    rsi,0x8
    0x289e77e: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x289e770";
}
// XP2 pending 0x28aa970
GameCore::City::YieldPerTerrainType::YieldPerTerrainType(GameCore::City::YieldPerTerrainType &&) {
    /* XP2 assembly
    0x28aa970: mov    rax,QWORD PTR [rsi]
    0x28aa973: mov    QWORD PTR [rdi],rax
    0x28aa976: add    rdi,0x8
    0x28aa97a: add    rsi,0x8
    0x28aa97e: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x28aa970";
}
// XP2 pending 0x28aaac0
GameCore::City::YieldPerTerrainType & GameCore::City::YieldPerTerrainType::operator=(GameCore::City::YieldPerTerrainType &&) {
    /* XP2 assembly
    0x28aaac0: push   rbx
    0x28aaac1: mov    rbx,rdi
    0x28aaac4: mov    rax,QWORD PTR [rsi]
    0x28aaac7: mov    QWORD PTR [rbx],rax
    0x28aaaca: lea    rdi,[rbx+0x8]
    0x28aaace: add    rsi,0x8
    0x28aaad2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28aaad7: mov    rax,rbx
    0x28aaada: pop    rbx
    0x28aaadb: ret
    */
    throw "TODO: reconstruct 0x28aaac0";
}
// XP2 pending 0x289cd50
AutoVariableString GameCore::City::YieldPerTerrainType::toString() const {
    /* XP2 assembly
    0x289cd50: push   rbp
    0x289cd51: push   r15
    0x289cd53: push   r14
    0x289cd55: push   rbx
    0x289cd56: push   rax
    0x289cd57: mov    rbx,rsi
    0x289cd5a: mov    r14,rdi
    0x289cd5d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289cd62: mov    esi,0x100
    0x289cd67: mov    rdi,r14
    0x289cd6a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289cd6f: mov    r15d,DWORD PTR [rbx]
    0x289cd72: mov    ebp,DWORD PTR [rbx+0x4]
    0x289cd75: add    rbx,0x8
    0x289cd79: mov    rdi,rbx
    0x289cd7c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x289cd81: mov    ebx,eax
    0x289cd83: lea    rsi,[rip+0x686bd0]        # 2f2395a <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xb4a>
    0x289cd8a: xor    eax,eax
    0x289cd8c: mov    rdi,r14
    0x289cd8f: mov    edx,r15d
    0x289cd92: mov    ecx,ebp
    0x289cd94: mov    r8d,ebx
    0x289cd97: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289cd9c: mov    rax,r14
    0x289cd9f: add    rsp,0x8
    0x289cda3: pop    rbx
    0x289cda4: pop    r14
    0x289cda6: pop    r15
    0x289cda8: pop    rbp
    0x289cda9: ret
    0x289cdaa: mov    rbx,rax
    0x289cdad: mov    rdi,r14
    0x289cdb0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289cdb5: mov    rdi,rbx
    0x289cdb8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x289cd50";
}
#endif // XP2 scaffold
