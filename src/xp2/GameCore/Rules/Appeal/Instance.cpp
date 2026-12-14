#include "xp2/GameCore/Rules/Appeal/Instance.hpp"

namespace xp2::GameCore::Rules::Appeal {

// XP2 pending 0x2bd34f0
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bd34f0: mov    al,0x1
    0x2bd34f2: cmp    esi,0x997e7b28
    0x2bd34f8: je     2bd34fe
    0x2bd34fa: test   esi,esi
    0x2bd34fc: jne    2bd34ff
    0x2bd34fe: ret
    0x2bd34ff: xor    eax,eax
    0x2bd3501: ret
    */
    xp2::unimplemented(0x2bd34f0);
}

// XP2 pending 0x2bd3510
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bd3510: cmp    esi,0x997e7b28
    0x2bd3516: sete   al
    0x2bd3519: ret
    */
    xp2::unimplemented(0x2bd3510);
}

// XP2 pending 0x2bd3520
Instance::Instance() {
    /* XP2 assembly
    0x2bd3520: push   rbx
    0x2bd3521: mov    rbx,rdi
    0x2bd3524: call   1f82550 <GameCore::Rules::Appeal::Shared::Instance::Instance()@plt>
    0x2bd3529: mov    rdi,rbx
    0x2bd352c: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bd3531: mov    rax,QWORD PTR [rip+0xf4d0b0]        # 3b205e8 <vtable for GameCore::Rules::Appeal::Instance+0x3df68>
    0x2bd3538: add    rax,0x10
    0x2bd353c: mov    QWORD PTR [rbx],rax
    0x2bd353f: mov    DWORD PTR [rbx+0x8],0x0
    0x2bd3546: pop    rbx
    0x2bd3547: ret
    */
    xp2::unimplemented(0x2bd3520);
}

// XP2 pending 0x2bd3550
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bd3550: lea    rax,[rdi+0x8]
    0x2bd3554: mov    rdi,rsi
    0x2bd3557: mov    rsi,rax
    0x2bd355a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2bd3550);
}

// XP2 pending 0x2bd3560
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bd3560: ret
    */
    xp2::unimplemented(0x2bd3560);
}

// XP2 pending 0x2bd3580
void Instance::InitializePostLoad() {
    /* XP2 assembly
    0x2bd3580: ret
    */
    xp2::unimplemented(0x2bd3580);
}

// XP2 pending 0x2bd3590
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2bd3590: mov    rdi,QWORD PTR [rip+0x10331a1]        # 3c06738 <GameCore::Rules::Appeal::ms_pkInstance>
    0x2bd3597: test   rdi,rdi
    0x2bd359a: je     2bd35a7
    0x2bd359c: push   rax
    0x2bd359d: mov    rax,QWORD PTR [rdi]
    0x2bd35a0: call   QWORD PTR [rax+0x8]
    0x2bd35a3: add    rsp,0x8
    0x2bd35a7: mov    QWORD PTR [rip+0x1033186],0x0        # 3c06738 <GameCore::Rules::Appeal::ms_pkInstance>
    0x2bd35b2: ret
    */
    xp2::unimplemented(0x2bd3590);
}

// XP2 pending 0x2bd3dc0
Instance::~Instance() {
    /* XP2 assembly
    0x2bd3dc0: push   rbx
    0x2bd3dc1: mov    rbx,rdi
    0x2bd3dc4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bd3dc9: mov    rdi,rbx
    0x2bd3dcc: pop    rbx
    0x2bd3dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2bd3dc0);
}

} // namespace xp2::GameCore::Rules::Appeal
