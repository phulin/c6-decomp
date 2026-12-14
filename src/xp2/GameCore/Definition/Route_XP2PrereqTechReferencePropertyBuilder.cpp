#include "xp2/GameCore/Definition/Route_XP2PrereqTechReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320ac0
const char * Route_XP2PrereqTechReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320ac0: lea    rax,[rip+0xb345f2]        # 2e550b9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f499>
    0x2320ac7: ret
    */
    xp2::unimplemented(0x2320ac0);
}

// XP2 pending 0x2320ae0
void Route_XP2PrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2320ae0: jmp    1e8d000 <GameCore::Definition::Route_XP2::SetPrereqTechReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x2320ae0);
}

} // namespace xp2::GameCore::Definition
