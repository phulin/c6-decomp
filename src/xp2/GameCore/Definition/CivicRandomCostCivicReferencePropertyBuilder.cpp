#include "xp2/GameCore/Definition/CivicRandomCostCivicReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2289670
const char * CivicRandomCostCivicReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2289670: lea    rax,[rip+0xbbe9e7]        # 2e4805e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1243e>
    0x2289677: ret
    */
    xp2::unimplemented(0x2289670);
}

// XP2 pending 0x22896b0
void CivicRandomCostCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicRandomCost * civicRandomCost, const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x22896b0: jmp    1f02290 <GameCore::Definition::CivicRandomCost::SetCivicReference(GameCore::Definition::Civic const*)@plt>
    */
    xp2::unimplemented(0x22896b0);
}

} // namespace xp2::GameCore::Definition
