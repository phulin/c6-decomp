#include "xp2/GameCore/Exports/UnitCommands.hpp"

namespace xp2::GameCore::Exports {

// XP2 pending 0x2c93de0
void UnitCommands::operator delete(void * p) {
    /* XP2 assembly
    0x2c93de0: push   rax
    0x2c93de1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c93de6: pop    rax
    0x2c93de7: ret
    0x2c93de8: mov    rdi,rax
    0x2c93deb: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2c93de0);
}

// XP2 pending 0x2c93df0
void* UnitCommands::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c93df0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    xp2::unimplemented(0x2c93df0);
}

// XP2 pending 0x2c93e00
UnitCommands::UnitCommands() {
    /* XP2 assembly
    0x2c93e00: push   rbx
    0x2c93e01: mov    rbx,rdi
    0x2c93e04: call   1e3d250 <GameCore::Interfaces::IUnitCommands1::IUnitCommands1()@plt>
    0x2c93e09: mov    rax,QWORD PTR [rip+0xe831f0]        # 3b17000 <vtable for GameCore::Exports::UnitCommands+0x265a0>
    0x2c93e10: add    rax,0x10
    0x2c93e14: mov    QWORD PTR [rbx],rax
    0x2c93e17: mov    DWORD PTR [rbx+0x8],0x1
    0x2c93e1e: pop    rbx
    0x2c93e1f: ret
    */
    xp2::unimplemented(0x2c93e00);
}

// XP2 pending 0x2c93e20
UnitCommands::~UnitCommands() {
    /* XP2 assembly
    0x2c93e20: ret
    */
    xp2::unimplemented(0x2c93e20);
}

// XP2 pending 0x2c93e30
void * UnitCommands::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c93e30: push   r15
    0x2c93e32: push   r14
    0x2c93e34: push   rbx
    0x2c93e35: mov    r15,rdx
    0x2c93e38: mov    rbx,rsi
    0x2c93e3b: mov    r14,rdi
    0x2c93e3e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c93e43: mov    rcx,rdx
    0x2c93e46: mov    rdi,rbx
    0x2c93e49: mov    rsi,r15
    0x2c93e4c: mov    rdx,rax
    0x2c93e4f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c93e54: test   al,al
    0x2c93e56: jne    2c93e72
    0x2c93e58: call   1f0a1a0 <GameCore::Interfaces::IUnitCommands1::GetInterfaceId()@plt>
    0x2c93e5d: mov    rcx,rdx
    0x2c93e60: mov    rdi,rbx
    0x2c93e63: mov    rsi,r15
    0x2c93e66: mov    rdx,rax
    0x2c93e69: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c93e6e: test   al,al
    0x2c93e70: je     2c93e7c
    0x2c93e72: mov    rdi,r14
    0x2c93e75: call   1ee91e0 <GameCore::Exports::UnitCommands::IncrementReference()@plt>
    0x2c93e7a: jmp    2c93e7f
    0x2c93e7c: xor    r14d,r14d
    0x2c93e7f: mov    rax,r14
    0x2c93e82: pop    rbx
    0x2c93e83: pop    r14
    0x2c93e85: pop    r15
    0x2c93e87: ret
    */
    xp2::unimplemented(0x2c93e30);
}

// XP2 pending 0x2c93e90
void UnitCommands::Destroy() {
    /* XP2 assembly
    0x2c93e90: jmp    1eb2570 <GameCore::Exports::UnitCommands::DecrementReference()@plt>
    */
    xp2::unimplemented(0x2c93e90);
}

// XP2 pending 0x2c93f10
unsigned int UnitCommands::IncrementReference() {
    /* XP2 assembly
    0x2c93f10: mov    eax,DWORD PTR [rdi+0x8]
    0x2c93f13: add    eax,0x1
    0x2c93f16: mov    DWORD PTR [rdi+0x8],eax
    0x2c93f19: ret
    */
    xp2::unimplemented(0x2c93f10);
}

// XP2 pending 0x2c93f20
unsigned int UnitCommands::DecrementReference() {
    /* XP2 assembly
    0x2c93f20: mov    eax,DWORD PTR [rdi+0x8]
    0x2c93f23: cmp    eax,0x1
    0x2c93f26: jne    2c93f35
    0x2c93f28: push   rax
    0x2c93f29: call   1eebc00 <GameCore::Exports::UnitCommands::operator delete(void*)@plt>
    0x2c93f2e: xor    eax,eax
    0x2c93f30: add    rsp,0x8
    0x2c93f34: ret
    0x2c93f35: add    eax,0xffffffff
    0x2c93f38: mov    DWORD PTR [rdi+0x8],eax
    0x2c93f3b: ret
    */
    xp2::unimplemented(0x2c93f20);
}

} // namespace xp2::GameCore::Exports
