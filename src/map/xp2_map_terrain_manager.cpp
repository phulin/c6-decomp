
#if 0 // XP2 scaffold
// GameCore::Map::Terrain::CoastalLowland
// XP2 pending 0x2df30a0
AutoVariableString GameCore::Map::Terrain::CoastalLowland::toString() const {
    /* XP2 assembly
    0x2df30a0: push   r14
    0x2df30a2: push   rbx
    0x2df30a3: push   rax
    0x2df30a4: mov    rbx,rsi
    0x2df30a7: mov    r14,rdi
    0x2df30aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2df30af: mov    esi,0x100
    0x2df30b4: mov    rdi,r14
    0x2df30b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2df30bc: mov    edx,DWORD PTR [rbx]
    0x2df30be: mov    ecx,DWORD PTR [rbx+0x4]
    0x2df30c1: movzx  r8d,BYTE PTR [rbx+0x1a]
    0x2df30c6: movzx  r9d,BYTE PTR [rbx+0x1b]
    0x2df30cb: movzx  eax,BYTE PTR [rbx+0x1c]
    0x2df30cf: mov    DWORD PTR [rsp],eax
    0x2df30d2: lea    rsi,[rip+0x1aa427]        # 2f9d500 <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x2d0>
    0x2df30d9: xor    eax,eax
    0x2df30db: mov    rdi,r14
    0x2df30de: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2df30e3: mov    rax,r14
    0x2df30e6: add    rsp,0x8
    0x2df30ea: pop    rbx
    0x2df30eb: pop    r14
    0x2df30ed: ret
    0x2df30ee: mov    rbx,rax
    0x2df30f1: mov    rdi,r14
    0x2df30f4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2df30f9: mov    rdi,rbx
    0x2df30fc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2df30a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Desert
// XP2 pending 0x2df27f0
GameCore::Map::Terrain::Desert::Desert() {
    /* XP2 assembly
    0x2df27f0: add    rdi,0x10
    0x2df27f4: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2df27f0";
}
// XP2 pending 0x2df2830
GameCore::Map::Terrain::Desert::~Desert() {
    /* XP2 assembly
    0x2df2830: add    rdi,0x10
    0x2df2834: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2df2830";
}
// XP2 pending 0x2df4910
GameCore::Map::Terrain::Desert::Desert(GameCore::Map::Terrain::Desert &&) {
    /* XP2 assembly
    0x2df4910: mov    eax,DWORD PTR [rsi+0x8]
    0x2df4913: mov    DWORD PTR [rdi+0x8],eax
    0x2df4916: mov    rax,QWORD PTR [rsi]
    0x2df4919: mov    QWORD PTR [rdi],rax
    0x2df491c: add    rdi,0x10
    0x2df4920: add    rsi,0x10
    0x2df4924: jmp    1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    */
    throw "TODO: reconstruct 0x2df4910";
}
// XP2 pending 0x2df4a70
GameCore::Map::Terrain::Desert & GameCore::Map::Terrain::Desert::operator=(GameCore::Map::Terrain::Desert &&) {
    /* XP2 assembly
    0x2df4a70: push   rbx
    0x2df4a71: mov    rbx,rdi
    0x2df4a74: mov    eax,DWORD PTR [rsi+0x8]
    0x2df4a77: mov    DWORD PTR [rbx+0x8],eax
    0x2df4a7a: mov    rax,QWORD PTR [rsi]
    0x2df4a7d: mov    QWORD PTR [rbx],rax
    0x2df4a80: lea    rdi,[rbx+0x10]
    0x2df4a84: add    rsi,0x10
    0x2df4a88: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2df4a8d: mov    rax,rbx
    0x2df4a90: pop    rbx
    0x2df4a91: ret
    */
    throw "TODO: reconstruct 0x2df4a70";
}
// XP2 pending 0x2df7d00
GameCore::Map::Terrain::Desert & GameCore::Map::Terrain::Desert::operator=(const GameCore::Map::Terrain::Desert &) {
    /* XP2 assembly
    0x2df7d00: push   rbx
    0x2df7d01: mov    rbx,rdi
    0x2df7d04: mov    eax,DWORD PTR [rsi+0x8]
    0x2df7d07: mov    DWORD PTR [rbx+0x8],eax
    0x2df7d0a: mov    rax,QWORD PTR [rsi]
    0x2df7d0d: mov    QWORD PTR [rbx],rax
    0x2df7d10: lea    rdi,[rbx+0x10]
    0x2df7d14: add    rsi,0x10
    0x2df7d18: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2df7d1d: mov    rax,rbx
    0x2df7d20: pop    rbx
    0x2df7d21: ret
    */
    throw "TODO: reconstruct 0x2df7d00";
}
// XP2 pending 0x2df7dc0
GameCore::Map::Terrain::Desert::Desert(const GameCore::Map::Terrain::Desert &) {
    /* XP2 assembly
    0x2df7dc0: mov    eax,DWORD PTR [rsi+0x8]
    0x2df7dc3: mov    DWORD PTR [rdi+0x8],eax
    0x2df7dc6: mov    rax,QWORD PTR [rsi]
    0x2df7dc9: mov    QWORD PTR [rdi],rax
    0x2df7dcc: add    rdi,0x10
    0x2df7dd0: add    rsi,0x10
    0x2df7dd4: jmp    1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    */
    throw "TODO: reconstruct 0x2df7dc0";
}
// XP2 pending 0x2df3110
AutoVariableString GameCore::Map::Terrain::Desert::toString() const {
    /* XP2 assembly
    0x2df3110: push   rbp
    0x2df3111: push   r15
    0x2df3113: push   r14
    0x2df3115: push   r12
    0x2df3117: push   rbx
    0x2df3118: mov    rbp,rsi
    0x2df311b: mov    rbx,rdi
    0x2df311e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2df3123: mov    esi,0x100
    0x2df3128: mov    rdi,rbx
    0x2df312b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2df3130: mov    r14d,DWORD PTR [rbp+0x0]
    0x2df3134: mov    r15d,DWORD PTR [rbp+0x4]
    0x2df3138: mov    r12d,DWORD PTR [rbp+0x8]
    0x2df313c: add    rbp,0x10
    0x2df3140: mov    rdi,rbp
    0x2df3143: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2df3148: mov    rbp,rax
    0x2df314b: lea    rsi,[rip+0x1aa3fe]        # 2f9d550 <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x320>
    0x2df3152: xor    eax,eax
    0x2df3154: mov    rdi,rbx
    0x2df3157: mov    edx,r14d
    0x2df315a: mov    ecx,r15d
    0x2df315d: mov    r8d,r12d
    0x2df3160: mov    r9,rbp
    0x2df3163: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2df3168: mov    rax,rbx
    0x2df316b: pop    rbx
    0x2df316c: pop    r12
    0x2df316e: pop    r14
    0x2df3170: pop    r15
    0x2df3172: pop    rbp
    0x2df3173: ret
    0x2df3174: mov    rbp,rax
    0x2df3177: mov    rdi,rbx
    0x2df317a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2df317f: mov    rdi,rbp
    0x2df3182: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2df3110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::MountainRange
// XP2 pending 0x2df2790
GameCore::Map::Terrain::MountainRange::MountainRange() {
    /* XP2 assembly
    0x2df2790: add    rdi,0x10
    0x2df2794: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2df2790";
}
// XP2 pending 0x2df27d0
GameCore::Map::Terrain::MountainRange::~MountainRange() {
    /* XP2 assembly
    0x2df27d0: add    rdi,0x10
    0x2df27d4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2df27d0";
}
// XP2 pending 0x2df5e60
GameCore::Map::Terrain::MountainRange::MountainRange(GameCore::Map::Terrain::MountainRange &&) {
    /* XP2 assembly
    0x2df5e60: mov    eax,DWORD PTR [rsi+0x8]
    0x2df5e63: mov    DWORD PTR [rdi+0x8],eax
    0x2df5e66: mov    rax,QWORD PTR [rsi]
    0x2df5e69: mov    QWORD PTR [rdi],rax
    0x2df5e6c: add    rdi,0x10
    0x2df5e70: add    rsi,0x10
    0x2df5e74: jmp    1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    */
    throw "TODO: reconstruct 0x2df5e60";
}
// XP2 pending 0x2df5fc0
GameCore::Map::Terrain::MountainRange & GameCore::Map::Terrain::MountainRange::operator=(GameCore::Map::Terrain::MountainRange &&) {
    /* XP2 assembly
    0x2df5fc0: push   rbx
    0x2df5fc1: mov    rbx,rdi
    0x2df5fc4: mov    eax,DWORD PTR [rsi+0x8]
    0x2df5fc7: mov    DWORD PTR [rbx+0x8],eax
    0x2df5fca: mov    rax,QWORD PTR [rsi]
    0x2df5fcd: mov    QWORD PTR [rbx],rax
    0x2df5fd0: lea    rdi,[rbx+0x10]
    0x2df5fd4: add    rsi,0x10
    0x2df5fd8: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2df5fdd: mov    rax,rbx
    0x2df5fe0: pop    rbx
    0x2df5fe1: ret
    */
    throw "TODO: reconstruct 0x2df5fc0";
}
// XP2 pending 0x2df8090
GameCore::Map::Terrain::MountainRange & GameCore::Map::Terrain::MountainRange::operator=(const GameCore::Map::Terrain::MountainRange &) {
    /* XP2 assembly
    0x2df8090: push   rbx
    0x2df8091: mov    rbx,rdi
    0x2df8094: mov    eax,DWORD PTR [rsi+0x8]
    0x2df8097: mov    DWORD PTR [rbx+0x8],eax
    0x2df809a: mov    rax,QWORD PTR [rsi]
    0x2df809d: mov    QWORD PTR [rbx],rax
    0x2df80a0: lea    rdi,[rbx+0x10]
    0x2df80a4: add    rsi,0x10
    0x2df80a8: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2df80ad: mov    rax,rbx
    0x2df80b0: pop    rbx
    0x2df80b1: ret
    */
    throw "TODO: reconstruct 0x2df8090";
}
// XP2 pending 0x2df8150
GameCore::Map::Terrain::MountainRange::MountainRange(const GameCore::Map::Terrain::MountainRange &) {
    /* XP2 assembly
    0x2df8150: mov    eax,DWORD PTR [rsi+0x8]
    0x2df8153: mov    DWORD PTR [rdi+0x8],eax
    0x2df8156: mov    rax,QWORD PTR [rsi]
    0x2df8159: mov    QWORD PTR [rdi],rax
    0x2df815c: add    rdi,0x10
    0x2df8160: add    rsi,0x10
    0x2df8164: jmp    1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    */
    throw "TODO: reconstruct 0x2df8150";
}
// XP2 pending 0x2df3190
AutoVariableString GameCore::Map::Terrain::MountainRange::toString() const {
    /* XP2 assembly
    0x2df3190: push   rbp
    0x2df3191: push   r15
    0x2df3193: push   r14
    0x2df3195: push   r12
    0x2df3197: push   rbx
    0x2df3198: mov    rbp,rsi
    0x2df319b: mov    rbx,rdi
    0x2df319e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2df31a3: mov    esi,0x100
    0x2df31a8: mov    rdi,rbx
    0x2df31ab: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2df31b0: mov    r14d,DWORD PTR [rbp+0x0]
    0x2df31b4: mov    r15d,DWORD PTR [rbp+0x4]
    0x2df31b8: mov    r12d,DWORD PTR [rbp+0x8]
    0x2df31bc: add    rbp,0x10
    0x2df31c0: mov    rdi,rbp
    0x2df31c3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2df31c8: mov    rbp,rax
    0x2df31cb: lea    rsi,[rip+0x1aa3ca]        # 2f9d59c <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x36c>
    0x2df31d2: xor    eax,eax
    0x2df31d4: mov    rdi,rbx
    0x2df31d7: mov    edx,r14d
    0x2df31da: mov    ecx,r15d
    0x2df31dd: mov    r8d,r12d
    0x2df31e0: mov    r9,rbp
    0x2df31e3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2df31e8: mov    rax,rbx
    0x2df31eb: pop    rbx
    0x2df31ec: pop    r12
    0x2df31ee: pop    r14
    0x2df31f0: pop    r15
    0x2df31f2: pop    rbp
    0x2df31f3: ret
    0x2df31f4: mov    rbp,rax
    0x2df31f7: mov    rdi,rbx
    0x2df31fa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2df31ff: mov    rdi,rbp
    0x2df3202: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2df3190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::NamedTerritory
// XP2 pending 0x2df2850
GameCore::Map::Terrain::NamedTerritory::NamedTerritory() {
    /* XP2 assembly
    0x2df2850: add    rdi,0x10
    0x2df2854: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2df2850";
}
// XP2 pending 0x2df2910
GameCore::Map::Terrain::NamedTerritory::~NamedTerritory() {
    /* XP2 assembly
    0x2df2910: add    rdi,0x10
    0x2df2914: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2df2910";
}
// XP2 pending 0x2df73b0
GameCore::Map::Terrain::NamedTerritory::NamedTerritory(GameCore::Map::Terrain::NamedTerritory &&) {
    /* XP2 assembly
    0x2df73b0: mov    eax,DWORD PTR [rsi+0x8]
    0x2df73b3: mov    DWORD PTR [rdi+0x8],eax
    0x2df73b6: mov    rax,QWORD PTR [rsi]
    0x2df73b9: mov    QWORD PTR [rdi],rax
    0x2df73bc: add    rdi,0x10
    0x2df73c0: add    rsi,0x10
    0x2df73c4: jmp    1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    */
    throw "TODO: reconstruct 0x2df73b0";
}
// XP2 pending 0x2df7510
GameCore::Map::Terrain::NamedTerritory & GameCore::Map::Terrain::NamedTerritory::operator=(GameCore::Map::Terrain::NamedTerritory &&) {
    /* XP2 assembly
    0x2df7510: push   rbx
    0x2df7511: mov    rbx,rdi
    0x2df7514: mov    eax,DWORD PTR [rsi+0x8]
    0x2df7517: mov    DWORD PTR [rbx+0x8],eax
    0x2df751a: mov    rax,QWORD PTR [rsi]
    0x2df751d: mov    QWORD PTR [rbx],rax
    0x2df7520: lea    rdi,[rbx+0x10]
    0x2df7524: add    rsi,0x10
    0x2df7528: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2df752d: mov    rax,rbx
    0x2df7530: pop    rbx
    0x2df7531: ret
    */
    throw "TODO: reconstruct 0x2df7510";
}
// XP2 pending 0x2df8420
GameCore::Map::Terrain::NamedTerritory & GameCore::Map::Terrain::NamedTerritory::operator=(const GameCore::Map::Terrain::NamedTerritory &) {
    /* XP2 assembly
    0x2df8420: push   rbx
    0x2df8421: mov    rbx,rdi
    0x2df8424: mov    eax,DWORD PTR [rsi+0x8]
    0x2df8427: mov    DWORD PTR [rbx+0x8],eax
    0x2df842a: mov    rax,QWORD PTR [rsi]
    0x2df842d: mov    QWORD PTR [rbx],rax
    0x2df8430: lea    rdi,[rbx+0x10]
    0x2df8434: add    rsi,0x10
    0x2df8438: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2df843d: mov    rax,rbx
    0x2df8440: pop    rbx
    0x2df8441: ret
    */
    throw "TODO: reconstruct 0x2df8420";
}
// XP2 pending 0x2df84e0
GameCore::Map::Terrain::NamedTerritory::NamedTerritory(const GameCore::Map::Terrain::NamedTerritory &) {
    /* XP2 assembly
    0x2df84e0: mov    eax,DWORD PTR [rsi+0x8]
    0x2df84e3: mov    DWORD PTR [rdi+0x8],eax
    0x2df84e6: mov    rax,QWORD PTR [rsi]
    0x2df84e9: mov    QWORD PTR [rdi],rax
    0x2df84ec: add    rdi,0x10
    0x2df84f0: add    rsi,0x10
    0x2df84f4: jmp    1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    */
    throw "TODO: reconstruct 0x2df84e0";
}
// XP2 pending 0x2df3210
AutoVariableString GameCore::Map::Terrain::NamedTerritory::toString() const {
    /* XP2 assembly
    0x2df3210: push   rbp
    0x2df3211: push   r15
    0x2df3213: push   r14
    0x2df3215: push   r12
    0x2df3217: push   rbx
    0x2df3218: mov    rbp,rsi
    0x2df321b: mov    rbx,rdi
    0x2df321e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2df3223: mov    esi,0x100
    0x2df3228: mov    rdi,rbx
    0x2df322b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2df3230: mov    r14d,DWORD PTR [rbp+0x0]
    0x2df3234: mov    r15d,DWORD PTR [rbp+0x4]
    0x2df3238: mov    r12d,DWORD PTR [rbp+0x8]
    0x2df323c: add    rbp,0x10
    0x2df3240: mov    rdi,rbp
    0x2df3243: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2df3248: mov    rbp,rax
    0x2df324b: lea    rsi,[rip+0x1aa39d]        # 2f9d5ef <typeinfo name for GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)::$_0+0x3bf>
    0x2df3252: xor    eax,eax
    0x2df3254: mov    rdi,rbx
    0x2df3257: mov    edx,r14d
    0x2df325a: mov    ecx,r15d
    0x2df325d: mov    r8d,r12d
    0x2df3260: mov    r9,rbp
    0x2df3263: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2df3268: mov    rax,rbx
    0x2df326b: pop    rbx
    0x2df326c: pop    r12
    0x2df326e: pop    r14
    0x2df3270: pop    r15
    0x2df3272: pop    rbp
    0x2df3273: ret
    0x2df3274: mov    rbp,rax
    0x2df3277: mov    rdi,rbx
    0x2df327a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2df327f: mov    rdi,rbp
    0x2df3282: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2df3210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::CoastalLowlandDataHandler
// XP2 pending 0x2df22f0
GameCore::Map::Terrain::CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive) {
    /* XP2 assembly
    0x2df22f0: jmp    1fa6e30 <GameCore::Map::Terrain::CoastalLowlandDataModel::CoastalLowlandDataModel(GameCore::Map::IInstance*, FAutoArchive&)@plt>
    */
    throw "TODO: reconstruct 0x2df22f0";
}
// XP2 pending 0x2defe80
void GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    /* XP2 assembly
    0x2defe80: push   rax
    0x2defe81: mov    rdi,rsi
    0x2defe84: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2defe89: mov    rsi,rax
    0x2defe8c: pop    rax
    0x2defe8d: jmp    1f676b0 <GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)@plt>
    */
    throw "TODO: reconstruct 0x2defe80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::CoastalLowlandDataModel
