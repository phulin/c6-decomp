#include "xp2/GameCore/Emergency/Instance.hpp"

namespace xp2::GameCore::Emergency {

// XP2 pending 0x21d5ab0
xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator"> Instance::begin() const {
    /* XP2 assembly
    0x21d5ab0: add    rdi,0x30
    0x21d5ab4: jmp    1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x21d5ab0);
}

// XP2 pending 0x21d5ac0
xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator"> Instance::end() const {
    /* XP2 assembly
    0x21d5ac0: add    rdi,0x30
    0x21d5ac4: jmp    1f1a920 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x21d5ac0);
}

// XP2 pending 0x272ecf0
bool Instance::GetStatus(unsigned int uIndex) const {
    /* XP2 assembly
    0x272ecf0: push   rbp
    0x272ecf1: push   rbx
    0x272ecf2: push   rax
    0x272ecf3: mov    ebp,esi
    0x272ecf5: mov    rbx,rdi
    0x272ecf8: add    rbx,0x60
    0x272ecfc: mov    rdi,rbx
    0x272ecff: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272ed04: cmp    eax,ebp
    0x272ed06: jbe    272ed1a
    0x272ed08: mov    esi,ebp
    0x272ed0a: mov    rdi,rbx
    0x272ed0d: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x272ed12: cmp    BYTE PTR [rax],0x0
    0x272ed15: setne  al
    0x272ed18: jmp    272ed1c
    0x272ed1a: xor    eax,eax
    0x272ed1c: add    rsp,0x8
    0x272ed20: pop    rbx
    0x272ed21: pop    rbp
    0x272ed22: ret
    */
    xp2::unimplemented(0x272ecf0);
}

// XP2 pending 0x2938ee0
Instance::~Instance() {
    /* XP2 assembly
    0x2938ee0: push   rbx
    0x2938ee1: mov    rbx,rdi
    0x2938ee4: lea    rdi,[rbx+0x98]
    0x2938eeb: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2938ef0: lea    rdi,[rbx+0x78]
    0x2938ef4: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2938ef9: lea    rdi,[rbx+0x60]
    0x2938efd: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2938f02: lea    rdi,[rbx+0x48]
    0x2938f06: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2938f0b: lea    rdi,[rbx+0x30]
    0x2938f0f: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2938f14: add    rbx,0x18
    0x2938f18: mov    rdi,rbx
    0x2938f1b: pop    rbx
    0x2938f1c: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2938ee0);
}

// XP2 pending 0x2939c50
GameCore::Emergency::Instance & Instance::operator=(const GameCore::Emergency::Instance &) {
    /* XP2 assembly
    0x2939c50: push   r14
    0x2939c52: push   rbx
    0x2939c53: push   rax
    0x2939c54: mov    rbx,rsi
    0x2939c57: mov    r14,rdi
    0x2939c5a: mov    al,BYTE PTR [rbx+0x12]
    0x2939c5d: mov    BYTE PTR [r14+0x12],al
    0x2939c61: movzx  eax,WORD PTR [rbx+0x10]
    0x2939c65: mov    WORD PTR [r14+0x10],ax
    0x2939c6a: movups xmm0,XMMWORD PTR [rbx]
    0x2939c6d: movups XMMWORD PTR [r14],xmm0
    0x2939c71: lea    rdi,[r14+0x18]
    0x2939c75: lea    rsi,[rbx+0x18]
    0x2939c79: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939c7e: lea    rdi,[r14+0x30]
    0x2939c82: lea    rsi,[rbx+0x30]
    0x2939c86: call   1e228d0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939c8b: lea    rdi,[r14+0x48]
    0x2939c8f: lea    rsi,[rbx+0x48]
    0x2939c93: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939c98: lea    rdi,[r14+0x60]
    0x2939c9c: lea    rsi,[rbx+0x60]
    0x2939ca0: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939ca5: lea    rdi,[r14+0x78]
    0x2939ca9: lea    rsi,[rbx+0x78]
    0x2939cad: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939cb2: mov    eax,DWORD PTR [rbx+0x90]
    0x2939cb8: mov    DWORD PTR [r14+0x90],eax
    0x2939cbf: lea    rdi,[r14+0x98]
    0x2939cc6: add    rbx,0x98
    0x2939ccd: mov    rsi,rbx
    0x2939cd0: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939cd5: mov    rax,r14
    0x2939cd8: add    rsp,0x8
    0x2939cdc: pop    rbx
    0x2939cdd: pop    r14
    0x2939cdf: ret
    */
    xp2::unimplemented(0x2939c50);
}

} // namespace xp2::GameCore::Emergency
