#include "xp2/GameCore/Rules/Districts/Instance.hpp"

namespace xp2::GameCore::Rules::Districts {

// XP2 pending 0x2be2c20
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2be2c20: mov    al,0x1
    0x2be2c22: cmp    esi,0xd3def9cc
    0x2be2c28: je     2be2c2e
    0x2be2c2a: test   esi,esi
    0x2be2c2c: jne    2be2c2f
    0x2be2c2e: ret
    0x2be2c2f: xor    eax,eax
    0x2be2c31: ret
    */
    xp2::unimplemented(0x2be2c20);
}

// XP2 pending 0x2be2c40
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2be2c40: cmp    esi,0xd3def9cc
    0x2be2c46: sete   al
    0x2be2c49: ret
    */
    xp2::unimplemented(0x2be2c40);
}

// XP2 pending 0x2be2c50
Instance::Instance() {
    /* XP2 assembly
    0x2be2c50: push   rbx
    0x2be2c51: mov    rbx,rdi
    0x2be2c54: call   1e29680 <GameCore::Rules::Districts::Shared::Instance::Instance()@plt>
    0x2be2c59: mov    rdi,rbx
    0x2be2c5c: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2be2c61: mov    rax,QWORD PTR [rip+0xf2a408]        # 3b0d070 <vtable for GameCore::Rules::Districts::Instance+0x29d00>
    0x2be2c68: add    rax,0x10
    0x2be2c6c: mov    QWORD PTR [rbx],rax
    0x2be2c6f: mov    DWORD PTR [rbx+0x8],0x0
    0x2be2c76: pop    rbx
    0x2be2c77: ret
    */
    xp2::unimplemented(0x2be2c50);
}

// XP2 pending 0x2be2c80
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be2c80: lea    rax,[rdi+0x8]
    0x2be2c84: mov    rdi,rsi
    0x2be2c87: mov    rsi,rax
    0x2be2c8a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2be2c80);
}

// XP2 pending 0x2be2c90
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be2c90: ret
    */
    xp2::unimplemented(0x2be2c90);
}

// XP2 pending 0x2be2cc0
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2be2cc0: mov    rdi,QWORD PTR [rip+0x1023aa9]        # 3c06770 <GameCore::Rules::Districts::ms_pkInstance>
    0x2be2cc7: test   rdi,rdi
    0x2be2cca: je     2be2cd7
    0x2be2ccc: push   rax
    0x2be2ccd: mov    rax,QWORD PTR [rdi]
    0x2be2cd0: call   QWORD PTR [rax+0x8]
    0x2be2cd3: add    rsp,0x8
    0x2be2cd7: mov    QWORD PTR [rip+0x1023a8e],0x0        # 3c06770 <GameCore::Rules::Districts::ms_pkInstance>
    0x2be2ce2: ret
    */
    xp2::unimplemented(0x2be2cc0);
}

// XP2 pending 0x2be2d50
Instance::~Instance() {
    /* XP2 assembly
    0x2be2d50: push   rbx
    0x2be2d51: mov    rbx,rdi
    0x2be2d54: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2be2d59: mov    rdi,rbx
    0x2be2d5c: pop    rbx
    0x2be2d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2be2d50);
}

// XP2 pending 0x2be2d70
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2be2d70: mov    eax,0xd3def9cc
    0x2be2d75: ret
    */
    xp2::unimplemented(0x2be2d70);
}

} // namespace xp2::GameCore::Rules::Districts
