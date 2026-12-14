#include "xp2/GameCore/Exports/CityCommands.hpp"

namespace xp2::GameCore::Exports {

// XP2 pending 0x2c7b250
void CityCommands::operator delete(void * p) {
    /* XP2 assembly
    0x2c7b250: push   rax
    0x2c7b251: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7b256: pop    rax
    0x2c7b257: ret
    0x2c7b258: mov    rdi,rax
    0x2c7b25b: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2c7b250);
}

// XP2 pending 0x2c7b260
void* CityCommands::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7b260: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    xp2::unimplemented(0x2c7b260);
}

// XP2 pending 0x2c7b270
CityCommands::CityCommands() {
    /* XP2 assembly
    0x2c7b270: push   rbx
    0x2c7b271: mov    rbx,rdi
    0x2c7b274: call   1e36460 <GameCore::Interfaces::ICityCommands1::ICityCommands1()@plt>
    0x2c7b279: mov    rax,QWORD PTR [rip+0xe94e50]        # 3b100d0 <vtable for GameCore::Exports::CityCommands+0x24cf0>
    0x2c7b280: add    rax,0x10
    0x2c7b284: mov    QWORD PTR [rbx],rax
    0x2c7b287: mov    DWORD PTR [rbx+0x8],0x1
    0x2c7b28e: pop    rbx
    0x2c7b28f: ret
    */
    xp2::unimplemented(0x2c7b270);
}

// XP2 pending 0x2c7b290
CityCommands::~CityCommands() {
    /* XP2 assembly
    0x2c7b290: ret
    */
    xp2::unimplemented(0x2c7b290);
}

// XP2 pending 0x2c7b2a0
void * CityCommands::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7b2a0: push   r15
    0x2c7b2a2: push   r14
    0x2c7b2a4: push   rbx
    0x2c7b2a5: mov    r15,rdx
    0x2c7b2a8: mov    rbx,rsi
    0x2c7b2ab: mov    r14,rdi
    0x2c7b2ae: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7b2b3: mov    rcx,rdx
    0x2c7b2b6: mov    rdi,rbx
    0x2c7b2b9: mov    rsi,r15
    0x2c7b2bc: mov    rdx,rax
    0x2c7b2bf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7b2c4: test   al,al
    0x2c7b2c6: jne    2c7b2e2
    0x2c7b2c8: call   1f2aa90 <GameCore::Interfaces::ICityCommands1::GetInterfaceId()@plt>
    0x2c7b2cd: mov    rcx,rdx
    0x2c7b2d0: mov    rdi,rbx
    0x2c7b2d3: mov    rsi,r15
    0x2c7b2d6: mov    rdx,rax
    0x2c7b2d9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7b2de: test   al,al
    0x2c7b2e0: je     2c7b2ec
    0x2c7b2e2: mov    rdi,r14
    0x2c7b2e5: call   1f710c0 <GameCore::Exports::CityCommands::IncrementReference()@plt>
    0x2c7b2ea: jmp    2c7b2ef
    0x2c7b2ec: xor    r14d,r14d
    0x2c7b2ef: mov    rax,r14
    0x2c7b2f2: pop    rbx
    0x2c7b2f3: pop    r14
    0x2c7b2f5: pop    r15
    0x2c7b2f7: ret
    */
    xp2::unimplemented(0x2c7b2a0);
}

// XP2 pending 0x2c7b300
void CityCommands::Destroy() {
    /* XP2 assembly
    0x2c7b300: jmp    1f67670 <GameCore::Exports::CityCommands::DecrementReference()@plt>
    */
    xp2::unimplemented(0x2c7b300);
}

// XP2 pending 0x2c7b590
unsigned int CityCommands::IncrementReference() {
    /* XP2 assembly
    0x2c7b590: mov    eax,DWORD PTR [rdi+0x8]
    0x2c7b593: add    eax,0x1
    0x2c7b596: mov    DWORD PTR [rdi+0x8],eax
    0x2c7b599: ret
    */
    xp2::unimplemented(0x2c7b590);
}

// XP2 pending 0x2c7b5a0
unsigned int CityCommands::DecrementReference() {
    /* XP2 assembly
    0x2c7b5a0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c7b5a3: cmp    eax,0x1
    0x2c7b5a6: jne    2c7b5b5
    0x2c7b5a8: push   rax
    0x2c7b5a9: call   1f86bc0 <GameCore::Exports::CityCommands::operator delete(void*)@plt>
    0x2c7b5ae: xor    eax,eax
    0x2c7b5b0: add    rsp,0x8
    0x2c7b5b4: ret
    0x2c7b5b5: add    eax,0xffffffff
    0x2c7b5b8: mov    DWORD PTR [rdi+0x8],eax
    0x2c7b5bb: ret
    */
    xp2::unimplemented(0x2c7b5a0);
}

} // namespace xp2::GameCore::Exports
