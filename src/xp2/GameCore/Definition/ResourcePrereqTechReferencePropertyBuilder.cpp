#include "xp2/GameCore/Definition/ResourcePrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231fc80
const char * ResourcePrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fc80: lea    rax,[rip+0xb34804]        # 2e5448b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e86b>
    0x231fc87: ret
    */
    xp2::unimplemented(0x231fc80);
}

// XP2 pending 0x231fc90
void ResourcePrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x231fc90: jmp    1f599d0 <GameCore::Definition::Resource::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x231fc90);
}

} // namespace xp2::GameCore::Definition
