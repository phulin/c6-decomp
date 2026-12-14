#include "xp2/GameCore/Definition/BoostCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284380
const char * BoostCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284380: lea    rax,[rip+0xbc12fa]        # 2e45681 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfa61>
    0x2284387: ret
    */
    xp2::unimplemented(0x2284380);
}

// XP2 pending 0x2284390
void BoostCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2284390: jmp    1ee29d0 <GameCore::Definition::Boost::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2284390);
}

} // namespace xp2::GameCore::Definition
