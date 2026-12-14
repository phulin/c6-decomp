#include "xp2/GameCore/Definition/UnitMandatoryObsoleteCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324340
const char * UnitMandatoryObsoleteCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324340: lea    rax,[rip+0xb334e3]        # 2e5782a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x21c0a>
    0x2324347: ret
    */
    xp2::unimplemented(0x2324340);
}

// XP2 pending 0x2324350
void UnitMandatoryObsoleteCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * mandatoryObsoleteCivicReference) {
    /* XP2 assembly
    0x2324350: jmp    1ede6a0 <GameCore::Definition::Unit::SetMandatoryObsoleteCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2324350);
}

} // namespace xp2::GameCore::Definition
