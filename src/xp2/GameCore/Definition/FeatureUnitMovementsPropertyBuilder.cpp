#include "xp2/GameCore/Definition/FeatureUnitMovementsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2293200
const char * FeatureUnitMovementsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293200: lea    rax,[rip+0xbb95e5]        # 2e4c7ec <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16bcc>
    0x2293207: ret
    */
    xp2::unimplemented(0x2293200);
}

// XP2 pending 0x2293290
void FeatureUnitMovementsPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements) {
    /* XP2 assembly
    0x2293290: jmp    1f059e0 <GameCore::Definition::Feature::SetUnitMovements(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>&&)@plt>
    */
    xp2::unimplemented(0x2293290);
}

} // namespace xp2::GameCore::Definition
