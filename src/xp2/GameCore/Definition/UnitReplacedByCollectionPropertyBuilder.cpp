#include "xp2/GameCore/Definition/UnitReplacedByCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2324520
const char * UnitReplacedByCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2324520: lea    rax,[rip+0xb3391c]        # 2e57e43 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x22223>
    0x2324527: ret
    */
    xp2::unimplemented(0x2324520);
}

// XP2 pending 0x23245b0
void UnitReplacedByCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection) {
    /* XP2 assembly
    0x23245b0: jmp    1f0c6f0 <GameCore::Definition::Unit::SetReplacedByCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>&&)@plt>
    */
    xp2::unimplemented(0x23245b0);
}

} // namespace xp2::GameCore::Definition
