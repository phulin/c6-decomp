#include "xp2/GameCore/Definition/Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298f30
const char * Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298f30: lea    rax,[rip+0xbb76bd]        # 2e505f4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a9d4>
    0x2298f37: ret
    */
    xp2::unimplemented(0x2298f30);
}

// XP2 pending 0x2298f40
void Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2298f40: jmp    1f70f50 <GameCore::Definition::Improvement_ValidTerrain::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2298f40);
}

} // namespace xp2::GameCore::Definition
