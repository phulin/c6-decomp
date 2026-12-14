#include "xp2/GameCore/Definition/FeatureYieldChangesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22935b0
const char * FeatureYieldChangesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22935b0: lea    rax,[rip+0xbb93a0]        # 2e4c957 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16d37>
    0x22935b7: ret
    */
    xp2::unimplemented(0x22935b0);
}

// XP2 pending 0x2293640
void FeatureYieldChangesPropertyBuilder::AssignProperty(GameCore::Definition::Feature * feature, GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x2293640: jmp    1e9d440 <GameCore::Definition::Feature::SetYieldChanges(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>&&)@plt>
    */
    xp2::unimplemented(0x2293640);
}

} // namespace xp2::GameCore::Definition
