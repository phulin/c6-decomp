#include "xp2/GameCore/Definition/UnitPromotionClassReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23244c0
const char * UnitPromotionClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23244c0: lea    rax,[rip+0xb3383c]        # 2e57d03 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x220e3>
    0x23244c7: ret
    */
    xp2::unimplemented(0x23244c0);
}

// XP2 pending 0x23244d0
void UnitPromotionClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::UnitPromotionClass * promotionClassReference) {
    /* XP2 assembly
    0x23244d0: jmp    1faf450 <GameCore::Definition::Unit::SetPromotionClassReference(GameCore::Definition::UnitPromotionClass const*)@plt>
    */
    xp2::unimplemented(0x23244d0);
}

} // namespace xp2::GameCore::Definition
