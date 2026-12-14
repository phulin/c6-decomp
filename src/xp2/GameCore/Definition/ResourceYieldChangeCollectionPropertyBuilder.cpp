#include "xp2/GameCore/Definition/ResourceYieldChangeCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23200f0
const char * ResourceYieldChangeCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23200f0: lea    rax,[rip+0xb34758]        # 2e5484f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ec2f>
    0x23200f7: ret
    */
    xp2::unimplemented(0x23200f0);
}

// XP2 pending 0x2320180
void ResourceYieldChangeCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Resource * resource, GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    /* XP2 assembly
    0x2320180: jmp    1f464a0 <GameCore::Definition::Resource::SetYieldChangeCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Resource_YieldChange>&&)@plt>
    */
    xp2::unimplemented(0x2320180);
}

} // namespace xp2::GameCore::Definition
