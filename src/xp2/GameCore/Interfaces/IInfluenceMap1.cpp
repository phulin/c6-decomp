#include "xp2/GameCore/Interfaces/IInfluenceMap1.hpp"

namespace xp2::GameCore::Interfaces {

// XP2 pending 0x2c89880
IInfluenceMap1::IInfluenceMap1() {
    /* XP2 assembly
    0x2c89880: push   rbx
    0x2c89881: mov    rbx,rdi
    0x2c89884: call   1ed6a50 <GameCore::Interfaces::ICvUnknown::ICvUnknown()@plt>
    0x2c89889: mov    rax,QWORD PTR [rip+0xe7c798]        # 3b06028 <vtable for GameCore::Interfaces::IInfluenceMap1+0x180a0>
    0x2c89890: add    rax,0x10
    0x2c89894: mov    QWORD PTR [rbx],rax
    0x2c89897: pop    rbx
    0x2c89898: ret
    */
    xp2::unimplemented(0x2c89880);
}

// XP2 pending 0x2c898a0
Types::GUID IInfluenceMap1::GetInterfaceId() {
    /* XP2 assembly
    0x2c898a0: movabs rax,0x44c99dd1ea9da81a
    0x2c898aa: movabs rdx,0xc7f0131ec792af83
    0x2c898b4: ret
    */
    xp2::unimplemented(0x2c898a0);
}

} // namespace xp2::GameCore::Interfaces
