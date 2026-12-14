#include "xp2/GameCore/Game/Climate/OneOff.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2730a40
GameCore::Game::Climate::OneOff & OneOff::operator=(const GameCore::Game::Climate::OneOff & rhs) {
    /* XP2 assembly
    0x2730a40: push   r14
    0x2730a42: push   rbx
    0x2730a43: push   rax
    0x2730a44: mov    rbx,rsi
    0x2730a47: mov    r14,rdi
    0x2730a4a: mov    eax,DWORD PTR [rbx]
    0x2730a4c: mov    DWORD PTR [r14],eax
    0x2730a4f: mov    eax,DWORD PTR [rbx+0x4]
    0x2730a52: mov    DWORD PTR [r14+0x4],eax
    0x2730a56: mov    eax,DWORD PTR [rbx+0x8]
    0x2730a59: mov    DWORD PTR [r14+0x8],eax
    0x2730a5d: lea    rsi,[rbx+0x10]
    0x2730a61: lea    rdi,[r14+0x10]
    0x2730a65: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2730a6a: mov    eax,DWORD PTR [rbx+0x30]
    0x2730a6d: mov    DWORD PTR [r14+0x30],eax
    0x2730a71: add    rbx,0x38
    0x2730a75: lea    rdi,[r14+0x38]
    0x2730a79: mov    rsi,rbx
    0x2730a7c: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2730a81: mov    rax,r14
    0x2730a84: add    rsp,0x8
    0x2730a88: pop    rbx
    0x2730a89: pop    r14
    0x2730a8b: ret
    */
    xp2::unimplemented(0x2730a40);
}

// XP2 pending 0x2731e90
OneOff::~OneOff() {
    /* XP2 assembly
    0x2731e90: push   rbx
    0x2731e91: mov    rbx,rdi
    0x2731e94: lea    rdi,[rbx+0x38]
    0x2731e98: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2731e9d: add    rbx,0x10
    0x2731ea1: mov    rdi,rbx
    0x2731ea4: pop    rbx
    0x2731ea5: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2731e90);
}

// XP2 pending 0x2732430
GameCore::Game::Climate::OneOff & OneOff::operator=(GameCore::Game::Climate::OneOff && rhs) {
    /* XP2 assembly
    0x2732430: push   r14
    0x2732432: push   rbx
    0x2732433: push   rax
    0x2732434: mov    rbx,rsi
    0x2732437: mov    r14,rdi
    0x273243a: mov    eax,DWORD PTR [rbx]
    0x273243c: mov    DWORD PTR [r14],eax
    0x273243f: mov    eax,DWORD PTR [rbx+0x4]
    0x2732442: mov    DWORD PTR [r14+0x4],eax
    0x2732446: mov    eax,DWORD PTR [rbx+0x8]
    0x2732449: mov    DWORD PTR [r14+0x8],eax
    0x273244d: lea    rsi,[rbx+0x10]
    0x2732451: lea    rdi,[r14+0x10]
    0x2732455: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x273245a: mov    eax,DWORD PTR [rbx+0x30]
    0x273245d: mov    DWORD PTR [r14+0x30],eax
    0x2732461: add    rbx,0x38
    0x2732465: lea    rdi,[r14+0x38]
    0x2732469: mov    rsi,rbx
    0x273246c: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2732471: mov    rax,r14
    0x2732474: add    rsp,0x8
    0x2732478: pop    rbx
    0x2732479: pop    r14
    0x273247b: ret
    */
    xp2::unimplemented(0x2732430);
}

// XP2 pending 0x2974680
const char * OneOff::GetName() const {
    /* XP2 assembly
    0x2974680: add    rdi,0x38
    0x2974684: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x2974680);
}

// XP2 pending 0x29751d0
xp2::Type<"AutoVariableString"> OneOff::toString() const {
    /* XP2 assembly
    0x29751d0: push   rbp
    0x29751d1: push   r15
    0x29751d3: push   r14
    0x29751d5: push   r12
    0x29751d7: push   rbx
    0x29751d8: mov    rbx,rsi
    0x29751db: mov    r14,rdi
    0x29751de: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29751e3: mov    esi,0x100
    0x29751e8: mov    rdi,r14
    0x29751eb: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29751f0: mov    r15d,DWORD PTR [rbx]
    0x29751f3: mov    r12d,DWORD PTR [rbx+0x4]
    0x29751f7: mov    ebp,DWORD PTR [rbx+0x30]
    0x29751fa: add    rbx,0x38
    0x29751fe: mov    rdi,rbx
    0x2975201: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2975206: mov    rbx,rax
    0x2975209: lea    rsi,[rip+0x5c1f01]        # 2f37111 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x8d1>
    0x2975210: xor    eax,eax
    0x2975212: mov    rdi,r14
    0x2975215: mov    edx,r15d
    0x2975218: mov    ecx,r12d
    0x297521b: mov    r8d,ebp
    0x297521e: mov    r9,rbx
    0x2975221: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2975226: mov    rax,r14
    0x2975229: pop    rbx
    0x297522a: pop    r12
    0x297522c: pop    r14
    0x297522e: pop    r15
    0x2975230: pop    rbp
    0x2975231: ret
    0x2975232: mov    rbx,rax
    0x2975235: mov    rdi,r14
    0x2975238: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x297523d: mov    rdi,rbx
    0x2975240: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29751d0);
}

} // namespace xp2::GameCore::Game::Climate
