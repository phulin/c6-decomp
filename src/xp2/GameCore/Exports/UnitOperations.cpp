#include "xp2/GameCore/Exports/UnitOperations.hpp"

namespace xp2::GameCore::Exports {

// XP2 pending 0x2c94280
void UnitOperations::operator delete(void * p) {
    /* XP2 assembly
    0x2c94280: push   rax
    0x2c94281: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c94286: pop    rax
    0x2c94287: ret
    0x2c94288: mov    rdi,rax
    0x2c9428b: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2c94280);
}

// XP2 pending 0x2c94290
void* UnitOperations::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c94290: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    xp2::unimplemented(0x2c94290);
}

// XP2 pending 0x2c942a0
UnitOperations::UnitOperations() {
    /* XP2 assembly
    0x2c942a0: push   rbx
    0x2c942a1: mov    rbx,rdi
    0x2c942a4: call   1eba2a0 <GameCore::Interfaces::IUnitOperations1::IUnitOperations1()@plt>
    0x2c942a9: mov    rax,QWORD PTR [rip+0xe7c8f0]        # 3b10ba0 <vtable for GameCore::Exports::UnitOperations+0x1ff30>
    0x2c942b0: add    rax,0x10
    0x2c942b4: mov    QWORD PTR [rbx],rax
    0x2c942b7: mov    DWORD PTR [rbx+0x8],0x1
    0x2c942be: pop    rbx
    0x2c942bf: ret
    */
    xp2::unimplemented(0x2c942a0);
}

// XP2 pending 0x2c942c0
UnitOperations::~UnitOperations() {
    /* XP2 assembly
    0x2c942c0: ret
    */
    xp2::unimplemented(0x2c942c0);
}

// XP2 pending 0x2c942d0
void * UnitOperations::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c942d0: push   r15
    0x2c942d2: push   r14
    0x2c942d4: push   rbx
    0x2c942d5: mov    r15,rdx
    0x2c942d8: mov    rbx,rsi
    0x2c942db: mov    r14,rdi
    0x2c942de: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c942e3: mov    rcx,rdx
    0x2c942e6: mov    rdi,rbx
    0x2c942e9: mov    rsi,r15
    0x2c942ec: mov    rdx,rax
    0x2c942ef: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c942f4: test   al,al
    0x2c942f6: jne    2c94312
    0x2c942f8: call   1f825b0 <GameCore::Interfaces::IUnitOperations1::GetInterfaceId()@plt>
    0x2c942fd: mov    rcx,rdx
    0x2c94300: mov    rdi,rbx
    0x2c94303: mov    rsi,r15
    0x2c94306: mov    rdx,rax
    0x2c94309: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c9430e: test   al,al
    0x2c94310: je     2c9431c
    0x2c94312: mov    rdi,r14
    0x2c94315: call   1f91a70 <GameCore::Exports::UnitOperations::IncrementReference()@plt>
    0x2c9431a: jmp    2c9431f
    0x2c9431c: xor    r14d,r14d
    0x2c9431f: mov    rax,r14
    0x2c94322: pop    rbx
    0x2c94323: pop    r14
    0x2c94325: pop    r15
    0x2c94327: ret
    */
    xp2::unimplemented(0x2c942d0);
}

// XP2 pending 0x2c94330
void UnitOperations::Destroy() {
    /* XP2 assembly
    0x2c94330: jmp    1e2b750 <GameCore::Exports::UnitOperations::DecrementReference()@plt>
    */
    xp2::unimplemented(0x2c94330);
}

// XP2 pending 0x2c943a0
unsigned int UnitOperations::IncrementReference() {
    /* XP2 assembly
    0x2c943a0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c943a3: add    eax,0x1
    0x2c943a6: mov    DWORD PTR [rdi+0x8],eax
    0x2c943a9: ret
    */
    xp2::unimplemented(0x2c943a0);
}

// XP2 pending 0x2c943b0
unsigned int UnitOperations::DecrementReference() {
    /* XP2 assembly
    0x2c943b0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c943b3: cmp    eax,0x1
    0x2c943b6: jne    2c943c5
    0x2c943b8: push   rax
    0x2c943b9: call   1e79120 <GameCore::Exports::UnitOperations::operator delete(void*)@plt>
    0x2c943be: xor    eax,eax
    0x2c943c0: add    rsp,0x8
    0x2c943c4: ret
    0x2c943c5: add    eax,0xffffffff
    0x2c943c8: mov    DWORD PTR [rdi+0x8],eax
    0x2c943cb: ret
    */
    xp2::unimplemented(0x2c943b0);
}

} // namespace xp2::GameCore::Exports
