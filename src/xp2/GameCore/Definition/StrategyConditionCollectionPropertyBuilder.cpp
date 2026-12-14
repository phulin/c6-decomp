#include "xp2/GameCore/Definition/StrategyConditionCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321330
const char * StrategyConditionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321330: lea    rax,[rip+0xb34c8f]        # 2e55fc6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x203a6>
    0x2321337: ret
    */
    xp2::unimplemented(0x2321330);
}

// XP2 pending 0x23213c0
void StrategyConditionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection) {
    /* XP2 assembly
    0x23213c0: jmp    1f74d70 <GameCore::Definition::Strategy::SetConditionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>&&)@plt>
    */
    xp2::unimplemented(0x23213c0);
}

} // namespace xp2::GameCore::Definition
