#include "xp2/GameCore/Definition/BuildingPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22857e0
const char * BuildingPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22857e0: lea    rax,[rip+0xbc0a4d]        # 2e46234 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10614>
    0x22857e7: ret
    */
    xp2::unimplemented(0x22857e0);
}

// XP2 pending 0x22857f0
void BuildingPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x22857f0: jmp    1faa040 <GameCore::Definition::Building::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x22857f0);
}

} // namespace xp2::GameCore::Definition
