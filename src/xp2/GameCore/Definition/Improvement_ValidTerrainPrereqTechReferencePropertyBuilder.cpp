#include "xp2/GameCore/Definition/Improvement_ValidTerrainPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298f60
const char * Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298f60: lea    rax,[rip+0xbb772c]        # 2e50693 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1aa73>
    0x2298f67: ret
    */
    xp2::unimplemented(0x2298f60);
}

// XP2 pending 0x2298f70
void Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298f70: jmp    1e988b0 <GameCore::Definition::Improvement_ValidTerrain::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2298f70);
}

} // namespace xp2::GameCore::Definition
