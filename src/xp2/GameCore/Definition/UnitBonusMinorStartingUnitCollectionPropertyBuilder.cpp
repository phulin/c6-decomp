#include "xp2/GameCore/Definition/UnitBonusMinorStartingUnitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2323f60
const char * UnitBonusMinorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2323f60: lea    rax,[rip+0xb33723]        # 2e5768a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21a6a>
    0x2323f67: ret
    */
    xp2::unimplemented(0x2323f60);
}

// XP2 pending 0x2323f70
void UnitBonusMinorStartingUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    /* XP2 assembly
    0x2323f70: jmp    1f75f90 <GameCore::Definition::Unit::SetBonusMinorStartingUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>&&)@plt>
    */
    xp2::unimplemented(0x2323f70);
}

} // namespace xp2::GameCore::Definition
