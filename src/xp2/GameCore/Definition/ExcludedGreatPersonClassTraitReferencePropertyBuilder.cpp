#include "xp2/GameCore/Definition/ExcludedGreatPersonClassTraitReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22928a0
const char * ExcludedGreatPersonClassTraitReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22928a0: lea    rax,[rip+0xbb9731]        # 2e4bfd8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x163b8>
    0x22928a7: ret
    */
    xp2::unimplemented(0x22928a0);
}

// XP2 pending 0x22928e0
void ExcludedGreatPersonClassTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedGreatPersonClass * excludedGreatPersonClass, const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x22928e0: jmp    1f61a60 <GameCore::Definition::ExcludedGreatPersonClass::SetTraitReference(GameCore::Definition::Trait const*)@plt>
    */
    xp2::unimplemented(0x22928e0);
}

} // namespace xp2::GameCore::Definition
