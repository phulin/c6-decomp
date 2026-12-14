#include "xp2/GameCore/Definition/ResourceTradeRouteYieldChangesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231fd40
const char * ResourceTradeRouteYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fd40: lea    rax,[rip+0xb34992]        # 2e546d9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1eab9>
    0x231fd47: ret
    */
    xp2::unimplemented(0x231fd40);
}

// XP2 pending 0x231fdd0
void ResourceTradeRouteYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    /* XP2 assembly
    0x231fdd0: jmp    1f34520 <GameCore::Definition::Resource::SetTradeRouteYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_TradeRouteYield>&&)@plt>
    */
    xp2::unimplemented(0x231fdd0);
}

} // namespace xp2::GameCore::Definition
