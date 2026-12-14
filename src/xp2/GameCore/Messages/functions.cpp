#include "xp2/GameCore/Messages/functions.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d21fb0
const char * GetCivicsCommandName(xp2::Type<"GameCore::Messages::CivicsCommand::CivicsCommandType"> eCommand) {
    /* XP2 assembly
    0x2d21fb0: cmp    edi,0x3
    0x2d21fb3: ja     2d21fc4
    0x2d21fb5: movsxd rax,edi
    0x2d21fb8: lea    rcx,[rip+0xdd2011]        # 3af3fd0 <typeinfo for GameCore::Messages::CivicsCommand+0x20>
    0x2d21fbf: mov    rax,QWORD PTR [rcx+rax*8]
    0x2d21fc3: ret
    0x2d21fc4: lea    rax,[rip+0x26998c]        # 2f8b957 <typeinfo name for GameCore::WorldBuilder::Map::PlotFeatureHandler+0x407>
    0x2d21fcb: ret
    */
    xp2::unimplemented(0x2d21fb0);
}

} // namespace xp2::GameCore::Messages
