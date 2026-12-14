#include "xp2/GameCore/Definition/StartBiasFeatureCivilizationReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2320f70
const char * StartBiasFeatureCivilizationReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2320f70: lea    rax,[rip+0xb34440]        # 2e553b7 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1f797>
    0x2320f77: ret
    */
    xp2::unimplemented(0x2320f70);
}

// XP2 pending 0x2320f80
void StartBiasFeatureCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Civilization * civilizationReference) {
    /* XP2 assembly
    0x2320f80: jmp    1f85aa0 <GameCore::Definition::StartBiasFeature::SetCivilizationReference(GameCore::Definition::Civilization const*)@plt>
    */
    xp2::unimplemented(0x2320f80);
}

} // namespace xp2::GameCore::Definition
