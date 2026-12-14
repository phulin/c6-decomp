#include "xp2/GameCore/Definition/DistrictRequiredFeaturesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228f550
const char * DistrictRequiredFeaturesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228f550: lea    rax,[rip+0xbbb465]        # 2e4a9bc <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14d9c>
    0x228f557: ret
    */
    xp2::unimplemented(0x228f550);
}

// XP2 pending 0x228f560
void DistrictRequiredFeaturesPropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::FeatureReferenceCollection && requiredFeatures) {
    /* XP2 assembly
    0x228f560: jmp    1dfe890 <GameCore::Definition::District::SetRequiredFeatures(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    xp2::unimplemented(0x228f560);
}

} // namespace xp2::GameCore::Definition
