#include "xp2/GameCore/Definition/GreatPersonClassExclusionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2295b90
const char * GreatPersonClassExclusionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2295b90: lea    rax,[rip+0xbb7f82]        # 2e4db19 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x17ef9>
    0x2295b97: ret
    */
    xp2::unimplemented(0x2295b90);
}

// XP2 pending 0x2295c20
void GreatPersonClassExclusionReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * greatPersonClass, GameCore::Definition::ExcludedGreatPersonClassReferenceCollection && exclusionReference) {
    /* XP2 assembly
    0x2295c20: jmp    1e3eaf0 <GameCore::Definition::GreatPersonClass::SetExclusionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedGreatPersonClass>&&)@plt>
    */
    xp2::unimplemented(0x2295c20);
}

} // namespace xp2::GameCore::Definition
