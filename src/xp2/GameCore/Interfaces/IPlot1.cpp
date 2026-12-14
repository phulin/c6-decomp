#include "xp2/GameCore/Interfaces/IPlot1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c92970
IPlot1::IPlot1() {
    /* XP2 assembly
    0x2c92970: push   rbx
    0x2c92971: mov    rbx,rdi
    0x2c92974: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c92979: mov    rax,QWORD PTR [rip+0xe84c30]        # 3b175b0 <vtable for GameCore::Interfaces::IPlot1+0x27338>
    0x2c92980: add    rax,0x10
    0x2c92984: mov    QWORD PTR [rbx],rax
    0x2c92987: pop    rbx
    0x2c92988: ret
    */
    xp2::unimplemented(0x2c92970);
}

// XP2 pending 0x2c92990
Types::GUID IPlot1::GetInterfaceId() {
    /* XP2 assembly
    0x2c92990: movabs rax,0x4d901fec06d84d33
    0x2c9299a: movabs rdx,0xf8674bbccade518f
    0x2c929a4: ret
    */
    xp2::unimplemented(0x2c92990);
}

} // namespace xp2::GameCore::Interfaces
