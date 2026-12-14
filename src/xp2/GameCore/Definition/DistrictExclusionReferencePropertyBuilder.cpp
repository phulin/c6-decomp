#include "xp2/GameCore/Definition/DistrictExclusionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228e3a0
const char * DistrictExclusionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228e3a0: lea    rax,[rip+0xbbc153]        # 2e4a4fa <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x148da>
    0x228e3a7: ret
    */
    xp2::unimplemented(0x228e3a0);
}

// XP2 pending 0x228e430
void DistrictExclusionReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference) {
    /* XP2 assembly
    0x228e430: jmp    1f9a740 <GameCore::Definition::District::SetExclusionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>&&)@plt>
    */
    xp2::unimplemented(0x228e430);
}

} // namespace xp2::GameCore::Definition
