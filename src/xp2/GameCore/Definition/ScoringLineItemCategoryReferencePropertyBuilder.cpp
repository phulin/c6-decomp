#include "xp2/GameCore/Definition/ScoringLineItemCategoryReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320ec0
const char * ScoringLineItemCategoryReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320ec0: lea    rax,[rip+0xb343b3]        # 2e5527a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f65a>
    0x2320ec7: ret
    */
    xp2::unimplemented(0x2320ec0);
}

// XP2 pending 0x2320f20
void ScoringLineItemCategoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::ScoringLineItem * scoringLineItem, const GameCore::Definition::ScoringCategory * categoryReference) {
    /* XP2 assembly
    0x2320f20: jmp    1f36050 <GameCore::Definition::ScoringLineItem::SetCategoryReference(GameCore::Definition::ScoringCategory const*)@plt>
    */
    xp2::unimplemented(0x2320f20);
}

} // namespace xp2::GameCore::Definition
