#include "xp2/GameCore/Definition/Unit_XP2ResourceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23257d0
const char * Unit_XP2ResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23257d0: lea    rax,[rip+0xb335e2]        # 2e58db9 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x23199>
    0x23257d7: ret
    */
    xp2::unimplemented(0x23257d0);
}

// XP2 pending 0x23257f0
void Unit_XP2ResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit_XP2 * unit_XP2, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x23257f0: jmp    1e68a40 <GameCore::Definition::Unit_XP2::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x23257f0);
}

} // namespace xp2::GameCore::Definition
