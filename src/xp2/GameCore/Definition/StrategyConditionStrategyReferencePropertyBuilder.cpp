#include "xp2/GameCore/Definition/StrategyConditionStrategyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321e40
const char * StrategyConditionStrategyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321e40: lea    rax,[rip+0xb343e3]        # 2e5622a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2060a>
    0x2321e47: ret
    */
    xp2::unimplemented(0x2321e40);
}

// XP2 pending 0x2321e50
void StrategyConditionStrategyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StrategyCondition * strategyCondition, const GameCore::Definition::Strategy * strategyReference) {
    /* XP2 assembly
    0x2321e50: jmp    1e225d0 <GameCore::Definition::StrategyCondition::SetStrategyReference(GameCore::Definition::Strategy const*)@plt>
    */
    xp2::unimplemented(0x2321e50);
}

} // namespace xp2::GameCore::Definition
