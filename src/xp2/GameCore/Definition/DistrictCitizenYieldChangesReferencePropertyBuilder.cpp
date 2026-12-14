#include "xp2/GameCore/Definition/DistrictCitizenYieldChangesReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228e020
const char * DistrictCitizenYieldChangesReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228e020: lea    rax,[rip+0xbbc432]        # 2e4a459 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14839>
    0x228e027: ret
    */
    xp2::unimplemented(0x228e020);
}

// XP2 pending 0x228e0b0
void DistrictCitizenYieldChangesReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    /* XP2 assembly
    0x228e0b0: jmp    1e138b0 <GameCore::Definition::District::SetCitizenYieldChangesReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>&&)@plt>
    */
    xp2::unimplemented(0x228e0b0);
}

} // namespace xp2::GameCore::Definition
