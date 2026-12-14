#include "xp2/GameCore/Definition/StartingCivicCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321270
const char * StartingCivicCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321270: lea    rax,[rip+0xb34b0a]        # 2e55d81 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20161>
    0x2321277: ret
    */
    xp2::unimplemented(0x2321270);
}

// XP2 pending 0x2321280
void StartingCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2321280: jmp    1f5dc30 <GameCore::Definition::StartingCivic::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x2321280);
}

} // namespace xp2::GameCore::Definition
