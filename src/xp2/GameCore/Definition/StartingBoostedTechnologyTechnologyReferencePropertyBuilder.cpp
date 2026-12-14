#include "xp2/GameCore/Definition/StartingBoostedTechnologyTechnologyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321180
const char * StartingBoostedTechnologyTechnologyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321180: lea    rax,[rip+0xb348ec]        # 2e55a73 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1fe53>
    0x2321187: ret
    */
    xp2::unimplemented(0x2321180);
}

// XP2 pending 0x2321190
void StartingBoostedTechnologyTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x2321190: jmp    1ebeb50 <GameCore::Definition::StartingBoostedTechnology::SetTechnologyReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2321190);
}

} // namespace xp2::GameCore::Definition
