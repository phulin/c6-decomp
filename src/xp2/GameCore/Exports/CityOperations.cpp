#include "xp2/GameCore/Exports/CityOperations.hpp"

namespace xp2::GameCore::Exports {

// XP2 pending 0x2c7be60
void CityOperations::operator delete(void * p) {
    /* XP2 assembly
    0x2c7be60: push   rax
    0x2c7be61: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7be66: pop    rax
    0x2c7be67: ret
    0x2c7be68: mov    rdi,rax
    0x2c7be6b: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2c7be60);
}

// XP2 pending 0x2c7be70
void* CityOperations::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7be70: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    xp2::unimplemented(0x2c7be70);
}

// XP2 pending 0x2c7be80
CityOperations::CityOperations() {
    /* XP2 assembly
    0x2c7be80: push   rbx
    0x2c7be81: mov    rbx,rdi
    0x2c7be84: call   1f61120 <GameCore::Interfaces::ICityOperations1::ICityOperations1()@plt>
    0x2c7be89: mov    rax,QWORD PTR [rip+0xe9c730]        # 3b185c0 <vtable for GameCore::Exports::CityOperations+0x2ce60>
    0x2c7be90: add    rax,0x10
    0x2c7be94: mov    QWORD PTR [rbx],rax
    0x2c7be97: mov    DWORD PTR [rbx+0x8],0x1
    0x2c7be9e: pop    rbx
    0x2c7be9f: ret
    */
    xp2::unimplemented(0x2c7be80);
}

// XP2 pending 0x2c7bea0
CityOperations::~CityOperations() {
    /* XP2 assembly
    0x2c7bea0: ret
    */
    xp2::unimplemented(0x2c7bea0);
}

// XP2 pending 0x2c7beb0
void * CityOperations::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7beb0: push   r15
    0x2c7beb2: push   r14
    0x2c7beb4: push   rbx
    0x2c7beb5: mov    r15,rdx
    0x2c7beb8: mov    rbx,rsi
    0x2c7bebb: mov    r14,rdi
    0x2c7bebe: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7bec3: mov    rcx,rdx
    0x2c7bec6: mov    rdi,rbx
    0x2c7bec9: mov    rsi,r15
    0x2c7becc: mov    rdx,rax
    0x2c7becf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7bed4: test   al,al
    0x2c7bed6: jne    2c7bef2
    0x2c7bed8: call   1fa3400 <GameCore::Interfaces::ICityOperations1::GetInterfaceId()@plt>
    0x2c7bedd: mov    rcx,rdx
    0x2c7bee0: mov    rdi,rbx
    0x2c7bee3: mov    rsi,r15
    0x2c7bee6: mov    rdx,rax
    0x2c7bee9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7beee: test   al,al
    0x2c7bef0: je     2c7befc
    0x2c7bef2: mov    rdi,r14
    0x2c7bef5: call   1f73fd0 <GameCore::Exports::CityOperations::IncrementReference()@plt>
    0x2c7befa: jmp    2c7beff
    0x2c7befc: xor    r14d,r14d
    0x2c7beff: mov    rax,r14
    0x2c7bf02: pop    rbx
    0x2c7bf03: pop    r14
    0x2c7bf05: pop    r15
    0x2c7bf07: ret
    */
    xp2::unimplemented(0x2c7beb0);
}

// XP2 pending 0x2c7bf10
void CityOperations::Destroy() {
    /* XP2 assembly
    0x2c7bf10: jmp    1f6c120 <GameCore::Exports::CityOperations::DecrementReference()@plt>
    */
    xp2::unimplemented(0x2c7bf10);
}

// XP2 pending 0x2c7c140
unsigned int CityOperations::IncrementReference() {
    /* XP2 assembly
    0x2c7c140: mov    eax,DWORD PTR [rdi+0x8]
    0x2c7c143: add    eax,0x1
    0x2c7c146: mov    DWORD PTR [rdi+0x8],eax
    0x2c7c149: ret
    */
    xp2::unimplemented(0x2c7c140);
}

// XP2 pending 0x2c7c150
unsigned int CityOperations::DecrementReference() {
    /* XP2 assembly
    0x2c7c150: mov    eax,DWORD PTR [rdi+0x8]
    0x2c7c153: cmp    eax,0x1
    0x2c7c156: jne    2c7c165
    0x2c7c158: push   rax
    0x2c7c159: call   1f27950 <GameCore::Exports::CityOperations::operator delete(void*)@plt>
    0x2c7c15e: xor    eax,eax
    0x2c7c160: add    rsp,0x8
    0x2c7c164: ret
    0x2c7c165: add    eax,0xffffffff
    0x2c7c168: mov    DWORD PTR [rdi+0x8],eax
    0x2c7c16b: ret
    */
    xp2::unimplemented(0x2c7c150);
}

} // namespace xp2::GameCore::Exports
