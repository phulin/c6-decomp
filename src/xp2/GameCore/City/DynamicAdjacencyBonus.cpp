#include "xp2/GameCore/City/DynamicAdjacencyBonus.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x289c9e0
DynamicAdjacencyBonus::DynamicAdjacencyBonus() {
    /* XP2 assembly
    0x289c9e0: add    rdi,0x28
    0x289c9e4: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    xp2::unimplemented(0x289c9e0);
}

// XP2 pending 0x289ca20
DynamicAdjacencyBonus::~DynamicAdjacencyBonus() {
    /* XP2 assembly
    0x289ca20: add    rdi,0x28
    0x289ca24: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x289ca20);
}

// XP2 pending 0x289ccd0
xp2::Type<"AutoVariableString"> DynamicAdjacencyBonus::toString() const {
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
    xp2::unimplemented(0x289ccd0);
}

// XP2 pending 0x28a9560
DynamicAdjacencyBonus::DynamicAdjacencyBonus(GameCore::City::DynamicAdjacencyBonus &&) {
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
    xp2::unimplemented(0x28a9560);
}

// XP2 pending 0x28a96d0
GameCore::City::DynamicAdjacencyBonus & DynamicAdjacencyBonus::operator=(GameCore::City::DynamicAdjacencyBonus &&) {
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
    xp2::unimplemented(0x28a96d0);
}

// XP2 pending 0x28b8f90
DynamicAdjacencyBonus::DynamicAdjacencyBonus(const GameCore::City::DynamicAdjacencyBonus &) {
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
    xp2::unimplemented(0x28b8f90);
}

// XP2 pending 0x28b90e0
GameCore::City::DynamicAdjacencyBonus & DynamicAdjacencyBonus::operator=(const GameCore::City::DynamicAdjacencyBonus &) {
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
    xp2::unimplemented(0x28b90e0);
}

} // namespace xp2::GameCore::City
