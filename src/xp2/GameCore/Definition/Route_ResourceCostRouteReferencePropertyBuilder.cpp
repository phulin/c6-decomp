#include "xp2/GameCore/Definition/Route_ResourceCostRouteReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23209e0
const char * Route_ResourceCostRouteReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23209e0: lea    rax,[rip+0xb3450c]        # 2e54ef3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f2d3>
    0x23209e7: ret
    */
    xp2::unimplemented(0x23209e0);
}

// XP2 pending 0x2320a40
void Route_ResourceCostRouteReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320a40: jmp    1f8b520 <GameCore::Definition::Route_ResourceCost::SetRouteReference(GameCore::Definition::Route const*)@plt>
    */
    xp2::unimplemented(0x2320a40);
}

} // namespace xp2::GameCore::Definition
