#include "xp2/GameCore/Definition/UnitMandatoryObsoleteTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324370
const char * UnitMandatoryObsoleteTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324370: lea    rax,[rip+0xb33549]        # 2e578c0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21ca0>
    0x2324377: ret
    */
    xp2::unimplemented(0x2324370);
}

// XP2 pending 0x2324380
void UnitMandatoryObsoleteTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * mandatoryObsoleteTechReference) {
    /* XP2 assembly
    0x2324380: jmp    1e54c30 <GameCore::Definition::Unit::SetMandatoryObsoleteTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2324380);
}

} // namespace xp2::GameCore::Definition
