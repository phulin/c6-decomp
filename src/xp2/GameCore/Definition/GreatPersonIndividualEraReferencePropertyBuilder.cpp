#include "xp2/GameCore/Definition/GreatPersonIndividualEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2296040
const char * GreatPersonIndividualEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2296040: lea    rax,[rip+0xbb7fbf]        # 2e4e006 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x183e6>
    0x2296047: ret
    */
    xp2::unimplemented(0x2296040);
}

// XP2 pending 0x2296050
void GreatPersonIndividualEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2296050: jmp    1e79060 <GameCore::Definition::GreatPersonIndividual::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2296050);
}

} // namespace xp2::GameCore::Definition
