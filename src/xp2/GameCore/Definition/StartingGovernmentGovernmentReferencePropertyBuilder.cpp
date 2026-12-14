#include "xp2/GameCore/Definition/StartingGovernmentGovernmentReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321300
const char * StartingGovernmentGovernmentReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321300: lea    rax,[rip+0xb34c1d]        # 2e55f24 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20304>
    0x2321307: ret
    */
    xp2::unimplemented(0x2321300);
}

// XP2 pending 0x2321310
void StartingGovernmentGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Government * governmentReference) {
    /* XP2 assembly
    0x2321310: jmp    1ed4ca0 <GameCore::Definition::StartingGovernment::SetGovernmentReference(GameCore::Definition::Government const*)@plt>
    */
    xp2::unimplemented(0x2321310);
}

} // namespace xp2::GameCore::Definition
