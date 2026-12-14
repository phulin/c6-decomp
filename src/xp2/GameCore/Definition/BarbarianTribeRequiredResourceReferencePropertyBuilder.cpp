#include "xp2/GameCore/Definition/BarbarianTribeRequiredResourceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2283710
const char * BarbarianTribeRequiredResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283710: lea    rax,[rip+0xbc15ca]        # 2e44ce1 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf0c1>
    0x2283717: ret
    */
    xp2::unimplemented(0x2283710);
}

// XP2 pending 0x2283770
void BarbarianTribeRequiredResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe * barbarianTribe, const GameCore::Definition::Resource * requiredResourceReference) {
    /* XP2 assembly
    0x2283770: jmp    1f66650 <GameCore::Definition::BarbarianTribe::SetRequiredResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x2283770);
}

} // namespace xp2::GameCore::Definition
