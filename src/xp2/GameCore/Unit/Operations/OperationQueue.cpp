#include "xp2/GameCore/Unit/Operations/OperationQueue.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2c3ec00
GameCore::Unit::Operations::OperationQueue & OperationQueue::operator=(GameCore::Unit::Operations::OperationQueue &&) {
    /* XP2 assembly
    0x2c3ec00: push   rbx
    0x2c3ec01: mov    rbx,rdi
    0x2c3ec04: call   1e0cb20 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::operator=(GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>&&)@plt>
    0x2c3ec09: mov    rax,rbx
    0x2c3ec0c: pop    rbx
    0x2c3ec0d: ret
    */
    xp2::unimplemented(0x2c3ec00);
}

// XP2 pending 0x2da6880
OperationQueue::OperationQueue() {
    /* XP2 assembly
    0x2da6880: jmp    1ea4a20 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Queue()@plt>
    */
    xp2::unimplemented(0x2da6880);
}

} // namespace xp2::GameCore::Unit::Operations
