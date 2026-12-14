#include "xp2/GameCore/GameSummary/IDataProvider.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2645cf0
IDataProvider::IDataProvider() {
    /* XP2 assembly
    0x2645cf0: mov    rax,QWORD PTR [rip+0x14c8529]        # 3b0e220 <vtable for GameCore::GameSummary::IDataProvider+0x64248>
    0x2645cf7: add    rax,0x10
    0x2645cfb: mov    QWORD PTR [rdi],rax
    0x2645cfe: ret
    */
    xp2::unimplemented(0x2645cf0);
}

// XP2 pending 0x2645d00
// XP2 pending 0x2645d10
IDataProvider::~IDataProvider() {
    /* XP2 assembly
    0x2645d00: ret
    */
    /* XP2 assembly
    0x2645d10: ud2
    */
    xp2::unimplemented(0x2645d00);
}

} // namespace xp2::GameCore::GameSummary
