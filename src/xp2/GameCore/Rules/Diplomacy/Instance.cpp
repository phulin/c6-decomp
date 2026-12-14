#include "xp2/GameCore/Rules/Diplomacy/Instance.hpp"

namespace xp2::GameCore::Rules::Diplomacy {

// XP2 pending 0x2be2680
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2be2680: mov    al,0x1
    0x2be2682: cmp    esi,0xfc731e25
    0x2be2688: je     2be268e
    0x2be268a: test   esi,esi
    0x2be268c: jne    2be268f
    0x2be268e: ret
    0x2be268f: xor    eax,eax
    0x2be2691: ret
    */
    xp2::unimplemented(0x2be2680);
}

// XP2 pending 0x2be26a0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2be26a0: cmp    esi,0xfc731e25
    0x2be26a6: sete   al
    0x2be26a9: ret
    */
    xp2::unimplemented(0x2be26a0);
}

// XP2 pending 0x2be26e0
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be26e0: lea    rax,[rdi+0x8]
    0x2be26e4: mov    rdi,rsi
    0x2be26e7: mov    rsi,rax
    0x2be26ea: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2be26e0);
}

// XP2 pending 0x2be26f0
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be26f0: ret
    */
    xp2::unimplemented(0x2be26f0);
}

// XP2 pending 0x2be2720
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2be2720: mov    rdi,QWORD PTR [rip+0x1024041]        # 3c06768 <GameCore::Rules::Diplomacy::ms_pkInstance>
    0x2be2727: test   rdi,rdi
    0x2be272a: je     2be2737
    0x2be272c: push   rax
    0x2be272d: mov    rax,QWORD PTR [rdi]
    0x2be2730: call   QWORD PTR [rax+0x8]
    0x2be2733: add    rsp,0x8
    0x2be2737: mov    QWORD PTR [rip+0x1024026],0x0        # 3c06768 <GameCore::Rules::Diplomacy::ms_pkInstance>
    0x2be2742: ret
    */
    xp2::unimplemented(0x2be2720);
}

// XP2 pending 0x2be2b60
Instance::~Instance() {
    /* XP2 assembly
    0x2be2b60: push   rbx
    0x2be2b61: mov    rbx,rdi
    0x2be2b64: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2be2b69: mov    rdi,rbx
    0x2be2b6c: pop    rbx
    0x2be2b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2be2b60);
}

// XP2 pending 0x2be2b80
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2be2b80: mov    eax,0xfc731e25
    0x2be2b85: ret
    */
    xp2::unimplemented(0x2be2b80);
}

} // namespace xp2::GameCore::Rules::Diplomacy
