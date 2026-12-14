#include "xp2/GameCore/Definition/Improvement_ValidBuildUnitUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298d40
const char * Improvement_ValidBuildUnitUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298d40: lea    rax,[rip+0xbb7420]        # 2e50167 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1a547>
    0x2298d47: ret
    */
    xp2::unimplemented(0x2298d40);
}

// XP2 pending 0x2298d70
void Improvement_ValidBuildUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidBuildUnit * improvement_ValidBuildUnit, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2298d70: jmp    1e78af0 <GameCore::Definition::Improvement_ValidBuildUnit::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2298d70);
}

} // namespace xp2::GameCore::Definition
