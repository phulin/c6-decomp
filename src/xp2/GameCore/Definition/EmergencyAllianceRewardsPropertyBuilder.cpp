#include "xp2/GameCore/Definition/EmergencyAllianceRewardsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2290170
const char * EmergencyAllianceRewardsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2290170: lea    rax,[rip+0xbbb4e8]        # 2e4b65f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15a3f>
    0x2290177: ret
    */
    xp2::unimplemented(0x2290170);
}

// XP2 pending 0x2290200
void EmergencyAllianceRewardsPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyRewardReferenceCollection && rewards) {
    /* XP2 assembly
    0x2290200: jmp    1efdfe0 <GameCore::Definition::EmergencyAlliance::SetRewards(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>&&)@plt>
    */
    xp2::unimplemented(0x2290200);
}

} // namespace xp2::GameCore::Definition
