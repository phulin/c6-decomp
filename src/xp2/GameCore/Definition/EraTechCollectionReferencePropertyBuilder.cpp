#include "xp2/GameCore/Definition/EraTechCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22924d0
const char * EraTechCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22924d0: lea    rax,[rip+0xbb9953]        # 2e4be2a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1620a>
    0x22924d7: ret
    */
    xp2::unimplemented(0x22924d0);
}

// XP2 pending 0x2292510
void EraTechCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::TechnologyReferenceCollection && techCollectionReference) {
    /* XP2 assembly
    0x2292510: jmp    1f089b0 <GameCore::Definition::Era::SetTechCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>&&)@plt>
    */
    xp2::unimplemented(0x2292510);
}

} // namespace xp2::GameCore::Definition
