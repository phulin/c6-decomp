#include "xp2/GameCore/YieldMonitor/functions.hpp"

namespace xp2::GameCore::YieldMonitor {

// XP2 pending 0x2c66930
const GameCore::YieldMonitor::Instance & GetInstance() {
    /* XP2 assembly
    0x2c66930: mov    rax,QWORD PTR [rip+0xeaecc9]        # 3b15600 <GameCore::YieldMonitor::g_GlobalInstance-0xf1520>
    0x2c66937: ret
    */
    xp2::unimplemented(0x2c66930);
}

} // namespace xp2::GameCore::YieldMonitor
