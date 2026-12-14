#include "xp2/GameCore/Definition/ImprovementValidResourcesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2298280
const char * ImprovementValidResourcesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2298280: lea    rax,[rip+0xbb72b8]        # 2e4f53f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1991f>
    0x2298287: ret
    */
    xp2::unimplemented(0x2298280);
}

// XP2 pending 0x2298310
void ImprovementValidResourcesPropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources) {
    /* XP2 assembly
    0x2298310: jmp    1effb00 <GameCore::Definition::Improvement::SetValidResources(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>&&)@plt>
    */
    xp2::unimplemented(0x2298310);
}

} // namespace xp2::GameCore::Definition
