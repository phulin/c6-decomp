#include "xp2/GameCore/Definition/ResourceStartBiasResourceCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x231fce0
const char * ResourceStartBiasResourceCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x231fce0: lea    rax,[rip+0xb348cc]        # 2e545b3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1e993>
    0x231fce7: ret
    */
    xp2::unimplemented(0x231fce0);
}

// XP2 pending 0x231fcf0
void ResourceStartBiasResourceCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    /* XP2 assembly
    0x231fcf0: jmp    1f31490 <GameCore::Definition::Resource::SetStartBiasResourceCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasResource>&&)@plt>
    */
    xp2::unimplemented(0x231fcf0);
}

} // namespace xp2::GameCore::Definition
