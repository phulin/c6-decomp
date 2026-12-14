#include "xp2/GameCore/Definition/Resource_TradeRouteYieldYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320580
const char * Resource_TradeRouteYieldYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320580: lea    rax,[rip+0xb3467f]        # 2e54c06 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1efe6>
    0x2320587: ret
    */
    xp2::unimplemented(0x2320580);
}

// XP2 pending 0x2320590
void Resource_TradeRouteYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Resource_TradeRouteYield * resource_TradeRouteYield, const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2320590: jmp    1e8c2e0 <GameCore::Definition::Resource_TradeRouteYield::SetYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2320590);
}

} // namespace xp2::GameCore::Definition
