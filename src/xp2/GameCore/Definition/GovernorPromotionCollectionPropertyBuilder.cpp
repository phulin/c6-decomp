#include "xp2/GameCore/Definition/GovernorPromotionCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2294f00
const char * GovernorPromotionCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2294f00: lea    rax,[rip+0xbb853d]        # 2e4d444 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17824>
    0x2294f07: ret
    */
    xp2::unimplemented(0x2294f00);
}

// XP2 pending 0x2294fc0
void GovernorPromotionCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Governor * governor, GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection) {
    /* XP2 assembly
    0x2294fc0: jmp    1e8b110 <GameCore::Definition::Governor::SetPromotionCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>&&)@plt>
    */
    xp2::unimplemented(0x2294fc0);
}

} // namespace xp2::GameCore::Definition
