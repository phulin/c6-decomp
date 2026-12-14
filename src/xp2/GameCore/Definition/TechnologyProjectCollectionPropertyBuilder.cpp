#include "xp2/GameCore/Definition/TechnologyProjectCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322720
const char * TechnologyProjectCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322720: lea    rax,[rip+0xb3433d]        # 2e56a64 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20e44>
    0x2322727: ret
    */
    xp2::unimplemented(0x2322720);
}

// XP2 pending 0x2322730
void TechnologyProjectCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::ProjectReferenceCollection && projectCollection) {
    /* XP2 assembly
    0x2322730: jmp    1f22fc0 <GameCore::Definition::Technology::SetProjectCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    */
    xp2::unimplemented(0x2322730);
}

} // namespace xp2::GameCore::Definition
