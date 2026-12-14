#include "xp2/GameCore/Definition/GreatPersonIndividualGreatPersonClassReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296070
const char * GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296070: lea    rax,[rip+0xbb8023]        # 2e4e09a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1847a>
    0x2296077: ret
    */
    xp2::unimplemented(0x2296070);
}

// XP2 pending 0x2296080
void GreatPersonIndividualGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatPersonClass * greatPersonClassReference) {
    /* XP2 assembly
    0x2296080: jmp    1f66690 <GameCore::Definition::GreatPersonIndividual::SetGreatPersonClassReference(GameCore::Definition::GreatPersonClass const*)@plt>
    */
    xp2::unimplemented(0x2296080);
}

} // namespace xp2::GameCore::Definition
