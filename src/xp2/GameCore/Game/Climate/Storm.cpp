#include "xp2/GameCore/Game/Climate/Storm.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2730510
GameCore::Game::Climate::Storm & Storm::operator=(const GameCore::Game::Climate::Storm & rhs) {
    /* XP2 assembly
    0x2730510: push   r14
    0x2730512: push   rbx
    0x2730513: push   rax
    0x2730514: mov    rbx,rsi
    0x2730517: mov    r14,rdi
    0x273051a: mov    eax,DWORD PTR [rbx]
    0x273051c: mov    DWORD PTR [r14],eax
    0x273051f: mov    eax,DWORD PTR [rbx+0x4]
    0x2730522: mov    DWORD PTR [r14+0x4],eax
    0x2730526: mov    eax,DWORD PTR [rbx+0x8]
    0x2730529: mov    DWORD PTR [r14+0x8],eax
    0x273052d: mov    eax,DWORD PTR [rbx+0xc]
    0x2730530: mov    DWORD PTR [r14+0xc],eax
    0x2730534: mov    eax,DWORD PTR [rbx+0x10]
    0x2730537: mov    DWORD PTR [r14+0x10],eax
    0x273053b: lea    rsi,[rbx+0x18]
    0x273053f: lea    rdi,[r14+0x18]
    0x2730543: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2730548: lea    rsi,[rbx+0x38]
    0x273054c: lea    rdi,[r14+0x38]
    0x2730550: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2730555: mov    al,BYTE PTR [rbx+0x58]
    0x2730558: mov    BYTE PTR [r14+0x58],al
    0x273055c: mov    eax,DWORD PTR [rbx+0x5c]
    0x273055f: mov    DWORD PTR [r14+0x5c],eax
    0x2730563: add    rbx,0x60
    0x2730567: lea    rdi,[r14+0x60]
    0x273056b: mov    rsi,rbx
    0x273056e: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2730573: mov    rax,r14
    0x2730576: add    rsp,0x8
    0x273057a: pop    rbx
    0x273057b: pop    r14
    0x273057d: ret
    */
    xp2::unimplemented(0x2730510);
}

// XP2 pending 0x2730580
GameCore::Game::Climate::Storm & Storm::operator=(GameCore::Game::Climate::Storm && rhs) {
    /* XP2 assembly
    0x2730580: push   r14
    0x2730582: push   rbx
    0x2730583: push   rax
    0x2730584: mov    rbx,rsi
    0x2730587: mov    r14,rdi
    0x273058a: mov    eax,DWORD PTR [rbx]
    0x273058c: mov    DWORD PTR [r14],eax
    0x273058f: mov    eax,DWORD PTR [rbx+0x4]
    0x2730592: mov    DWORD PTR [r14+0x4],eax
    0x2730596: mov    eax,DWORD PTR [rbx+0x8]
    0x2730599: mov    DWORD PTR [r14+0x8],eax
    0x273059d: mov    eax,DWORD PTR [rbx+0xc]
    0x27305a0: mov    DWORD PTR [r14+0xc],eax
    0x27305a4: mov    eax,DWORD PTR [rbx+0x10]
    0x27305a7: mov    DWORD PTR [r14+0x10],eax
    0x27305ab: lea    rsi,[rbx+0x18]
    0x27305af: lea    rdi,[r14+0x18]
    0x27305b3: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x27305b8: lea    rsi,[rbx+0x38]
    0x27305bc: lea    rdi,[r14+0x38]
    0x27305c0: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x27305c5: mov    al,BYTE PTR [rbx+0x58]
    0x27305c8: mov    BYTE PTR [r14+0x58],al
    0x27305cc: mov    eax,DWORD PTR [rbx+0x5c]
    0x27305cf: mov    DWORD PTR [r14+0x5c],eax
    0x27305d3: add    rbx,0x60
    0x27305d7: lea    rdi,[r14+0x60]
    0x27305db: mov    rsi,rbx
    0x27305de: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x27305e3: mov    rax,r14
    0x27305e6: add    rsp,0x8
    0x27305ea: pop    rbx
    0x27305eb: pop    r14
    0x27305ed: ret
    */
    xp2::unimplemented(0x2730580);
}

// XP2 pending 0x2734ab0
Storm::~Storm() {
    /* XP2 assembly
    0x2734ab0: push   rbx
    0x2734ab1: mov    rbx,rdi
    0x2734ab4: lea    rdi,[rbx+0x60]
    0x2734ab8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2734abd: lea    rdi,[rbx+0x38]
    0x2734ac1: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2734ac6: add    rbx,0x18
    0x2734aca: mov    rdi,rbx
    0x2734acd: pop    rbx
    0x2734ace: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2734ab0);
}

// XP2 pending 0x29750b0
xp2::Type<"AutoVariableString"> Storm::toString() const {
    /* XP2 assembly
    0x29750b0: push   rbp
    0x29750b1: push   r15
    0x29750b3: push   r14
    0x29750b5: push   r13
    0x29750b7: push   r12
    0x29750b9: push   rbx
    0x29750ba: push   rax
    0x29750bb: mov    rbx,rsi
    0x29750be: mov    r14,rdi
    0x29750c1: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29750c6: mov    esi,0x100
    0x29750cb: mov    rdi,r14
    0x29750ce: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29750d3: mov    r15d,DWORD PTR [rbx]
    0x29750d6: mov    r12d,DWORD PTR [rbx+0x4]
    0x29750da: movzx  r13d,BYTE PTR [rbx+0x58]
    0x29750df: mov    ebp,DWORD PTR [rbx+0x5c]
    0x29750e2: add    rbx,0x60
    0x29750e6: mov    rdi,rbx
    0x29750e9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29750ee: mov    QWORD PTR [rsp],rax
    0x29750f2: lea    rsi,[rip+0x5c1f7e]        # 2f37077 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x837>
    0x29750f9: xor    eax,eax
    0x29750fb: mov    rdi,r14
    0x29750fe: mov    edx,r15d
    0x2975101: mov    ecx,r12d
    0x2975104: mov    r8d,r13d
    0x2975107: mov    r9d,ebp
    0x297510a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x297510f: mov    rax,r14
    0x2975112: add    rsp,0x8
    0x2975116: pop    rbx
    0x2975117: pop    r12
    0x2975119: pop    r13
    0x297511b: pop    r14
    0x297511d: pop    r15
    0x297511f: pop    rbp
    0x2975120: ret
    0x2975121: mov    rbx,rax
    0x2975124: mov    rdi,r14
    0x2975127: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x297512c: mov    rdi,rbx
    0x297512f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29750b0);
}

} // namespace xp2::GameCore::Game::Climate
