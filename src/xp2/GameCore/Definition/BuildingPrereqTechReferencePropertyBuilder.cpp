#include "xp2/GameCore/Definition/BuildingPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2285840
const char * BuildingPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285840: lea    rax,[rip+0xbc0b14]        # 2e4635b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1073b>
    0x2285847: ret
    */
    xp2::unimplemented(0x2285840);
}

// XP2 pending 0x2285850
void BuildingPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2285850: jmp    1e841f0 <GameCore::Definition::Building::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2285850);
}

} // namespace xp2::GameCore::Definition
