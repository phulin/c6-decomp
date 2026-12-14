#include "xp2/GameCore/Definition/ResourceImprovementCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231fc20
const char * ResourceImprovementCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fc20: lea    rax,[rip+0xb34736]        # 2e5435d <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e73d>
    0x231fc27: ret
    */
    xp2::unimplemented(0x231fc20);
}

// XP2 pending 0x231fc30
void ResourceImprovementCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection) {
    /* XP2 assembly
    0x231fc30: jmp    1f5eba0 <GameCore::Definition::Resource::SetImprovementCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>&&)@plt>
    */
    xp2::unimplemented(0x231fc30);
}

} // namespace xp2::GameCore::Definition
