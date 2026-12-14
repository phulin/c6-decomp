#include "xp2/GameCore/Definition/ImprovementInvalidAdjacentFeaturePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2297390
const char * ImprovementInvalidAdjacentFeaturePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2297390: lea    rax,[rip+0xbb7bac]        # 2e4ef43 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x19323>
    0x2297397: ret
    */
    xp2::unimplemented(0x2297390);
}

// XP2 pending 0x2297420
void ImprovementInvalidAdjacentFeaturePropertyBuilder::AssignProperty(GameCore::Definition::Improvement * improvement, GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature) {
    /* XP2 assembly
    0x2297420: jmp    1f411e0 <GameCore::Definition::Improvement::SetInvalidAdjacentFeature(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&&)@plt>
    */
    xp2::unimplemented(0x2297420);
}

} // namespace xp2::GameCore::Definition
