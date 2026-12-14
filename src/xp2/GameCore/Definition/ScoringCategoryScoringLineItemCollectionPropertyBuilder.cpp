#include "xp2/GameCore/Definition/ScoringCategoryScoringLineItemCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320b30
const char * ScoringCategoryScoringLineItemCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320b30: lea    rax,[rip+0xb346aa]        # 2e551e1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f5c1>
    0x2320b37: ret
    */
    xp2::unimplemented(0x2320b30);
}

// XP2 pending 0x2320bd0
void ScoringCategoryScoringLineItemCollectionPropertyBuilder::AssignProperty(GameCore::Definition::ScoringCategory * scoringCategory, GameCore::Definition::ScoringLineItemReferenceCollection && scoringLineItemCollection) {
    /* XP2 assembly
    0x2320bd0: jmp    1e92f60 <GameCore::Definition::ScoringCategory::SetScoringLineItemCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem>&&)@plt>
    */
    xp2::unimplemented(0x2320bd0);
}

} // namespace xp2::GameCore::Definition
