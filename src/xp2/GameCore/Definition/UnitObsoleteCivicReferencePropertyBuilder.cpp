#include "xp2/GameCore/Definition/UnitObsoleteCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23243a0
const char * UnitObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23243a0: lea    rax,[rip+0xb335b9]        # 2e57960 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21d40>
    0x23243a7: ret
    */
    xp2::unimplemented(0x23243a0);
}

// XP2 pending 0x23243b0
void UnitObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * obsoleteCivicReference) {
    /* XP2 assembly
    0x23243b0: jmp    1ec7010 <GameCore::Definition::Unit::SetObsoleteCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x23243b0);
}

} // namespace xp2::GameCore::Definition
