#include "xp2/GameCore/Definition/BonusMinorStartingUnitUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284200
const char * BonusMinorStartingUnitUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284200: lea    rax,[rip+0xbc1196]        # 2e4539d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf77d>
    0x2284207: ret
    */
    xp2::unimplemented(0x2284200);
}

// XP2 pending 0x2284210
void BonusMinorStartingUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2284210: jmp    1f99e30 <GameCore::Definition::BonusMinorStartingUnit::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2284210);
}

} // namespace xp2::GameCore::Definition
