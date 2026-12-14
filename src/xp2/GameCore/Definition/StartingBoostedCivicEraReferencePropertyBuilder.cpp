#include "xp2/GameCore/Definition/StartingBoostedCivicEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321120
const char * StartingBoostedCivicEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321120: lea    rax,[rip+0xb34828]        # 2e5594f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fd2f>
    0x2321127: ret
    */
    xp2::unimplemented(0x2321120);
}

// XP2 pending 0x2321130
void StartingBoostedCivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321130: jmp    1f7bc30 <GameCore::Definition::StartingBoostedCivic::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2321130);
}

} // namespace xp2::GameCore::Definition
