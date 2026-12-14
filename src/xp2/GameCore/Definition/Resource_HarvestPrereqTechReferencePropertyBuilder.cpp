#include "xp2/GameCore/Definition/Resource_HarvestPrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320520
const char * Resource_HarvestPrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320520: lea    rax,[rip+0xb345a9]        # 2e54ad0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1eeb0>
    0x2320527: ret
    */
    xp2::unimplemented(0x2320520);
}

// XP2 pending 0x2320530
void Resource_HarvestPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_Harvest * resource_Harvest, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2320530: jmp    1f0b5d0 <GameCore::Definition::Resource_Harvest::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2320530);
}

} // namespace xp2::GameCore::Definition
