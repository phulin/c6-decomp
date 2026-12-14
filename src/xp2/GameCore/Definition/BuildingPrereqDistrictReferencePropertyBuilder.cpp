#include "xp2/GameCore/Definition/BuildingPrereqDistrictReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2285810
const char * BuildingPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285810: lea    rax,[rip+0xbc0aac]        # 2e462c3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x106a3>
    0x2285817: ret
    */
    xp2::unimplemented(0x2285810);
}

// XP2 pending 0x2285820
void BuildingPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::District * prereqDistrictReference) {
    /* XP2 assembly
    0x2285820: jmp    1ed88c0 <GameCore::Definition::Building::SetPrereqDistrictReference(GameCore::Definition::District const*)@plt>
    */
    xp2::unimplemented(0x2285820);
}

} // namespace xp2::GameCore::Definition
