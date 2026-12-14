#include "xp2/GameCore/Definition/EmergencyAllianceEmergencyTextBlockPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2290050
const char * EmergencyAllianceEmergencyTextBlockPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2290050: lea    rax,[rip+0xbbb4cb]        # 2e4b522 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15902>
    0x2290057: ret
    */
    xp2::unimplemented(0x2290050);
}

// XP2 pending 0x22900b0
void EmergencyAllianceEmergencyTextBlockPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyText * emergencyTextBlock) {
    /* XP2 assembly
    0x22900b0: jmp    1fb4a90 <GameCore::Definition::EmergencyAlliance::SetEmergencyTextBlock(GameCore::Definition::EmergencyText const*)@plt>
    */
    xp2::unimplemented(0x22900b0);
}

} // namespace xp2::GameCore::Definition
