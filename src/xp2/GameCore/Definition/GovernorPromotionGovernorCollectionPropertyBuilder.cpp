#include "xp2/GameCore/Definition/GovernorPromotionGovernorCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2295630
const char * GovernorPromotionGovernorCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295630: lea    rax,[rip+0xbb7f92]        # 2e4d5c9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x179a9>
    0x2295637: ret
    */
    xp2::unimplemented(0x2295630);
}

// XP2 pending 0x22956e0
void GovernorPromotionGovernorCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorReferenceCollection && governorCollection) {
    /* XP2 assembly
    0x22956e0: jmp    1e506a0 <GameCore::Definition::GovernorPromotion::SetGovernorCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor>&&)@plt>
    */
    xp2::unimplemented(0x22956e0);
}

} // namespace xp2::GameCore::Definition
