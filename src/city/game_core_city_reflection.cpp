
#if 0 // XP2 scaffold
// GameCore::City::Reflection::Constants1
// XP2 pending 0x2718050
GameCore::City::Reflection::Constants1::Constants1() {
    /* XP2 assembly
    0x2718050: add    rdi,0x4
    0x2718054: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    throw "TODO: reconstruct 0x2718050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Reflection::Variants1
// XP2 pending 0x2718060
GameCore::City::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x2718060: add    rdi,0x10
    0x2718064: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2718060";
}
// XP2 pending 0x2718760
GameCore::City::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x2718760: add    rdi,0x10
    0x2718764: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2718760";
}
// XP2 pending 0x271b400
GameCore::City::Reflection::Variants1 & GameCore::City::Reflection::Variants1::operator=(const GameCore::City::Reflection::Variants1 &) {
    /* XP2 assembly
    0x271b400: push   r14
    0x271b402: push   rbx
    0x271b403: push   rax
    0x271b404: mov    r14,rsi
    0x271b407: mov    rbx,rdi
    0x271b40a: mov    eax,DWORD PTR [r14+0x8]
    0x271b40e: mov    DWORD PTR [rbx+0x8],eax
    0x271b411: mov    rax,QWORD PTR [r14]
    0x271b414: mov    QWORD PTR [rbx],rax
    0x271b417: lea    rdi,[rbx+0x10]
    0x271b41b: lea    rsi,[r14+0x10]
    0x271b41f: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x271b424: mov    eax,DWORD PTR [r14+0x18]
    0x271b428: mov    DWORD PTR [rbx+0x18],eax
    0x271b42b: mov    rax,rbx
    0x271b42e: add    rsp,0x8
    0x271b432: pop    rbx
    0x271b433: pop    r14
    0x271b435: ret
    */
    throw "TODO: reconstruct 0x271b400";
}
#endif // XP2 scaffold
