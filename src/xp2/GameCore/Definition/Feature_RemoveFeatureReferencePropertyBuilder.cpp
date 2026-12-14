#include "xp2/GameCore/Definition/Feature_RemoveFeatureReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2293980
const char * Feature_RemoveFeatureReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293980: lea    rax,[rip+0xbb9100]        # 2e4ca87 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x16e67>
    0x2293987: ret
    */
    xp2::unimplemented(0x2293980);
}

// XP2 pending 0x22939b0
void Feature_RemoveFeatureReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x22939b0: jmp    1e5e510 <GameCore::Definition::Feature_Remove::SetFeatureReference(GameCore::Definition::Feature const*)@plt>
    */
    xp2::unimplemented(0x22939b0);
}

} // namespace xp2::GameCore::Definition
