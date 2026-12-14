#include "xp2/GameCore/Definition/UnitUpgradeUpgradeUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2325730
const char * UnitUpgradeUpgradeUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2325730: lea    rax,[rip+0xb334be]        # 2e58bf5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22fd5>
    0x2325737: ret
    */
    xp2::unimplemented(0x2325730);
}

// XP2 pending 0x2325740
void UnitUpgradeUpgradeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitUpgrade * unitUpgrade, const GameCore::Definition::Unit * upgradeUnitReference) {
    /* XP2 assembly
    0x2325740: jmp    1e417b0 <GameCore::Definition::UnitUpgrade::SetUpgradeUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2325740);
}

} // namespace xp2::GameCore::Definition
