#include "xp2/GameCore/Definition/DiplomaticVisibilitySourceTraitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228cd30
const char * DiplomaticVisibilitySourceTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228cd30: lea    rax,[rip+0xbbd14c]        # 2e49e83 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14263>
    0x228cd37: ret
    */
    xp2::unimplemented(0x228cd30);
}

// XP2 pending 0x228cd40
void DiplomaticVisibilitySourceTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource * diplomaticVisibilitySource, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x228cd40: jmp    1f514c0 <GameCore::Definition::DiplomaticVisibilitySource::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    xp2::unimplemented(0x228cd40);
}

} // namespace xp2::GameCore::Definition
