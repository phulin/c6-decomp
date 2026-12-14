#include "xp2/GameCore/Definition/StrategyVictoryReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321a30
const char * StrategyVictoryReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321a30: lea    rax,[rip+0xb346c0]        # 2e560f7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x204d7>
    0x2321a37: ret
    */
    xp2::unimplemented(0x2321a30);
}

// XP2 pending 0x2321a90
void StrategyVictoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::Strategy * strategy, const GameCore::Definition::Victory * victoryReference) {
    /* XP2 assembly
    0x2321a90: jmp    1e71d40 <GameCore::Definition::Strategy::SetVictoryReference(GameCore::Definition::Victory const*)@plt>
    */
    xp2::unimplemented(0x2321a90);
}

} // namespace xp2::GameCore::Definition
