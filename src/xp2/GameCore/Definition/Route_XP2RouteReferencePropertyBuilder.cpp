#include "xp2/GameCore/Definition/Route_XP2RouteReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320b00
const char * Route_XP2RouteReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320b00: lea    rax,[rip+0xb3464c]        # 2e55153 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f533>
    0x2320b07: ret
    */
    xp2::unimplemented(0x2320b00);
}

// XP2 pending 0x2320b10
void Route_XP2RouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_XP2 * route_XP2, const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320b10: jmp    1e46150 <GameCore::Definition::Route_XP2::SetRouteReference(GameCore::Definition::Route const*)@plt>
    */
    xp2::unimplemented(0x2320b10);
}

} // namespace xp2::GameCore::Definition
