#include "xp2/GameCore/Game/HistoricalEvent.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2a137c0
HistoricalEvent::~HistoricalEvent() {
    /* XP2 assembly
    0x2a137c0: add    rdi,0x38
    0x2a137c4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x2a137c0);
}

// XP2 pending 0x2a13f20
GameCore::Game::HistoricalEvent & HistoricalEvent::operator=(const GameCore::Game::HistoricalEvent &) {
    /* XP2 assembly
    0x2a13f20: push   r14
    0x2a13f22: push   rbx
    0x2a13f23: push   rax
    0x2a13f24: mov    r14,rsi
    0x2a13f27: mov    rbx,rdi
    0x2a13f2a: mov    eax,DWORD PTR [r14+0x30]
    0x2a13f2e: mov    DWORD PTR [rbx+0x30],eax
    0x2a13f31: movups xmm0,XMMWORD PTR [r14]
    0x2a13f35: movups xmm1,XMMWORD PTR [r14+0x10]
    0x2a13f3a: movups xmm2,XMMWORD PTR [r14+0x20]
    0x2a13f3f: movups XMMWORD PTR [rbx+0x20],xmm2
    0x2a13f43: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2a13f47: movups XMMWORD PTR [rbx],xmm0
    0x2a13f4a: lea    rdi,[rbx+0x38]
    0x2a13f4e: lea    rsi,[r14+0x38]
    0x2a13f52: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a13f57: mov    al,BYTE PTR [r14+0x40]
    0x2a13f5b: mov    BYTE PTR [rbx+0x40],al
    0x2a13f5e: mov    rax,rbx
    0x2a13f61: add    rsp,0x8
    0x2a13f65: pop    rbx
    0x2a13f66: pop    r14
    0x2a13f68: ret
    */
    xp2::unimplemented(0x2a13f20);
}

// XP2 pending 0x2a14520
GameCore::Game::HistoricalEvent & HistoricalEvent::operator=(GameCore::Game::HistoricalEvent &&) {
    /* XP2 assembly
    0x2a14520: push   r14
    0x2a14522: push   rbx
    0x2a14523: push   rax
    0x2a14524: mov    r14,rsi
    0x2a14527: mov    rbx,rdi
    0x2a1452a: mov    eax,DWORD PTR [r14+0x30]
    0x2a1452e: mov    DWORD PTR [rbx+0x30],eax
    0x2a14531: movups xmm0,XMMWORD PTR [r14]
    0x2a14535: movups xmm1,XMMWORD PTR [r14+0x10]
    0x2a1453a: movups xmm2,XMMWORD PTR [r14+0x20]
    0x2a1453f: movups XMMWORD PTR [rbx+0x20],xmm2
    0x2a14543: movups XMMWORD PTR [rbx+0x10],xmm1
    0x2a14547: movups XMMWORD PTR [rbx],xmm0
    0x2a1454a: lea    rdi,[rbx+0x38]
    0x2a1454e: lea    rsi,[r14+0x38]
    0x2a14552: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a14557: mov    al,BYTE PTR [r14+0x40]
    0x2a1455b: mov    BYTE PTR [rbx+0x40],al
    0x2a1455e: mov    rax,rbx
    0x2a14561: add    rsp,0x8
    0x2a14565: pop    rbx
    0x2a14566: pop    r14
    0x2a14568: ret
    */
    xp2::unimplemented(0x2a14520);
}

} // namespace xp2::GameCore::Game
