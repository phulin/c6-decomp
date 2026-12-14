#include "xp2/GameCore/Definition/StartingBoostedCivicCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23210f0
const char * StartingBoostedCivicCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23210f0: lea    rax,[rip+0xb347c3]        # 2e558ba <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fc9a>
    0x23210f7: ret
    */
    xp2::unimplemented(0x23210f0);
}

// XP2 pending 0x2321100
void StartingBoostedCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2321100: jmp    1e0c4d0 <GameCore::Definition::StartingBoostedCivic::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2321100);
}

} // namespace xp2::GameCore::Definition
