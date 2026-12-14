#include "xp2/GameCore/Definition/Route_ValidBuildUnitUnitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320a90
const char * Route_ValidBuildUnitUnitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320a90: lea    rax,[rip+0xb3458c]        # 2e55023 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f403>
    0x2320a97: ret
    */
    xp2::unimplemented(0x2320a90);
}

// XP2 pending 0x2320aa0
void Route_ValidBuildUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2320aa0: jmp    1e25b20 <GameCore::Definition::Route_ValidBuildUnit::SetUnitReference(GameCore::Definition::Unit const*)@plt>
    */
    xp2::unimplemented(0x2320aa0);
}

} // namespace xp2::GameCore::Definition
