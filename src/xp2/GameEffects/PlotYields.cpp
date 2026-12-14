#include "xp2/GameEffects/PlotYields.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x23f1810
PlotYields::~PlotYields() {
    /* XP2 assembly
    0x23f1810: push   rbx
    0x23f1811: mov    rbx,rdi
    0x23f1814: lea    rdi,[rbx+0x40]
    0x23f1818: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23f181d: lea    rdi,[rbx+0x28]
    0x23f1821: call   1f1ba40 <std::__1::__vector_base<unsigned int, GameEffects::Memory::Allocator<unsigned int> >::~__vector_base()@plt>
    0x23f1826: add    rbx,0x10
    0x23f182a: mov    rdi,rbx
    0x23f182d: pop    rbx
    0x23f182e: jmp    1e5f820 <GameCore::Message::SignalBase::ProtoSignal<void (std::__1::shared_ptr<GameEffects::IModifierObject>&), GameCore::Message::SignalBase::CollectorDefault<void> >::~ProtoSignal()@plt>
    */
    xp2::unimplemented(0x23f1810);
}

// XP2 pending 0x23f1b40
GameEffects::ModifierReferenceList PlotYields::GetModifiers(xp2::Type<"GameEffects::PlotYields::Handle"> handle) {
    /* XP2 assembly
    0x23f1b40: push   r14
    0x23f1b42: push   rbx
    0x23f1b43: sub    rsp,0x28
    0x23f1b47: mov    rbx,rsi
    0x23f1b4a: mov    r14,rdi
    0x23f1b4d: mov    DWORD PTR [rsp+0xc],edx
    0x23f1b51: mov    rdi,QWORD PTR [rbx+0x28]
    0x23f1b55: mov    rsi,QWORD PTR [rbx+0x30]
    0x23f1b59: lea    rdx,[rsp+0xc]
    0x23f1b5e: lea    rcx,[rsp+0x10]
    0x23f1b63: call   1e987c0 <std::__1::pair<std::__1::__wrap_iter<unsigned int*>, std::__1::__wrap_iter<unsigned int*> > std::__1::__equal_range<std::__1::__less<unsigned int, unsigned int>&, std::__1::__wrap_iter<unsigned int*>, unsigned int>(std::__1::__wrap_iter<unsigned int*>, std::__1::__wrap_iter<unsigned int*>, unsigned int const&, std::__1::__less<unsigned int, unsigned int>&)@plt>
    0x23f1b68: cmp    rax,rdx
    0x23f1b6b: je     23f1b99
    0x23f1b6d: mov    ecx,DWORD PTR [rax]
    0x23f1b6f: cmp    ecx,DWORD PTR [rsp+0xc]
    0x23f1b73: jne    23f1b99
    0x23f1b75: sub    rax,QWORD PTR [rbx+0x28]
    0x23f1b79: mov    rdi,QWORD PTR [rbx]
    0x23f1b7c: mov    rcx,QWORD PTR [rbx+0x40]
    0x23f1b80: lea    rbx,[rcx+rax*4]
    0x23f1b84: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x23f1b89: mov    rdi,r14
    0x23f1b8c: mov    rsi,rax
    0x23f1b8f: mov    rdx,rbx
    0x23f1b92: call   1f1c4a0 <GameEffects::ModifierSystem::GetModifiersAffecting(std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x23f1b97: jmp    23f1c07
    0x23f1b99: lea    rbx,[rsp+0x20]
    0x23f1b9e: xorps  xmm0,xmm0
    0x23f1ba1: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23f1ba6: mov    QWORD PTR [rsp+0x20],0x0
    0x23f1baf: mov    rdi,rbx
    0x23f1bb2: call   1eb6290 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> >::Allocator()@plt>
    0x23f1bb7: lea    rdi,[r14+0x10]
    0x23f1bbb: xorps  xmm0,xmm0
    0x23f1bbe: movups XMMWORD PTR [r14],xmm0
    0x23f1bc2: mov    QWORD PTR [r14+0x10],0x0
    0x23f1bca: mov    rsi,rbx
    0x23f1bcd: call   1fadc70 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> >::Allocator(GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > const&)@plt>
    0x23f1bd2: mov    rax,QWORD PTR [rsp+0x10]
    0x23f1bd7: mov    QWORD PTR [r14],rax
    0x23f1bda: mov    rax,QWORD PTR [rsp+0x18]
    0x23f1bdf: mov    QWORD PTR [r14+0x8],rax
    0x23f1be3: mov    rax,QWORD PTR [rsp+0x20]
    0x23f1be8: mov    QWORD PTR [r14+0x10],rax
    0x23f1bec: xorps  xmm0,xmm0
    0x23f1bef: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23f1bf4: mov    QWORD PTR [rsp+0x20],0x0
    0x23f1bfd: lea    rdi,[rsp+0x10]
    0x23f1c02: call   1f540c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifier>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > >::~__vector_base()@plt>
    0x23f1c07: mov    rax,r14
    0x23f1c0a: add    rsp,0x28
    0x23f1c0e: pop    rbx
    0x23f1c0f: pop    r14
    0x23f1c11: ret
    */
    xp2::unimplemented(0x23f1b40);
}

} // namespace xp2::GameEffects
