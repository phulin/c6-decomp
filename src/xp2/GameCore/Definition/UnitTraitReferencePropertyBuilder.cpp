#include "xp2/GameCore/Definition/UnitTraitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324900
const char * UnitTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324900: lea    rax,[rip+0xb336ee]        # 2e57ff5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x223d5>
    0x2324907: ret
    */
    xp2::unimplemented(0x2324900);
}

// XP2 pending 0x2324910
void UnitTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x2324910: jmp    1eb3010 <GameCore::Definition::Unit::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    xp2::unimplemented(0x2324910);
}

} // namespace xp2::GameCore::Definition
