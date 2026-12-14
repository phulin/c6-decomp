#include "xp2/GameCore/Definition/MajorStartingUnitUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299850
const char * MajorStartingUnitUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299850: lea    rax,[rip+0xbb7596]        # 2e50ded <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b1cd>
    0x2299857: ret
    */
    xp2::unimplemented(0x2299850);
}

// XP2 pending 0x2299860
void MajorStartingUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::MajorStartingUnit * majorStartingUnit, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2299860: jmp    1efe280 <GameCore::Definition::MajorStartingUnit::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2299860);
}

} // namespace xp2::GameCore::Definition
