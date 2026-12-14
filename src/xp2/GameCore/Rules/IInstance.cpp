#include "xp2/GameCore/Rules/IInstance.hpp"

namespace xp2::GameCore::Rules {

// XP2 pending 0x2bd3ce0
IInstance::IInstance() {
    /* XP2 assembly
    0x2bd3ce0: push   rbx
    0x2bd3ce1: mov    rbx,rdi
    0x2bd3ce4: call   1e8a120 <GameCore::Interfaces::ICore::ICore()@plt>
    0x2bd3ce9: mov    rax,QWORD PTR [rip+0xf48c10]        # 3b1c900 <vtable for GameCore::Rules::IInstance+0x3a138>
    0x2bd3cf0: add    rax,0x10
    0x2bd3cf4: mov    QWORD PTR [rbx],rax
    0x2bd3cf7: pop    rbx
    0x2bd3cf8: ret
    */
    xp2::unimplemented(0x2bd3ce0);
}

// XP2 pending 0x2bd3df0
IInstance::~IInstance() {
    /* XP2 assembly
    0x2bd3df0: ud2
    */
    xp2::unimplemented(0x2bd3df0);
}

// XP2 pending 0x2bd3e00
void IInstance::InitializePostLoad() {
    /* XP2 assembly
    0x2bd3e00: ret
    */
    xp2::unimplemented(0x2bd3e00);
}

} // namespace xp2::GameCore::Rules
