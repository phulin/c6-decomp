#include "xp2/GameCore/Definition/UnitBaseUnitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2323be0
const char * UnitBaseUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323be0: lea    rax,[rip+0xb33a1b]        # 2e57602 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x219e2>
    0x2323be7: ret
    */
    xp2::unimplemented(0x2323be0);
}

// XP2 pending 0x2323c70
void UnitBaseUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection) {
    /* XP2 assembly
    0x2323c70: jmp    1f6dd50 <GameCore::Definition::Unit::SetBaseUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade>&&)@plt>
    */
    xp2::unimplemented(0x2323c70);
}

} // namespace xp2::GameCore::Definition
