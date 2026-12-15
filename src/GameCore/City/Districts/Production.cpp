#include "GameCore/City/Districts/Production.hpp"
#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::City {

// XP2 pending 0x2884c70
void Districts::Construct() {
    /* XP2 assembly
    0x2884c70: push   r14
    0x2884c72: push   rbx
    0x2884c73: push   rax
    0x2884c74: mov    rbx,rdi
    0x2884c77: xor    esi,esi
    0x2884c79: call   1ed0e80 <GameCore::ParentPtr<GameCore::City::Instance>::ParentPtr(GameCore::City::Instance*)@plt>
    0x2884c7e: lea    rdi,[rbx+0x8]
    0x2884c82: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2884c87: add    rsp,0x8
    0x2884c8b: pop    rbx
    0x2884c8c: pop    r14
    0x2884c8e: ret
    0x2884c8f: mov    r14,rax
    0x2884c92: mov    rdi,rbx
    0x2884c95: call   1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2884c9a: mov    rdi,r14
    0x2884c9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2884c70);
}

// XP2 pending 0x2884cb0
void Districts::Destruct() {
    /* XP2 assembly
    0x2884cb0: push   r14
    0x2884cb2: push   rbx
    0x2884cb3: push   rax
    0x2884cb4: mov    rbx,rdi
    0x2884cb7: call   1fa37e0 <GameCore::City::Districts::DestroyAll()@plt>
    0x2884cbc: lea    rdi,[rbx+0x8]
    0x2884cc0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2884cc5: mov    rdi,rbx
    0x2884cc8: add    rsp,0x8
    0x2884ccc: pop    rbx
    0x2884ccd: pop    r14
    0x2884ccf: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2884cd4: mov    r14,rax
    0x2884cd7: lea    rdi,[rbx+0x8]
    0x2884cdb: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2884ce0: mov    rdi,rbx
    0x2884ce3: call   1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2884ce8: mov    rdi,r14
    0x2884ceb: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x2884cb0);
}

// XP2 pending 0x2885490
AutoVariableString Districts::toString() const {
    /* XP2 assembly
    0x2885490: push   r14
    0x2885492: push   rbx
    0x2885493: push   rax
    0x2885494: mov    rbx,rsi
    0x2885497: mov    r14,rdi
    0x288549a: lea    rsi,[rip+0x69d06b]        # 2f2250c <typeinfo name for GameCore::City::Districts::GetMatchOccupiedByEnemy() const::$_2+0x3c>
    0x28854a1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x28854a6: add    rbx,0x8
    0x28854aa: mov    rdi,r14
    0x28854ad: mov    rsi,rbx
    0x28854b0: call   1dfff20 <AutoVariableString& operator<< <unsigned int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28854b5: mov    rax,r14
    0x28854b8: add    rsp,0x8
    0x28854bc: pop    rbx
    0x28854bd: pop    r14
    0x28854bf: ret
    0x28854c0: mov    rbx,rax
    0x28854c3: mov    rdi,r14
    0x28854c6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28854cb: mov    rdi,rbx
    0x28854ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2885490);
}

// XP2 pending 0x28b0180
GameCore::City::Districts & Districts::Assign(GameCore::City::Districts && other) {
    /* XP2 assembly
    0x28b0180: push   r14
    0x28b0182: push   rbx
    0x28b0183: push   rax
    0x28b0184: mov    r14,rsi
    0x28b0187: mov    rbx,rdi
    0x28b018a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28b018f: lea    rdi,[rbx+0x8]
    0x28b0193: lea    rsi,[r14+0x8]
    0x28b0197: call   1e97d60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x28b019c: mov    eax,DWORD PTR [r14+0x20]
    0x28b01a0: mov    DWORD PTR [rbx+0x20],eax
    0x28b01a3: mov    rax,rbx
    0x28b01a6: add    rsp,0x8
    0x28b01aa: pop    rbx
    0x28b01ab: pop    r14
    0x28b01ad: ret
    */
    ::xp2::unimplemented(0x28b0180);
}

} // namespace GameCore::City
