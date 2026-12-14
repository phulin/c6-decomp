#include "xp2/GameCore/Definition/UnitUpgradeUnitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324930
const char * UnitUpgradeUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324930: lea    rax,[rip+0xb33747]        # 2e5807e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x2245e>
    0x2324937: ret
    */
    xp2::unimplemented(0x2324930);
}

// XP2 pending 0x2324940
void UnitUpgradeUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection) {
    /* XP2 assembly
    0x2324940: jmp    1e47d40 <GameCore::Definition::Unit::SetUpgradeUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>&&)@plt>
    */
    xp2::unimplemented(0x2324940);
}

} // namespace xp2::GameCore::Definition
