#include "xp2/GameCore/Definition/GovernorPromotionPrereqGovernorPromotionsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22959c0
const char * GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22959c0: lea    rax,[rip+0xbb7cf3]        # 2e4d6ba <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17a9a>
    0x22959c7: ret
    */
    xp2::unimplemented(0x22959c0);
}

// XP2 pending 0x22959d0
void GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions) {
    /* XP2 assembly
    0x22959d0: jmp    1e19c70 <GameCore::Definition::GovernorPromotion::SetPrereqGovernorPromotions(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>&&)@plt>
    */
    xp2::unimplemented(0x22959d0);
}

} // namespace xp2::GameCore::Definition
