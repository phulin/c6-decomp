#include "xp2/GameCore/Definition/EmergencyAlliance_XP2ScoreSourcesPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2290870
const char * EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2290870: lea    rax,[rip+0xbbafc7]        # 2e4b83e <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15c1e>
    0x2290877: ret
    */
    xp2::unimplemented(0x2290870);
}

// XP2 pending 0x2290900
void EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && scoreSources) {
    /* XP2 assembly
    0x2290900: jmp    1f09b90 <GameCore::Definition::EmergencyAlliance_XP2::SetScoreSources(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>&&)@plt>
    */
    xp2::unimplemented(0x2290900);
}

} // namespace xp2::GameCore::Definition
