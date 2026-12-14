#include "xp2/GameCore/Definition/BonusMinorStartingUnitEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284170
const char * BonusMinorStartingUnitEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284170: lea    rax,[rip+0xbc1195]        # 2e4530c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf6ec>
    0x2284177: ret
    */
    xp2::unimplemented(0x2284170);
}

// XP2 pending 0x22841d0
void BonusMinorStartingUnitEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::BonusMinorStartingUnit * bonusMinorStartingUnit, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x22841d0: jmp    1efebf0 <GameCore::Definition::BonusMinorStartingUnit::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x22841d0);
}

} // namespace xp2::GameCore::Definition
