#include "xp2/GameCore/Definition/StrategyPriorityCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23216b0
const char * StrategyPriorityCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23216b0: lea    rax,[rip+0xb349a7]        # 2e5605e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2043e>
    0x23216b7: ret
    */
    xp2::unimplemented(0x23216b0);
}

// XP2 pending 0x2321740
void StrategyPriorityCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection) {
    /* XP2 assembly
    0x2321740: jmp    1e810f0 <GameCore::Definition::Strategy::SetPriorityCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority>&&)@plt>
    */
    xp2::unimplemented(0x2321740);
}

} // namespace xp2::GameCore::Definition
