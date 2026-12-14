#include "xp2/GameCore/Diplomacy/Session/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Session {

// XP2 pending 0x2916d70
Instance::~Instance() {
    /* XP2 assembly
    0x2916d70: push   rbp
    0x2916d71: push   r15
    0x2916d73: push   r14
    0x2916d75: push   r13
    0x2916d77: push   r12
    0x2916d79: push   rbx
    0x2916d7a: sub    rsp,0x18
    0x2916d7e: mov    r14,rdi
    0x2916d81: lea    r13,[r14+0x10]
    0x2916d85: lea    rdi,[rsp+0x8]
    0x2916d8a: mov    rsi,r13
    0x2916d8d: call   1f28cb0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::begin()@plt>
    0x2916d92: lea    r15,[rsp+0x10]
    0x2916d97: lea    rbx,[rsp+0x8]
    0x2916d9c: jmp    2916da8
    0x2916d9e: xchg   ax,ax
    0x2916da0: mov    rdi,rbx
    0x2916da3: call   1f2c020 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator++()@plt>
    0x2916da8: mov    rdi,r15
    0x2916dab: mov    rsi,r13
    0x2916dae: call   1f260d0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::end()@plt>
    0x2916db3: mov    rdi,rbx
    0x2916db6: mov    rsi,r15
    0x2916db9: call   1e9c130 <bool eastl::operator!=<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>(eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&, eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&)@plt>
    0x2916dbe: test   al,al
    0x2916dc0: je     2916dda
    0x2916dc2: mov    rdi,rbx
    0x2916dc5: call   1e0ee20 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator*() const@plt>
    0x2916dca: mov    rdi,QWORD PTR [rax]
    0x2916dcd: test   rdi,rdi
    0x2916dd0: je     2916da0
    0x2916dd2: mov    rax,QWORD PTR [rdi]
    0x2916dd5: call   QWORD PTR [rax+0x8]
    0x2916dd8: jmp    2916da0
    0x2916dda: lea    r15,[r14+0x28]
    0x2916dde: lea    rdi,[rsp+0x8]
    0x2916de3: mov    rsi,r15
    0x2916de6: call   1f28cb0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::begin()@plt>
    0x2916deb: lea    r12,[rsp+0x10]
    0x2916df0: lea    rbx,[rsp+0x8]
    0x2916df5: jmp    2916e08
    0x2916df7: nop    WORD PTR [rax+rax*1+0x0]
    0x2916e00: mov    rdi,rbx
    0x2916e03: call   1f2c020 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator++()@plt>
    0x2916e08: mov    rdi,r12
    0x2916e0b: mov    rsi,r15
    0x2916e0e: call   1f260d0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::end()@plt>
    0x2916e13: mov    rdi,rbx
    0x2916e16: mov    rsi,r12
    0x2916e19: call   1e9c130 <bool eastl::operator!=<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>(eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&, eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&)@plt>
    0x2916e1e: test   al,al
    0x2916e20: je     2916e3a
    0x2916e22: mov    rdi,rbx
    0x2916e25: call   1e0ee20 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator*() const@plt>
    0x2916e2a: mov    rdi,QWORD PTR [rax]
    0x2916e2d: test   rdi,rdi
    0x2916e30: je     2916e00
    0x2916e32: mov    rax,QWORD PTR [rdi]
    0x2916e35: call   QWORD PTR [rax+0x8]
    0x2916e38: jmp    2916e00
    0x2916e3a: lea    r12,[r14+0x40]
    0x2916e3e: lea    rdi,[rsp+0x8]
    0x2916e43: mov    rsi,r12
    0x2916e46: call   1f28cb0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::begin()@plt>
    0x2916e4b: lea    rbx,[rsp+0x10]
    0x2916e50: lea    rbp,[rsp+0x8]
    0x2916e55: jmp    2916e68
    0x2916e57: nop    WORD PTR [rax+rax*1+0x0]
    0x2916e60: mov    rdi,rbp
    0x2916e63: call   1f2c020 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator++()@plt>
    0x2916e68: mov    rdi,rbx
    0x2916e6b: mov    rsi,r12
    0x2916e6e: call   1f260d0 <eastl::list<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::end()@plt>
    0x2916e73: mov    rdi,rbp
    0x2916e76: mov    rsi,rbx
    0x2916e79: call   1e9c130 <bool eastl::operator!=<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>(eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&, eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&> const&)@plt>
    0x2916e7e: test   al,al
    0x2916e80: je     2916e9a
    0x2916e82: mov    rdi,rbp
    0x2916e85: call   1e0ee20 <eastl::ListIterator<GameCore::Diplomacy::Statement::Instance*, GameCore::Diplomacy::Statement::Instance**, GameCore::Diplomacy::Statement::Instance*&>::operator*() const@plt>
    0x2916e8a: mov    rdi,QWORD PTR [rax]
    0x2916e8d: test   rdi,rdi
    0x2916e90: je     2916e60
    0x2916e92: mov    rax,QWORD PTR [rdi]
    0x2916e95: call   QWORD PTR [rax+0x8]
    0x2916e98: jmp    2916e60
    0x2916e9a: mov    rdi,r12
    0x2916e9d: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916ea2: mov    rdi,r15
    0x2916ea5: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916eaa: mov    rdi,r13
    0x2916ead: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916eb2: add    rsp,0x18
    0x2916eb6: pop    rbx
    0x2916eb7: pop    r12
    0x2916eb9: pop    r13
    0x2916ebb: pop    r14
    0x2916ebd: pop    r15
    0x2916ebf: pop    rbp
    0x2916ec0: ret
    0x2916ec1: jmp    2916ecb
    0x2916ec3: jmp    2916ecb
    0x2916ec5: jmp    2916ecb
    0x2916ec7: jmp    2916ecb
    0x2916ec9: jmp    2916ecb
    0x2916ecb: mov    r15,rax
    0x2916ece: lea    rdi,[r14+0x40]
    0x2916ed2: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916ed7: add    r14,0x28
    0x2916edb: mov    rdi,r14
    0x2916ede: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916ee3: mov    rdi,r13
    0x2916ee6: call   1f397b0 <eastl::ListBase<GameCore::Diplomacy::Statement::Instance*, eastl::allocator>::~ListBase()@plt>
    0x2916eeb: mov    rdi,r15
    0x2916eee: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2916d70);
}

} // namespace xp2::GameCore::Diplomacy::Session
