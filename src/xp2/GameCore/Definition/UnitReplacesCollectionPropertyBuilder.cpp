#include "xp2/GameCore/Definition/UnitReplacesCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23248a0
const char * UnitReplacesCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23248a0: lea    rax,[rip+0xb33629]        # 2e57ed0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x222b0>
    0x23248a7: ret
    */
    xp2::unimplemented(0x23248a0);
}

// XP2 pending 0x23248b0
void UnitReplacesCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection) {
    /* XP2 assembly
    0x23248b0: jmp    1ed4dc0 <GameCore::Definition::Unit::SetReplacesCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace>&&)@plt>
    */
    xp2::unimplemented(0x23248b0);
}

} // namespace xp2::GameCore::Definition
