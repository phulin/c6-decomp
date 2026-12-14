#include "xp2/GameCore/Definition/EmergencyAllianceGoalTextBlockPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22900e0
const char * EmergencyAllianceGoalTextBlockPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22900e0: lea    rax,[rip+0xbbb4d8]        # 2e4b5bf <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1599f>
    0x22900e7: ret
    */
    xp2::unimplemented(0x22900e0);
}

// XP2 pending 0x2290140
void EmergencyAllianceGoalTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyGoalText * goalTextBlock) {
    /* XP2 assembly
    0x2290140: jmp    1e06370 <GameCore::Definition::EmergencyAlliance::SetGoalTextBlock(GameCore::Definition::EmergencyGoalText const*)@plt>
    */
    xp2::unimplemented(0x2290140);
}

} // namespace xp2::GameCore::Definition
