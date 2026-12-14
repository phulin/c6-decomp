
#if 0 // XP2 scaffold
// GameCore::GameHistoryManager::Reflection::Moment1
// XP2 pending 0x275e530
GameCore::GameHistoryManager::Reflection::Moment1::~Moment1() {
    /* XP2 assembly
    0x275e530: push   rbx
    0x275e531: mov    rbx,rdi
    0x275e534: lea    rdi,[rbx+0x48]
    0x275e538: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x275e53d: add    rbx,0x28
    0x275e541: mov    rdi,rbx
    0x275e544: pop    rbx
    0x275e545: jmp    1e30b60 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x275e530";
}
// XP2 pending 0x275e840
GameCore::GameHistoryManager::Reflection::Moment1 & GameCore::GameHistoryManager::Reflection::Moment1::operator=(const GameCore::GameHistoryManager::Reflection::Moment1 &) {
    /* XP2 assembly
    0x275e840: push   r14
    0x275e842: push   rbx
    0x275e843: push   rax
    0x275e844: mov    rbx,rsi
    0x275e847: mov    r14,rdi
    0x275e84a: mov    al,BYTE PTR [rbx+0x20]
    0x275e84d: mov    BYTE PTR [r14+0x20],al
    0x275e851: movups xmm0,XMMWORD PTR [rbx]
    0x275e854: movups xmm1,XMMWORD PTR [rbx+0x10]
    0x275e858: movups XMMWORD PTR [r14+0x10],xmm1
    0x275e85d: movups XMMWORD PTR [r14],xmm0
    0x275e861: lea    rdi,[r14+0x28]
    0x275e865: lea    rsi,[rbx+0x28]
    0x275e869: call   1f32db0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::operator=(eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> const&)@plt>
    0x275e86e: lea    rdi,[r14+0x48]
    0x275e872: add    rbx,0x48
    0x275e876: mov    rsi,rbx
    0x275e879: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x275e87e: mov    rax,r14
    0x275e881: add    rsp,0x8
    0x275e885: pop    rbx
    0x275e886: pop    r14
    0x275e888: ret
    */
    throw "TODO: reconstruct 0x275e840";
}
// XP2 pending 0x275e980
GameCore::GameHistoryManager::Reflection::Moment1::Moment1(const GameCore::GameHistoryManager::Reflection::Moment1 &) {
    /* XP2 assembly
    0x275e980: push   r15
    0x275e982: push   r14
    0x275e984: push   rbx
    0x275e985: mov    r15,rsi
    0x275e988: mov    rbx,rdi
    0x275e98b: mov    rax,QWORD PTR [r15]
    0x275e98e: mov    QWORD PTR [rbx],rax
    0x275e991: lea    rdi,[rbx+0x8]
    0x275e995: lea    rsi,[r15+0x8]
    0x275e999: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x275e99e: mov    al,BYTE PTR [r15+0x20]
    0x275e9a2: mov    BYTE PTR [rbx+0x20],al
    0x275e9a5: movups xmm0,XMMWORD PTR [r15+0x10]
    0x275e9aa: movups XMMWORD PTR [rbx+0x10],xmm0
    0x275e9ae: lea    r14,[rbx+0x28]
    0x275e9b2: lea    rsi,[r15+0x28]
    0x275e9b6: mov    rdi,r14
    0x275e9b9: call   1f48d50 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::vector(eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> const&)@plt>
    0x275e9be: add    rbx,0x48
    0x275e9c2: add    r15,0x48
    0x275e9c6: mov    rdi,rbx
    0x275e9c9: mov    rsi,r15
    0x275e9cc: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x275e9d1: pop    rbx
    0x275e9d2: pop    r14
    0x275e9d4: pop    r15
    0x275e9d6: ret
    0x275e9d7: mov    rbx,rax
    0x275e9da: mov    rdi,r14
    0x275e9dd: call   1e30b60 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::~vector()@plt>
    0x275e9e2: mov    rdi,rbx
    0x275e9e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x275e980";
}
// XP2 pending 0x275eed0
GameCore::GameHistoryManager::Reflection::Moment1::Moment1(GameCore::GameHistoryManager::Reflection::Moment1 &&) {
    /* XP2 assembly
    0x275eed0: push   r15
    0x275eed2: push   r14
    0x275eed4: push   rbx
    0x275eed5: mov    r15,rsi
    0x275eed8: mov    rbx,rdi
    0x275eedb: mov    rax,QWORD PTR [r15]
    0x275eede: mov    QWORD PTR [rbx],rax
    0x275eee1: lea    rdi,[rbx+0x8]
    0x275eee5: lea    rsi,[r15+0x8]
    0x275eee9: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x275eeee: mov    al,BYTE PTR [r15+0x20]
    0x275eef2: mov    BYTE PTR [rbx+0x20],al
    0x275eef5: movups xmm0,XMMWORD PTR [r15+0x10]
    0x275eefa: movups XMMWORD PTR [rbx+0x10],xmm0
    0x275eefe: lea    r14,[rbx+0x28]
    0x275ef02: lea    rsi,[r15+0x28]
    0x275ef06: mov    rdi,r14
    0x275ef09: call   1e3ebf0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::vector(eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>&&)@plt>
    0x275ef0e: add    rbx,0x48
    0x275ef12: add    r15,0x48
    0x275ef16: mov    rdi,rbx
    0x275ef19: mov    rsi,r15
    0x275ef1c: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x275ef21: pop    rbx
    0x275ef22: pop    r14
    0x275ef24: pop    r15
    0x275ef26: ret
    0x275ef27: mov    rbx,rax
    0x275ef2a: mov    rdi,r14
    0x275ef2d: call   1e30b60 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::~vector()@plt>
    0x275ef32: mov    rdi,rbx
    0x275ef35: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x275eed0";
}
// XP2 pending 0x275f3e0
GameCore::GameHistoryManager::Reflection::Moment1 & GameCore::GameHistoryManager::Reflection::Moment1::operator=(GameCore::GameHistoryManager::Reflection::Moment1 &&) {
    /* XP2 assembly
    0x275f3e0: push   r14
    0x275f3e2: push   rbx
    0x275f3e3: push   rax
    0x275f3e4: mov    rbx,rsi
    0x275f3e7: mov    r14,rdi
    0x275f3ea: mov    rax,QWORD PTR [rbx]
    0x275f3ed: mov    QWORD PTR [r14],rax
    0x275f3f0: mov    rax,QWORD PTR [rbx+0x8]
    0x275f3f4: mov    QWORD PTR [r14+0x8],rax
    0x275f3f8: mov    al,BYTE PTR [rbx+0x20]
    0x275f3fb: mov    BYTE PTR [r14+0x20],al
    0x275f3ff: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x275f403: movups XMMWORD PTR [r14+0x10],xmm0
    0x275f408: lea    rdi,[r14+0x28]
    0x275f40c: lea    rsi,[rbx+0x28]
    0x275f410: call   1e48930 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::operator=(eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>&&)@plt>
    0x275f415: lea    rdi,[r14+0x48]
    0x275f419: add    rbx,0x48
    0x275f41d: mov    rsi,rbx
    0x275f420: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x275f425: mov    rax,r14
    0x275f428: add    rsp,0x8
    0x275f42c: pop    rbx
    0x275f42d: pop    r14
    0x275f42f: ret
    */
    throw "TODO: reconstruct 0x275f3e0";
}
// XP2 pending 0x275f580
GameCore::GameHistoryManager::Reflection::Moment1::Moment1() {
    /* XP2 assembly
    0x275f580: push   r14
    0x275f582: push   rbx
    0x275f583: push   rax
    0x275f584: mov    rbx,rdi
    0x275f587: lea    rdi,[rbx+0x8]
    0x275f58b: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x275f590: lea    r14,[rbx+0x28]
    0x275f594: mov    rdi,r14
    0x275f597: call   1f1a1b0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::vector()@plt>
    0x275f59c: add    rbx,0x48
    0x275f5a0: mov    rdi,rbx
    0x275f5a3: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x275f5a8: add    rsp,0x8
    0x275f5ac: pop    rbx
    0x275f5ad: pop    r14
    0x275f5af: ret
    0x275f5b0: mov    rbx,rax
    0x275f5b3: mov    rdi,r14
    0x275f5b6: call   1e30b60 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::~vector()@plt>
    0x275f5bb: mov    rdi,rbx
    0x275f5be: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x275f580";
}
// XP2 pending 0x275ec40
bool GameCore::GameHistoryManager::Reflection::Moment1::operator==(const GameCore::GameHistoryManager::Reflection::Moment1 & rhs) const {
    /* XP2 assembly
    0x275ec40: push   r14
    0x275ec42: push   rbx
    0x275ec43: push   rax
    0x275ec44: mov    r14,rsi
    0x275ec47: mov    rbx,rdi
    0x275ec4a: mov    eax,DWORD PTR [rbx+0x18]
    0x275ec4d: cmp    eax,DWORD PTR [r14+0x18]
    0x275ec51: jne    275ecb2
    0x275ec53: mov    eax,DWORD PTR [rbx+0x1c]
    0x275ec56: cmp    eax,DWORD PTR [r14+0x1c]
    0x275ec5a: jne    275ecb2
    0x275ec5c: mov    eax,DWORD PTR [rbx]
    0x275ec5e: cmp    eax,DWORD PTR [r14]
    0x275ec61: jne    275ecb2
    0x275ec63: mov    eax,DWORD PTR [rbx+0x4]
    0x275ec66: cmp    eax,DWORD PTR [r14+0x4]
    0x275ec6a: jne    275ecb2
    0x275ec6c: lea    rdi,[rbx+0x8]
    0x275ec70: lea    rsi,[r14+0x8]
    0x275ec74: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x275ec79: test   al,al
    0x275ec7b: je     275ecb2
    0x275ec7d: mov    eax,DWORD PTR [rbx+0x10]
    0x275ec80: cmp    eax,DWORD PTR [r14+0x10]
    0x275ec84: jne    275ecb2
    0x275ec86: mov    eax,DWORD PTR [rbx+0x14]
    0x275ec89: cmp    eax,DWORD PTR [r14+0x14]
    0x275ec8d: jne    275ecb2
    0x275ec8f: mov    al,BYTE PTR [rbx+0x20]
    0x275ec92: cmp    al,BYTE PTR [r14+0x20]
    0x275ec96: jne    275ecb2
    0x275ec98: add    rbx,0x28
    0x275ec9c: add    r14,0x28
    0x275eca0: mov    rdi,rbx
    0x275eca3: mov    rsi,r14
    0x275eca6: add    rsp,0x8
    0x275ecaa: pop    rbx
    0x275ecab: pop    r14
    0x275ecad: jmp    1f634e0 <bool eastl::operator==<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>(eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> const&, eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> const&)@plt>
    0x275ecb2: xor    eax,eax
    0x275ecb4: add    rsp,0x8
    0x275ecb8: pop    rbx
    0x275ecb9: pop    r14
    0x275ecbb: ret
    */
    throw "TODO: reconstruct 0x275ec40";
}
// XP2 pending 0x275e360
bool GameCore::GameHistoryManager::Reflection::Moment1::operator!=(const GameCore::GameHistoryManager::Reflection::Moment1 & rhs) const {
    /* XP2 assembly
    0x275e360: push   rax
    0x275e361: call   1f53220 <GameCore::GameHistoryManager::Reflection::Moment1::operator==(GameCore::GameHistoryManager::Reflection::Moment1 const&) const@plt>
    0x275e366: xor    al,0x1
    0x275e368: pop    rcx
    0x275e369: ret
    */
    throw "TODO: reconstruct 0x275e360";
}
#endif // XP2 scaffold
