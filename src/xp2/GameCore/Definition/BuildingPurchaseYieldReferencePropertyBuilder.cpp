#include "xp2/GameCore/Definition/BuildingPurchaseYieldReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2285870
const char * BuildingPurchaseYieldReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2285870: lea    rax,[rip+0xbc0b7d]        # 2e463f4 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x107d4>
    0x2285877: ret
    */
    xp2::unimplemented(0x2285870);
}

// XP2 pending 0x2285880
void BuildingPurchaseYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Yield * purchaseYieldReference) {
    /* XP2 assembly
    0x2285880: jmp    1f9dab0 <GameCore::Definition::Building::SetPurchaseYieldReference(GameCore::Definition::Yield const*)@plt>
    */
    xp2::unimplemented(0x2285880);
}

} // namespace xp2::GameCore::Definition
