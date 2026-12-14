#include "xp2/GameCore/Definition/ImprovementTourismCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2297770
const char * ImprovementTourismCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297770: lea    rax,[rip+0xbb79ab]        # 2e4f122 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19502>
    0x2297777: ret
    */
    xp2::unimplemented(0x2297770);
}

// XP2 pending 0x2297780
void ImprovementTourismCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection) {
    /* XP2 assembly
    0x2297780: jmp    1e64610 <GameCore::Definition::Improvement::SetTourismCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    */
    xp2::unimplemented(0x2297780);
}

} // namespace xp2::GameCore::Definition
