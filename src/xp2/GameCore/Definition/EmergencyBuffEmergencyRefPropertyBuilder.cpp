#include "xp2/GameCore/Definition/EmergencyBuffEmergencyRefPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2290bf0
const char * EmergencyBuffEmergencyRefPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2290bf0: lea    rax,[rip+0xbbace9]        # 2e4b8e0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15cc0>
    0x2290bf7: ret
    */
    xp2::unimplemented(0x2290bf0);
}

// XP2 pending 0x2290c20
void EmergencyBuffEmergencyRefPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyBuff * emergencyBuff, const GameCore::Definition::EmergencyAlliance * emergencyRef) {
    /* XP2 assembly
    0x2290c20: jmp    1f68cd0 <GameCore::Definition::EmergencyBuff::SetEmergencyRef(GameCore::Definition::EmergencyAlliance const*)@plt>
    */
    xp2::unimplemented(0x2290c20);
}

} // namespace xp2::GameCore::Definition
