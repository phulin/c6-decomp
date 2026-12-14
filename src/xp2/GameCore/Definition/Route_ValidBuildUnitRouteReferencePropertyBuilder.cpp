#include "xp2/GameCore/Definition/Route_ValidBuildUnitRouteReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320a60
const char * Route_ValidBuildUnitRouteReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320a60: lea    rax,[rip+0xb34523]        # 2e54f8a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f36a>
    0x2320a67: ret
    */
    xp2::unimplemented(0x2320a60);
}

// XP2 pending 0x2320a70
void Route_ValidBuildUnitRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ValidBuildUnit * route_ValidBuildUnit, const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320a70: jmp    1e99d20 <GameCore::Definition::Route_ValidBuildUnit::SetRouteReference(GameCore::Definition::Route const*)@plt>
    */
    xp2::unimplemented(0x2320a70);
}

} // namespace xp2::GameCore::Definition
