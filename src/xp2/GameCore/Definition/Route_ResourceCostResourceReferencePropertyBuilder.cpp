#include "xp2/GameCore/Definition/Route_ResourceCostResourceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23209a0
const char * Route_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23209a0: lea    rax,[rip+0xb344ac]        # 2e54e53 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f233>
    0x23209a7: ret
    */
    xp2::unimplemented(0x23209a0);
}

// XP2 pending 0x23209c0
void Route_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Route_ResourceCost * route_ResourceCost, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23209c0: jmp    1e792b0 <GameCore::Definition::Route_ResourceCost::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x23209c0);
}

} // namespace xp2::GameCore::Definition
