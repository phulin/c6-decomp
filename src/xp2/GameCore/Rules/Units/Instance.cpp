#include "xp2/GameCore/Rules/Units/Instance.hpp"

namespace xp2::GameCore::Rules::Units {

// XP2 pending 0x2bf3fb0
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bf3fb0: mov    al,0x1
    0x2bf3fb2: cmp    esi,0xe11b4906
    0x2bf3fb8: je     2bf3fbe
    0x2bf3fba: test   esi,esi
    0x2bf3fbc: jne    2bf3fbf
    0x2bf3fbe: ret
    0x2bf3fbf: xor    eax,eax
    0x2bf3fc1: ret
    */
    xp2::unimplemented(0x2bf3fb0);
}

// XP2 pending 0x2bf3fd0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bf3fd0: cmp    esi,0xe11b4906
    0x2bf3fd6: sete   al
    0x2bf3fd9: ret
    */
    xp2::unimplemented(0x2bf3fd0);
}

// XP2 pending 0x2bf3fe0
Instance::Instance() {
    /* XP2 assembly
    0x2bf3fe0: push   rbx
    0x2bf3fe1: mov    rbx,rdi
    0x2bf3fe4: call   1e76b20 <GameCore::Rules::Units::Shared::Instance::Instance()@plt>
    0x2bf3fe9: mov    rdi,rbx
    0x2bf3fec: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bf3ff1: mov    rax,QWORD PTR [rip+0xf1a350]        # 3b0e348 <vtable for GameCore::Rules::Units::Instance+0x2a3a8>
    0x2bf3ff8: add    rax,0x10
    0x2bf3ffc: mov    QWORD PTR [rbx],rax
    0x2bf3fff: mov    DWORD PTR [rbx+0x8],0x0
    0x2bf4006: pop    rbx
    0x2bf4007: ret
    */
    xp2::unimplemented(0x2bf3fe0);
}

// XP2 pending 0x2bf4010
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bf4010: lea    rax,[rdi+0x8]
    0x2bf4014: mov    rdi,rsi
    0x2bf4017: mov    rsi,rax
    0x2bf401a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2bf4010);
}

// XP2 pending 0x2bf4020
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bf4020: ret
    */
    xp2::unimplemented(0x2bf4020);
}

// XP2 pending 0x2bf4040
void Instance::InitializePostLoad() {
    /* XP2 assembly
    0x2bf4040: ret
    */
    xp2::unimplemented(0x2bf4040);
}

// XP2 pending 0x2bf4050
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2bf4050: mov    rdi,QWORD PTR [rip+0x1012779]        # 3c067d0 <GameCore::Rules::Units::ms_pkInstance>
    0x2bf4057: test   rdi,rdi
    0x2bf405a: je     2bf4067
    0x2bf405c: push   rax
    0x2bf405d: mov    rax,QWORD PTR [rdi]
    0x2bf4060: call   QWORD PTR [rax+0x8]
    0x2bf4063: add    rsp,0x8
    0x2bf4067: mov    QWORD PTR [rip+0x101275e],0x0        # 3c067d0 <GameCore::Rules::Units::ms_pkInstance>
    0x2bf4072: ret
    */
    xp2::unimplemented(0x2bf4050);
}

// XP2 pending 0x2bf56c0
Instance::~Instance() {
    /* XP2 assembly
    0x2bf56c0: push   rbx
    0x2bf56c1: mov    rbx,rdi
    0x2bf56c4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf56c9: mov    rdi,rbx
    0x2bf56cc: pop    rbx
    0x2bf56cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2bf56c0);
}

// XP2 pending 0x2bf56e0
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2bf56e0: mov    eax,0xe11b4906
    0x2bf56e5: ret
    */
    xp2::unimplemented(0x2bf56e0);
}

} // namespace xp2::GameCore::Rules::Units
