
#if 0 // XP2 scaffold
// GameCore::Governor::Reflection::Variants1
// XP2 pending 0x276d020
GameCore::Governor::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x276d020: push   r14
    0x276d022: push   rbx
    0x276d023: push   rax
    0x276d024: mov    rbx,rdi
    0x276d027: lea    r14,[rbx+0x8]
    0x276d02b: mov    rdi,r14
    0x276d02e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x276d033: add    rbx,0x10
    0x276d037: mov    rdi,rbx
    0x276d03a: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x276d03f: add    rsp,0x8
    0x276d043: pop    rbx
    0x276d044: pop    r14
    0x276d046: ret
    0x276d047: mov    rbx,rax
    0x276d04a: mov    rdi,r14
    0x276d04d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x276d052: mov    rdi,rbx
    0x276d055: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x276d020";
}
// XP2 pending 0x276d060
GameCore::Governor::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x276d060: add    rdi,0x8
    0x276d064: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x276d060";
}
// XP2 pending 0x27d8520
GameCore::Governor::Reflection::Variants1 & GameCore::Governor::Reflection::Variants1::operator=(const GameCore::Governor::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27d8520: push   r14
    0x27d8522: push   rbx
    0x27d8523: push   rax
    0x27d8524: mov    r14,rsi
    0x27d8527: mov    rbx,rdi
    0x27d852a: mov    rax,QWORD PTR [r14]
    0x27d852d: mov    QWORD PTR [rbx],rax
    0x27d8530: lea    rdi,[rbx+0x8]
    0x27d8534: lea    rsi,[r14+0x8]
    0x27d8538: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27d853d: lea    rdi,[rbx+0x10]
    0x27d8541: lea    rsi,[r14+0x10]
    0x27d8545: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x27d854a: movups xmm0,XMMWORD PTR [r14+0x18]
    0x27d854f: movups XMMWORD PTR [rbx+0x18],xmm0
    0x27d8553: mov    rax,QWORD PTR [r14+0x28]
    0x27d8557: mov    QWORD PTR [rbx+0x28],rax
    0x27d855b: mov    rax,rbx
    0x27d855e: add    rsp,0x8
    0x27d8562: pop    rbx
    0x27d8563: pop    r14
    0x27d8565: ret
    */
    throw "TODO: reconstruct 0x27d8520";
}
// XP2 pending 0x27d86d0
GameCore::Governor::Reflection::Variants1::Variants1(const GameCore::Governor::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27d86d0: push   r15
    0x27d86d2: push   r14
    0x27d86d4: push   rbx
    0x27d86d5: mov    r14,rsi
    0x27d86d8: mov    rbx,rdi
    0x27d86db: mov    rax,QWORD PTR [r14]
    0x27d86de: mov    QWORD PTR [rbx],rax
    0x27d86e1: lea    r15,[rbx+0x8]
    0x27d86e5: lea    rsi,[r14+0x8]
    0x27d86e9: mov    rdi,r15
    0x27d86ec: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x27d86f1: lea    rdi,[rbx+0x10]
    0x27d86f5: lea    rsi,[r14+0x10]
    0x27d86f9: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x27d86fe: mov    rax,QWORD PTR [r14+0x28]
    0x27d8702: mov    QWORD PTR [rbx+0x28],rax
    0x27d8706: movups xmm0,XMMWORD PTR [r14+0x18]
    0x27d870b: movups XMMWORD PTR [rbx+0x18],xmm0
    0x27d870f: pop    rbx
    0x27d8710: pop    r14
    0x27d8712: pop    r15
    0x27d8714: ret
    0x27d8715: mov    rbx,rax
    0x27d8718: mov    rdi,r15
    0x27d871b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27d8720: mov    rdi,rbx
    0x27d8723: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27d86d0";
}
// XP2 pending 0x27d8940
GameCore::Governor::Reflection::Variants1::Variants1(GameCore::Governor::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x27d8940: push   r14
    0x27d8942: push   rbx
    0x27d8943: push   rax
    0x27d8944: mov    rbx,rsi
    0x27d8947: mov    r14,rdi
    0x27d894a: mov    rax,QWORD PTR [rbx]
    0x27d894d: mov    QWORD PTR [r14],rax
    0x27d8950: lea    rdi,[r14+0x8]
    0x27d8954: lea    rsi,[rbx+0x8]
    0x27d8958: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x27d895d: lea    rdi,[r14+0x10]
    0x27d8961: lea    rsi,[rbx+0x10]
    0x27d8965: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x27d896a: mov    rax,QWORD PTR [rbx+0x28]
    0x27d896e: mov    QWORD PTR [r14+0x28],rax
    0x27d8972: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x27d8976: movups XMMWORD PTR [r14+0x18],xmm0
    0x27d897b: add    rsp,0x8
    0x27d897f: pop    rbx
    0x27d8980: pop    r14
    0x27d8982: ret
    */
    throw "TODO: reconstruct 0x27d8940";
}
// XP2 pending 0x27d8a40
GameCore::Governor::Reflection::Variants1 & GameCore::Governor::Reflection::Variants1::operator=(GameCore::Governor::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x27d8a40: push   r14
    0x27d8a42: push   rbx
    0x27d8a43: push   rax
    0x27d8a44: mov    r14,rsi
    0x27d8a47: mov    rbx,rdi
    0x27d8a4a: mov    rax,QWORD PTR [r14]
    0x27d8a4d: mov    QWORD PTR [rbx],rax
    0x27d8a50: lea    rdi,[rbx+0x8]
    0x27d8a54: lea    rsi,[r14+0x8]
    0x27d8a58: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x27d8a5d: lea    rdi,[rbx+0x10]
    0x27d8a61: lea    rsi,[r14+0x10]
    0x27d8a65: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x27d8a6a: movups xmm0,XMMWORD PTR [r14+0x18]
    0x27d8a6f: movups XMMWORD PTR [rbx+0x18],xmm0
    0x27d8a73: mov    rax,QWORD PTR [r14+0x28]
    0x27d8a77: mov    QWORD PTR [rbx+0x28],rax
    0x27d8a7b: mov    rax,rbx
    0x27d8a7e: add    rsp,0x8
    0x27d8a82: pop    rbx
    0x27d8a83: pop    r14
    0x27d8a85: ret
    */
    throw "TODO: reconstruct 0x27d8a40";
}
#endif // XP2 scaffold
