#include "xp2/GameCore/Definition/UnitObsoleteTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23243d0
const char * UnitObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23243d0: lea    rax,[rip+0xb33616]        # 2e579ed <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21dcd>
    0x23243d7: ret
    */
    xp2::unimplemented(0x23243d0);
}

// XP2 pending 0x23243e0
void UnitObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * obsoleteTechReference) {
    /* XP2 assembly
    0x23243e0: jmp    1e90f80 <GameCore::Definition::Unit::SetObsoleteTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x23243e0);
}

} // namespace xp2::GameCore::Definition
