#include "xp2/GameCore/Definition/TechnologyImprovementTourismCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23222e0
const char * TechnologyImprovementTourismCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23222e0: lea    rax,[rip+0xb34492]        # 2e56779 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20b59>
    0x23222e7: ret
    */
    xp2::unimplemented(0x23222e0);
}

// XP2 pending 0x23222f0
void TechnologyImprovementTourismCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection) {
    /* XP2 assembly
    0x23222f0: jmp    1eee910 <GameCore::Definition::Technology::SetImprovementTourismCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    */
    xp2::unimplemented(0x23222f0);
}

} // namespace xp2::GameCore::Definition
