#include "xp2/GameCore/Definition/DistrictTradeRouteYieldChangesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228f5b0
const char * DistrictTradeRouteYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228f5b0: lea    rax,[rip+0xbbb572]        # 2e4ab29 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14f09>
    0x228f5b7: ret
    */
    xp2::unimplemented(0x228f5b0);
}

// XP2 pending 0x228f640
void DistrictTradeRouteYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    /* XP2 assembly
    0x228f640: jmp    1edf2d0 <GameCore::Definition::District::SetTradeRouteYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>&&)@plt>
    */
    xp2::unimplemented(0x228f640);
}

} // namespace xp2::GameCore::Definition
