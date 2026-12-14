#include "xp2/GameCore/Interfaces/IScriptSystemUtility1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c92e10
IScriptSystemUtility1::IScriptSystemUtility1() {
    /* XP2 assembly
    0x2c92e10: push   rbx
    0x2c92e11: mov    rbx,rdi
    0x2c92e14: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c92e19: mov    rax,QWORD PTR [rip+0xe86d88]        # 3b19ba8 <vtable for GameCore::Interfaces::IScriptSystemUtility1+0x29600>
    0x2c92e20: add    rax,0x10
    0x2c92e24: mov    QWORD PTR [rbx],rax
    0x2c92e27: pop    rbx
    0x2c92e28: ret
    */
    xp2::unimplemented(0x2c92e10);
}

// XP2 pending 0x2c92e30
Types::GUID IScriptSystemUtility1::GetInterfaceId() {
    /* XP2 assembly
    0x2c92e30: movabs rax,0x4fff78f6c6d97ecb
    0x2c92e3a: movabs rdx,0xbb73dd4975267787
    0x2c92e44: ret
    */
    xp2::unimplemented(0x2c92e30);
}

} // namespace xp2::GameCore::Interfaces