// XP2 pending 0x2817900
GameCore::Map::Terrain::CoastalLowlandDataModel::~CoastalLowlandDataModel() {
    /* XP2 assembly
    0x2817900: push   rbx
    0x2817901: mov    rbx,rdi
    0x2817904: lea    rdi,[rbx+0x28]
    0x2817908: call   1ebc0a0 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::~FAutoVariable()@plt>
    0x281790d: mov    rdi,rbx
    0x2817910: pop    rbx
    0x2817911: jmp    1ee1000 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2817900";
}
// XP2 pending 0x2dedbd0
GameCore::Map::Terrain::CoastalLowlandDataModel::CoastalLowlandDataModel(GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * pkParent) {
    /* XP2 assembly
    0x2dedbd0: push   r15
    0x2dedbd2: push   r14
    0x2dedbd4: push   rbx
    0x2dedbd5: mov    r14,rsi
    0x2dedbd8: mov    rbx,rdi
    0x2dedbdb: call   1f12a00 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::vector()@plt>
    0x2dedbe0: mov    QWORD PTR [rbx+0x20],r14
    0x2dedbe4: lea    r14,[rbx+0x28]
    0x2dedbe8: mov    rdi,r14
    0x2dedbeb: call   1efbdc0 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::FAutoVariable()@plt>
    0x2dedbf0: mov    rdi,rbx
    0x2dedbf3: call   1eef6a0 <GameCore::Map::Terrain::CoastalLowlandDataModel::Initialize()@plt>
    0x2dedbf8: pop    rbx
    0x2dedbf9: pop    r14
    0x2dedbfb: pop    r15
    0x2dedbfd: ret
    0x2dedbfe: mov    r15,rax
    0x2dedc01: mov    rdi,r14
    0x2dedc04: call   1ebc0a0 <FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel>::~FAutoVariable()@plt>
    0x2dedc09: jmp    2dedc0e
    0x2dedc0b: mov    r15,rax
    0x2dedc0e: mov    rdi,rbx
    0x2dedc11: call   1ee1000 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::~vector()@plt>
    0x2dedc16: mov    rdi,r15
    0x2dedc19: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dedbd0";
}
#endif // XP2 scaffold
