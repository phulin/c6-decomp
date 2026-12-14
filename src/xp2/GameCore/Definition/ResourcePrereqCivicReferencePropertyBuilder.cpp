#include "xp2/GameCore/Definition/ResourcePrereqCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231fc50
const char * ResourcePrereqCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fc50: lea    rax,[rip+0xb347a5]        # 2e543fc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e7dc>
    0x231fc57: ret
    */
    xp2::unimplemented(0x231fc50);
}

// XP2 pending 0x231fc60
void ResourcePrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x231fc60: jmp    1f6c0a0 <GameCore::Definition::Resource::SetPrereqCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x231fc60);
}

} // namespace xp2::GameCore::Definition
