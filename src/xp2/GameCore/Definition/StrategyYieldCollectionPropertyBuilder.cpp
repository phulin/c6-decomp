#include "xp2/GameCore/Definition/StrategyYieldCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321ac0
const char * StrategyYieldCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321ac0: lea    rax,[rip+0xb346c5]        # 2e5618c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2056c>
    0x2321ac7: ret
    */
    xp2::unimplemented(0x2321ac0);
}

// XP2 pending 0x2321b50
void StrategyYieldCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection) {
    /* XP2 assembly
    0x2321b50: jmp    1e7f660 <GameCore::Definition::Strategy::SetYieldCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority>&&)@plt>
    */
    xp2::unimplemented(0x2321b50);
}

} // namespace xp2::GameCore::Definition
