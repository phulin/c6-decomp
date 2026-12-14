#include "xp2/GameCore/Interfaces/IContext1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c7e520
IContext1::IContext1() {
    /* XP2 assembly
    0x2c7e520: push   rbx
    0x2c7e521: mov    rbx,rdi
    0x2c7e524: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c7e529: mov    rax,QWORD PTR [rip+0xe9b260]        # 3b19790 <vtable for GameCore::Interfaces::IContext1+0x2db08>
    0x2c7e530: add    rax,0x10
    0x2c7e534: mov    QWORD PTR [rbx],rax
    0x2c7e537: pop    rbx
    0x2c7e538: ret
    */
    xp2::unimplemented(0x2c7e520);
}

// XP2 pending 0x2c7e540
Types::GUID IContext1::GetInterfaceId() {
    /* XP2 assembly
    0x2c7e540: movabs rax,0x4c8def6018f5e4e8
    0x2c7e54a: movabs rdx,0x311057cc34381bbb
    0x2c7e554: ret
    */
    xp2::unimplemented(0x2c7e540);
}

} // namespace xp2::GameCore::Interfaces
