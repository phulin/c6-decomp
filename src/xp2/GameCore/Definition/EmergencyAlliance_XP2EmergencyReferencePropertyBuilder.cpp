#include "xp2/GameCore/Definition/EmergencyAlliance_XP2EmergencyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2290840
const char * EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2290840: lea    rax,[rip+0xbbaf50]        # 2e4b797 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15b77>
    0x2290847: ret
    */
    xp2::unimplemented(0x2290840);
}

// XP2 pending 0x2290850
void EmergencyAlliance_XP2EmergencyReferencePropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, const GameCore::Definition::EmergencyAlliance * emergencyReference) {
    /* XP2 assembly
    0x2290850: jmp    1e888e0 <GameCore::Definition::EmergencyAlliance_XP2::SetEmergencyReference(GameCore::Definition::EmergencyAlliance const*)@plt>
    */
    xp2::unimplemented(0x2290850);
}

} // namespace xp2::GameCore::Definition
