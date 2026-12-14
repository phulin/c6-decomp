#include "xp2/GameCore/Definition/ResourceResourceProjectCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231fcb0
const char * ResourceResourceProjectCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fcb0: lea    rax,[rip+0xb3486d]        # 2e54524 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e904>
    0x231fcb7: ret
    */
    xp2::unimplemented(0x231fcb0);
}

// XP2 pending 0x231fcc0
void ResourceResourceProjectCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection) {
    /* XP2 assembly
    0x231fcc0: jmp    1f62c90 <GameCore::Definition::Resource::SetResourceProjectCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    */
    xp2::unimplemented(0x231fcc0);
}

} // namespace xp2::GameCore::Definition
