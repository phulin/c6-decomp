#include "xp2/GameCore/Definition/BuildingCitizenYieldChangesReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284660
const char * BuildingCitizenYieldChangesReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284660: lea    rax,[rip+0xbc171b]        # 2e45d82 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x10162>
    0x2284667: ret
    */
    xp2::unimplemented(0x2284660);
}

// XP2 pending 0x22846f0
void BuildingCitizenYieldChangesReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    /* XP2 assembly
    0x22846f0: jmp    1e1a3a0 <GameCore::Definition::Building::SetCitizenYieldChangesReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>&&)@plt>
    */
    xp2::unimplemented(0x22846f0);
}

} // namespace xp2::GameCore::Definition
