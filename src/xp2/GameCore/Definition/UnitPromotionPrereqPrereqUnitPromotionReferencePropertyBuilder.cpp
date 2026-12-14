#include "xp2/GameCore/Definition/UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2325640
const char * UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325640: lea    rax,[rip+0xb3329c]        # 2e588e3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22cc3>
    0x2325647: ret
    */
    xp2::unimplemented(0x2325640);
}

// XP2 pending 0x2325650
void UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference) {
    /* XP2 assembly
    0x2325650: jmp    1f852e0 <GameCore::Definition::UnitPromotionPrereq::SetPrereqUnitPromotionReference(GameCore::Definition::UnitPromotion const*)@plt>
    */
    xp2::unimplemented(0x2325650);
}

} // namespace xp2::GameCore::Definition
