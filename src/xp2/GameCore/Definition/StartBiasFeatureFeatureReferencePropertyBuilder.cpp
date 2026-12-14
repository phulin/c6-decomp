#include "xp2/GameCore/Definition/StartBiasFeatureFeatureReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320fa0
const char * StartBiasFeatureFeatureReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320fa0: lea    rax,[rip+0xb344ba]        # 2e55461 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f841>
    0x2320fa7: ret
    */
    xp2::unimplemented(0x2320fa0);
}

// XP2 pending 0x2320fb0
void StartBiasFeatureFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2320fb0: jmp    1eb41d0 <GameCore::Definition::StartBiasFeature::SetFeatureReference(GameCore::Definition::Feature const*)@plt>
    */
    xp2::unimplemented(0x2320fb0);
}

} // namespace xp2::GameCore::Definition
