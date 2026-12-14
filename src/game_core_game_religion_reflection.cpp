
#if 0 // XP2 scaffold
// GameCore::GameReligion::Reflection::ReligionEntry1
// XP2 pending 0x27674c0
GameCore::GameReligion::Reflection::ReligionEntry1::~ReligionEntry1() {
    /* XP2 assembly
    0x27674c0: push   rbx
    0x27674c1: mov    rbx,rdi
    0x27674c4: lea    rdi,[rbx+0x18]
    0x27674c8: call   1f364a0 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::~vector()@plt>
    0x27674cd: add    rbx,0x10
    0x27674d1: mov    rdi,rbx
    0x27674d4: pop    rbx
    0x27674d5: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x27674c0";
}
// XP2 pending 0x2767550
GameCore::GameReligion::Reflection::ReligionEntry1::ReligionEntry1() {
    /* XP2 assembly
    0x2767550: push   r14
    0x2767552: push   rbx
    0x2767553: push   rax
    0x2767554: mov    rbx,rdi
    0x2767557: lea    r14,[rbx+0x10]
    0x276755b: mov    rdi,r14
    0x276755e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2767563: add    rbx,0x18
    0x2767567: mov    rdi,rbx
    0x276756a: call   1f30430 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::vector()@plt>
    0x276756f: add    rsp,0x8
    0x2767573: pop    rbx
    0x2767574: pop    r14
    0x2767576: ret
    0x2767577: mov    rbx,rax
    0x276757a: mov    rdi,r14
    0x276757d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2767582: mov    rdi,rbx
    0x2767585: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2767550";
}
// XP2 pending 0x27677d0
GameCore::GameReligion::Reflection::ReligionEntry1::ReligionEntry1(const GameCore::GameReligion::Reflection::ReligionEntry1 &) {
    /* XP2 assembly
    0x27677d0: push   r15
    0x27677d2: push   r14
    0x27677d4: push   rbx
    0x27677d5: mov    r15,rsi
    0x27677d8: mov    rbx,rdi
    0x27677db: mov    eax,DWORD PTR [r15+0x8]
    0x27677df: mov    DWORD PTR [rbx+0x8],eax
    0x27677e2: mov    rax,QWORD PTR [r15]
    0x27677e5: mov    QWORD PTR [rbx],rax
    0x27677e8: lea    r14,[rbx+0x10]
    0x27677ec: lea    rsi,[r15+0x10]
    0x27677f0: mov    rdi,r14
    0x27677f3: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27677f8: add    rbx,0x18
    0x27677fc: add    r15,0x18
    0x2767800: mov    rdi,rbx
    0x2767803: mov    rsi,r15
    0x2767806: call   1f36a90 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::vector(eastl::vector<GameCore::BeliefTypes, eastl::allocator> const&)@plt>
    0x276780b: pop    rbx
    0x276780c: pop    r14
    0x276780e: pop    r15
    0x2767810: ret
    0x2767811: mov    rbx,rax
    0x2767814: mov    rdi,r14
    0x2767817: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x276781c: mov    rdi,rbx
    0x276781f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27677d0";
}
// XP2 pending 0x2767c80
GameCore::GameReligion::Reflection::ReligionEntry1::ReligionEntry1(GameCore::GameReligion::Reflection::ReligionEntry1 &&) {
    /* XP2 assembly
    0x2767c80: push   r15
    0x2767c82: push   r14
    0x2767c84: push   rbx
    0x2767c85: mov    r15,rsi
    0x2767c88: mov    rbx,rdi
    0x2767c8b: mov    eax,DWORD PTR [r15+0x8]
    0x2767c8f: mov    DWORD PTR [rbx+0x8],eax
    0x2767c92: mov    rax,QWORD PTR [r15]
    0x2767c95: mov    QWORD PTR [rbx],rax
    0x2767c98: lea    r14,[rbx+0x10]
    0x2767c9c: lea    rsi,[r15+0x10]
    0x2767ca0: mov    rdi,r14
    0x2767ca3: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2767ca8: add    rbx,0x18
    0x2767cac: add    r15,0x18
    0x2767cb0: mov    rdi,rbx
    0x2767cb3: mov    rsi,r15
    0x2767cb6: call   1ed6680 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::vector(eastl::vector<GameCore::BeliefTypes, eastl::allocator>&&)@plt>
    0x2767cbb: pop    rbx
    0x2767cbc: pop    r14
    0x2767cbe: pop    r15
    0x2767cc0: ret
    0x2767cc1: mov    rbx,rax
    0x2767cc4: mov    rdi,r14
    0x2767cc7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2767ccc: mov    rdi,rbx
    0x2767ccf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2767c80";
}
// XP2 pending 0x2768140
GameCore::GameReligion::Reflection::ReligionEntry1 & GameCore::GameReligion::Reflection::ReligionEntry1::operator=(GameCore::GameReligion::Reflection::ReligionEntry1 &&) {
    /* XP2 assembly
    0x2768140: push   r14
    0x2768142: push   rbx
    0x2768143: push   rax
    0x2768144: mov    rbx,rsi
    0x2768147: mov    r14,rdi
    0x276814a: mov    eax,DWORD PTR [rbx+0x8]
    0x276814d: mov    DWORD PTR [r14+0x8],eax
    0x2768151: mov    rax,QWORD PTR [rbx]
    0x2768154: mov    QWORD PTR [r14],rax
    0x2768157: lea    rdi,[r14+0x10]
    0x276815b: lea    rsi,[rbx+0x10]
    0x276815f: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2768164: lea    rdi,[r14+0x18]
    0x2768168: add    rbx,0x18
    0x276816c: mov    rsi,rbx
    0x276816f: call   1f40be0 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BeliefTypes, eastl::allocator>&&)@plt>
    0x2768174: mov    rax,r14
    0x2768177: add    rsp,0x8
    0x276817b: pop    rbx
    0x276817c: pop    r14
    0x276817e: ret
    */
    throw "TODO: reconstruct 0x2768140";
}
// XP2 pending 0x27681c0
GameCore::GameReligion::Reflection::ReligionEntry1 & GameCore::GameReligion::Reflection::ReligionEntry1::operator=(const GameCore::GameReligion::Reflection::ReligionEntry1 &) {
    /* XP2 assembly
    0x27681c0: push   r14
    0x27681c2: push   rbx
    0x27681c3: push   rax
    0x27681c4: mov    rbx,rsi
    0x27681c7: mov    r14,rdi
    0x27681ca: mov    eax,DWORD PTR [rbx+0x8]
    0x27681cd: mov    DWORD PTR [r14+0x8],eax
    0x27681d1: mov    rax,QWORD PTR [rbx]
    0x27681d4: mov    QWORD PTR [r14],rax
    0x27681d7: lea    rdi,[r14+0x10]
    0x27681db: lea    rsi,[rbx+0x10]
    0x27681df: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27681e4: lea    rdi,[r14+0x18]
    0x27681e8: add    rbx,0x18
    0x27681ec: mov    rsi,rbx
    0x27681ef: call   1e4a0a0 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BeliefTypes, eastl::allocator> const&)@plt>
    0x27681f4: mov    rax,r14
    0x27681f7: add    rsp,0x8
    0x27681fb: pop    rbx
    0x27681fc: pop    r14
    0x27681fe: ret
    */
    throw "TODO: reconstruct 0x27681c0";
}
#endif // XP2 scaffold
