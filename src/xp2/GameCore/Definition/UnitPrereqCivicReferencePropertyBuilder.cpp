#include "xp2/GameCore/Definition/UnitPrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324430
const char * UnitPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324430: lea    rax,[rip+0xb33718]        # 2e57b4f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21f2f>
    0x2324437: ret
    */
    xp2::unimplemented(0x2324430);
}

// XP2 pending 0x2324440
void UnitPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2324440: jmp    1f96200 <GameCore::Definition::Unit::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2324440);
}

} // namespace xp2::GameCore::Definition
