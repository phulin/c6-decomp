
#if 0 // XP2 scaffold
// GameCore::GameNationalParks::Reflection::ParkData1
// XP2 pending 0x2764940
GameCore::GameNationalParks::Reflection::ParkData1::~ParkData1() {
    /* XP2 assembly
    0x2764940: push   rbx
    0x2764941: mov    rbx,rdi
    0x2764944: lea    rdi,[rbx+0x30]
    0x2764948: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x276494d: add    rbx,0x8
    0x2764951: mov    rdi,rbx
    0x2764954: pop    rbx
    0x2764955: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2764940";
}
// XP2 pending 0x2764ad0
GameCore::GameNationalParks::Reflection::ParkData1 & GameCore::GameNationalParks::Reflection::ParkData1::operator=(const GameCore::GameNationalParks::Reflection::ParkData1 &) {
    /* XP2 assembly
    0x2764ad0: push   r14
    0x2764ad2: push   rbx
    0x2764ad3: push   rax
    0x2764ad4: mov    rbx,rsi
    0x2764ad7: mov    r14,rdi
    0x2764ada: mov    rax,QWORD PTR [rbx]
    0x2764add: mov    QWORD PTR [r14],rax
    0x2764ae0: lea    rdi,[r14+0x8]
    0x2764ae4: lea    rsi,[rbx+0x8]
    0x2764ae8: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2764aed: lea    rdi,[r14+0x28]
    0x2764af1: lea    rsi,[rbx+0x28]
    0x2764af5: call   1f25ac0 <GameCore::NationalParkID::operator=(GameCore::NationalParkID const&)@plt>
    0x2764afa: lea    rdi,[r14+0x30]
    0x2764afe: add    rbx,0x30
    0x2764b02: mov    rsi,rbx
    0x2764b05: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2764b0a: mov    rax,r14
    0x2764b0d: add    rsp,0x8
    0x2764b11: pop    rbx
    0x2764b12: pop    r14
    0x2764b14: ret
    */
    throw "TODO: reconstruct 0x2764ad0";
}
// XP2 pending 0x2764c20
GameCore::GameNationalParks::Reflection::ParkData1::ParkData1(const GameCore::GameNationalParks::Reflection::ParkData1 &) {
    /* XP2 assembly
    0x2764c20: push   r15
    0x2764c22: push   r14
    0x2764c24: push   rbx
    0x2764c25: mov    r15,rsi
    0x2764c28: mov    rbx,rdi
    0x2764c2b: mov    rax,QWORD PTR [r15]
    0x2764c2e: mov    QWORD PTR [rbx],rax
    0x2764c31: lea    r14,[rbx+0x8]
    0x2764c35: lea    rsi,[r15+0x8]
    0x2764c39: mov    rdi,r14
    0x2764c3c: call   1ed5530 <eastl::vector<int, eastl::allocator>::vector(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2764c41: lea    rdi,[rbx+0x28]
    0x2764c45: lea    rsi,[r15+0x28]
    0x2764c49: call   1f1ba00 <GameCore::NationalParkID::NationalParkID(GameCore::NationalParkID const&)@plt>
    0x2764c4e: add    rbx,0x30
    0x2764c52: add    r15,0x30
    0x2764c56: mov    rdi,rbx
    0x2764c59: mov    rsi,r15
    0x2764c5c: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2764c61: pop    rbx
    0x2764c62: pop    r14
    0x2764c64: pop    r15
    0x2764c66: ret
    0x2764c67: mov    rbx,rax
    0x2764c6a: mov    rdi,r14
    0x2764c6d: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2764c72: mov    rdi,rbx
    0x2764c75: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2764c20";
}
// XP2 pending 0x2764cb0
GameCore::GameNationalParks::Reflection::ParkData1::ParkData1() {
    /* XP2 assembly
    0x2764cb0: push   r14
    0x2764cb2: push   rbx
    0x2764cb3: push   rax
    0x2764cb4: mov    rbx,rdi
    0x2764cb7: lea    r14,[rbx+0x8]
    0x2764cbb: mov    rdi,r14
    0x2764cbe: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2764cc3: lea    rdi,[rbx+0x28]
    0x2764cc7: call   1ed8270 <GameCore::NationalParkID::NationalParkID()@plt>
    0x2764ccc: add    rbx,0x30
    0x2764cd0: mov    rdi,rbx
    0x2764cd3: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2764cd8: add    rsp,0x8
    0x2764cdc: pop    rbx
    0x2764cdd: pop    r14
    0x2764cdf: ret
    0x2764ce0: mov    rbx,rax
    0x2764ce3: mov    rdi,r14
    0x2764ce6: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2764ceb: mov    rdi,rbx
    0x2764cee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2764cb0";
}
// XP2 pending 0x27650c0
GameCore::GameNationalParks::Reflection::ParkData1::ParkData1(GameCore::GameNationalParks::Reflection::ParkData1 &&) {
    /* XP2 assembly
    0x27650c0: push   r15
    0x27650c2: push   r14
    0x27650c4: push   rbx
    0x27650c5: mov    r15,rsi
    0x27650c8: mov    rbx,rdi
    0x27650cb: mov    rax,QWORD PTR [r15]
    0x27650ce: mov    QWORD PTR [rbx],rax
    0x27650d1: lea    r14,[rbx+0x8]
    0x27650d5: lea    rsi,[r15+0x8]
    0x27650d9: mov    rdi,r14
    0x27650dc: call   1e87820 <eastl::vector<int, eastl::allocator>::vector(eastl::vector<int, eastl::allocator>&&)@plt>
    0x27650e1: lea    rdi,[rbx+0x28]
    0x27650e5: lea    rsi,[r15+0x28]
    0x27650e9: call   1f4ae70 <GameCore::NationalParkID::NationalParkID(GameCore::NationalParkID&&)@plt>
    0x27650ee: add    rbx,0x30
    0x27650f2: add    r15,0x30
    0x27650f6: mov    rdi,rbx
    0x27650f9: mov    rsi,r15
    0x27650fc: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2765101: pop    rbx
    0x2765102: pop    r14
    0x2765104: pop    r15
    0x2765106: ret
    0x2765107: mov    rbx,rax
    0x276510a: mov    rdi,r14
    0x276510d: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2765112: mov    rdi,rbx
    0x2765115: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27650c0";
}
// XP2 pending 0x27651a0
GameCore::GameNationalParks::Reflection::ParkData1 & GameCore::GameNationalParks::Reflection::ParkData1::operator=(GameCore::GameNationalParks::Reflection::ParkData1 &&) {
    /* XP2 assembly
    0x27651a0: push   r14
    0x27651a2: push   rbx
    0x27651a3: push   rax
    0x27651a4: mov    rbx,rsi
    0x27651a7: mov    r14,rdi
    0x27651aa: mov    rax,QWORD PTR [rbx]
    0x27651ad: mov    QWORD PTR [r14],rax
    0x27651b0: lea    rdi,[r14+0x8]
    0x27651b4: lea    rsi,[rbx+0x8]
    0x27651b8: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x27651bd: lea    rdi,[r14+0x28]
    0x27651c1: lea    rsi,[rbx+0x28]
    0x27651c5: call   1e8ebb0 <GameCore::NationalParkID::operator=(GameCore::NationalParkID&&)@plt>
    0x27651ca: lea    rdi,[r14+0x30]
    0x27651ce: add    rbx,0x30
    0x27651d2: mov    rsi,rbx
    0x27651d5: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x27651da: mov    rax,r14
    0x27651dd: add    rsp,0x8
    0x27651e1: pop    rbx
    0x27651e2: pop    r14
    0x27651e4: ret
    */
    throw "TODO: reconstruct 0x27651a0";
}
#endif // XP2 scaffold
