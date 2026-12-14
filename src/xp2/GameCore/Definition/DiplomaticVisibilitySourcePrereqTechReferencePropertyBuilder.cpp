#include "xp2/GameCore/Definition/DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228cd00
const char * DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228cd00: lea    rax,[rip+0xbbd0d1]        # 2e49dd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x141b8>
    0x228cd07: ret
    */
    xp2::unimplemented(0x228cd00);
}

// XP2 pending 0x228cd10
void DiplomaticVisibilitySourcePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x228cd10: jmp    1e2fac0 <GameCore::Definition::DiplomaticVisibilitySource::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x228cd10);
}

} // namespace xp2::GameCore::Definition
