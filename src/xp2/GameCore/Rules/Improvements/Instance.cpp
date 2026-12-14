#include "xp2/GameCore/Rules/Improvements/Instance.hpp"

namespace xp2::GameCore::Rules::Improvements {

// XP2 pending 0x2bea8c0
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bea8c0: mov    al,0x1
    0x2bea8c2: cmp    esi,0xd23c514a
    0x2bea8c8: je     2bea8ce
    0x2bea8ca: test   esi,esi
    0x2bea8cc: jne    2bea8cf
    0x2bea8ce: ret
    0x2bea8cf: xor    eax,eax
    0x2bea8d1: ret
    */
    xp2::unimplemented(0x2bea8c0);
}

// XP2 pending 0x2bea8e0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bea8e0: cmp    esi,0xd23c514a
    0x2bea8e6: sete   al
    0x2bea8e9: ret
    */
    xp2::unimplemented(0x2bea8e0);
}

// XP2 pending 0x2bea8f0
Instance::Instance() {
    /* XP2 assembly
    0x2bea8f0: push   rbx
    0x2bea8f1: mov    rbx,rdi
    0x2bea8f4: call   1ee3970 <GameCore::Rules::Improvements::Shared::Instance::Instance()@plt>
    0x2bea8f9: mov    rdi,rbx
    0x2bea8fc: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bea901: mov    rax,QWORD PTR [rip+0xf21b78]        # 3b0c480 <vtable for GameCore::Rules::Improvements::Instance+0x28da0>
    0x2bea908: add    rax,0x10
    0x2bea90c: mov    QWORD PTR [rbx],rax
    0x2bea90f: mov    DWORD PTR [rbx+0x8],0x0
    0x2bea916: pop    rbx
    0x2bea917: ret
    */
    xp2::unimplemented(0x2bea8f0);
}

// XP2 pending 0x2bea920
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bea920: lea    rax,[rdi+0x8]
    0x2bea924: mov    rdi,rsi
    0x2bea927: mov    rsi,rax
    0x2bea92a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2bea920);
}

// XP2 pending 0x2bea930
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bea930: ret
    */
    xp2::unimplemented(0x2bea930);
}

// XP2 pending 0x2bea960
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2bea960: mov    rdi,QWORD PTR [rip+0x101be31]        # 3c06798 <GameCore::Rules::Improvements::ms_pkInstance>
    0x2bea967: test   rdi,rdi
    0x2bea96a: je     2bea977
    0x2bea96c: push   rax
    0x2bea96d: mov    rax,QWORD PTR [rdi]
    0x2bea970: call   QWORD PTR [rax+0x8]
    0x2bea973: add    rsp,0x8
    0x2bea977: mov    QWORD PTR [rip+0x101be16],0x0        # 3c06798 <GameCore::Rules::Improvements::ms_pkInstance>
    0x2bea982: ret
    */
    xp2::unimplemented(0x2bea960);
}

// XP2 pending 0x2bec190
Instance::~Instance() {
    /* XP2 assembly
    0x2bec190: push   rbx
    0x2bec191: mov    rbx,rdi
    0x2bec194: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bec199: mov    rdi,rbx
    0x2bec19c: pop    rbx
    0x2bec19d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2bec190);
}

// XP2 pending 0x2bec1b0
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2bec1b0: mov    eax,0xd23c514a
    0x2bec1b5: ret
    */
    xp2::unimplemented(0x2bec1b0);
}

} // namespace xp2::GameCore::Rules::Improvements
