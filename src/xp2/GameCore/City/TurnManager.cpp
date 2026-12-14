#include "xp2/GameCore/City/TurnManager.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x28c8f10
TurnManager::TurnManager() {
    /* XP2 assembly
    0x28c8f10: ret
    */
    xp2::unimplemented(0x28c8f10);
}

// XP2 pending 0x28c8f20
TurnManager::~TurnManager() {
    /* XP2 assembly
    0x28c8f20: ret
    */
    xp2::unimplemented(0x28c8f20);
}

// XP2 pending 0x28c8fe0
void TurnManager::DoTurn() {
    /* XP2 assembly
    0x28c8fe0: ret
    */
    xp2::unimplemented(0x28c8fe0);
}

// XP2 pending 0x28c8ff0
void TurnManager::DoTurnDeactivate() {
    /* XP2 assembly
    0x28c8ff0: push   rax
    0x28c8ff1: mov    rdi,QWORD PTR [rdi]
    0x28c8ff4: test   rdi,rdi
    0x28c8ff7: je     28c9007
    0x28c8ff9: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x28c8ffe: mov    rdi,rax
    0x28c9001: pop    rax
    0x28c9002: jmp    1e1b110 <GameCore::City::BuildQueue::DoTurnDeactivate()@plt>
    0x28c9007: pop    rax
    0x28c9008: ret
    */
    xp2::unimplemented(0x28c8ff0);
}

} // namespace xp2::GameCore::City
