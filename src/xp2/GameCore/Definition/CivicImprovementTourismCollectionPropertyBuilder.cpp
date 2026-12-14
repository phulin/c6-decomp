#include "xp2/GameCore/Definition/CivicImprovementTourismCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22887c0
const char * CivicImprovementTourismCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22887c0: lea    rax,[rip+0xbbf3c2]        # 2e47b89 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11f69>
    0x22887c7: ret
    */
    xp2::unimplemented(0x22887c0);
}

// XP2 pending 0x2288850
void CivicImprovementTourismCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection) {
    /* XP2 assembly
    0x2288850: jmp    1e6e8d0 <GameCore::Definition::Civic::SetImprovementTourismCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    */
    xp2::unimplemented(0x2288850);
}

} // namespace xp2::GameCore::Definition
