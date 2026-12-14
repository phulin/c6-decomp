#include "xp2/GameCore/Definition/UnitPromotionClassPromotionCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23252a0
const char * UnitPromotionClassPromotionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23252a0: lea    rax,[rip+0xb334f9]        # 2e587a0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22b80>
    0x23252a7: ret
    */
    xp2::unimplemented(0x23252a0);
}

// XP2 pending 0x2325330
void UnitPromotionClassPromotionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionClass * unitPromotionClass, GameCore::Definition::UnitPromotionReferenceCollection && promotionCollection) {
    /* XP2 assembly
    0x2325330: jmp    1fa0dd0 <GameCore::Definition::UnitPromotionClass::SetPromotionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>&&)@plt>
    */
    xp2::unimplemented(0x2325330);
}

} // namespace xp2::GameCore::Definition
