#include "xp2/GameCore/Game/Climate/Drought.hpp"

namespace xp2::GameCore::Game::Climate {

// XP2 pending 0x2730720
GameCore::Game::Climate::Drought & Drought::operator=(const GameCore::Game::Climate::Drought & rhs) {
    /* XP2 assembly
    0x2730720: push   r14
    0x2730722: push   rbx
    0x2730723: push   rax
    0x2730724: mov    rbx,rsi
    0x2730727: mov    r14,rdi
    0x273072a: mov    eax,DWORD PTR [rbx]
    0x273072c: mov    DWORD PTR [r14],eax
    0x273072f: mov    eax,DWORD PTR [rbx+0x4]
    0x2730732: mov    DWORD PTR [r14+0x4],eax
    0x2730736: mov    eax,DWORD PTR [rbx+0x8]
    0x2730739: mov    DWORD PTR [r14+0x8],eax
    0x273073d: mov    eax,DWORD PTR [rbx+0xc]
    0x2730740: mov    DWORD PTR [r14+0xc],eax
    0x2730744: mov    eax,DWORD PTR [rbx+0x10]
    0x2730747: mov    DWORD PTR [r14+0x10],eax
    0x273074b: lea    rsi,[rbx+0x18]
    0x273074f: lea    rdi,[r14+0x18]
    0x2730753: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x2730758: mov    al,BYTE PTR [rbx+0x38]
    0x273075b: mov    BYTE PTR [r14+0x38],al
    0x273075f: mov    eax,DWORD PTR [rbx+0x3c]
    0x2730762: mov    DWORD PTR [r14+0x3c],eax
    0x2730766: add    rbx,0x40
    0x273076a: lea    rdi,[r14+0x40]
    0x273076e: mov    rsi,rbx
    0x2730771: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2730776: mov    rax,r14
    0x2730779: add    rsp,0x8
    0x273077d: pop    rbx
    0x273077e: pop    r14
    0x2730780: ret
    */
    xp2::unimplemented(0x2730720);
}

// XP2 pending 0x2730790
GameCore::Game::Climate::Drought & Drought::operator=(GameCore::Game::Climate::Drought && rhs) {
    /* XP2 assembly
    0x2730790: push   r14
    0x2730792: push   rbx
    0x2730793: push   rax
    0x2730794: mov    rbx,rsi
    0x2730797: mov    r14,rdi
    0x273079a: mov    eax,DWORD PTR [rbx]
    0x273079c: mov    DWORD PTR [r14],eax
    0x273079f: mov    eax,DWORD PTR [rbx+0x4]
    0x27307a2: mov    DWORD PTR [r14+0x4],eax
    0x27307a6: mov    eax,DWORD PTR [rbx+0x8]
    0x27307a9: mov    DWORD PTR [r14+0x8],eax
    0x27307ad: mov    eax,DWORD PTR [rbx+0xc]
    0x27307b0: mov    DWORD PTR [r14+0xc],eax
    0x27307b4: mov    eax,DWORD PTR [rbx+0x10]
    0x27307b7: mov    DWORD PTR [r14+0x10],eax
    0x27307bb: lea    rsi,[rbx+0x18]
    0x27307bf: lea    rdi,[r14+0x18]
    0x27307c3: call   1e57ce0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x27307c8: mov    al,BYTE PTR [rbx+0x38]
    0x27307cb: mov    BYTE PTR [r14+0x38],al
    0x27307cf: mov    eax,DWORD PTR [rbx+0x3c]
    0x27307d2: mov    DWORD PTR [r14+0x3c],eax
    0x27307d6: add    rbx,0x40
    0x27307da: lea    rdi,[r14+0x40]
    0x27307de: mov    rsi,rbx
    0x27307e1: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x27307e6: mov    rax,r14
    0x27307e9: add    rsp,0x8
    0x27307ed: pop    rbx
    0x27307ee: pop    r14
    0x27307f0: ret
    */
    xp2::unimplemented(0x2730790);
}

// XP2 pending 0x27334a0
Drought::~Drought() {
    /* XP2 assembly
    0x27334a0: push   rbx
    0x27334a1: mov    rbx,rdi
    0x27334a4: lea    rdi,[rbx+0x40]
    0x27334a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x27334ad: add    rbx,0x18
    0x27334b1: mov    rdi,rbx
    0x27334b4: pop    rbx
    0x27334b5: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x27334a0);
}

// XP2 pending 0x2975140
xp2::Type<"AutoVariableString"> Drought::toString() const {
    /* XP2 assembly
    0x2975140: push   rbp
    0x2975141: push   r15
    0x2975143: push   r14
    0x2975145: push   r13
    0x2975147: push   r12
    0x2975149: push   rbx
    0x297514a: push   rax
    0x297514b: mov    rbx,rsi
    0x297514e: mov    r14,rdi
    0x2975151: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2975156: mov    esi,0x100
    0x297515b: mov    rdi,r14
    0x297515e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2975163: mov    r15d,DWORD PTR [rbx]
    0x2975166: mov    r12d,DWORD PTR [rbx+0x4]
    0x297516a: movzx  r13d,BYTE PTR [rbx+0x38]
    0x297516f: mov    ebp,DWORD PTR [rbx+0x3c]
    0x2975172: add    rbx,0x40
    0x2975176: mov    rdi,rbx
    0x2975179: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x297517e: mov    QWORD PTR [rsp],rax
    0x2975182: lea    rsi,[rip+0x5c1f3a]        # 2f370c3 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x883>
    0x2975189: xor    eax,eax
    0x297518b: mov    rdi,r14
    0x297518e: mov    edx,r15d
    0x2975191: mov    ecx,r12d
    0x2975194: mov    r8d,r13d
    0x2975197: mov    r9d,ebp
    0x297519a: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x297519f: mov    rax,r14
    0x29751a2: add    rsp,0x8
    0x29751a6: pop    rbx
    0x29751a7: pop    r12
    0x29751a9: pop    r13
    0x29751ab: pop    r14
    0x29751ad: pop    r15
    0x29751af: pop    rbp
    0x29751b0: ret
    0x29751b1: mov    rbx,rax
    0x29751b4: mov    rdi,r14
    0x29751b7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29751bc: mov    rdi,rbx
    0x29751bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2975140);
}

} // namespace xp2::GameCore::Game::Climate
