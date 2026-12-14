#include "xp2/GameCore/Definition/DiscussionEmergencyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228d150
const char * DiscussionEmergencyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228d150: lea    rax,[rip+0xbbcf0f]        # 2e4a066 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14446>
    0x228d157: ret
    */
    xp2::unimplemented(0x228d150);
}

// XP2 pending 0x228d1b0
void DiscussionEmergencyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Discussion * discussion, const GameCore::Definition::EmergencyAlliance * emergencyReference) {
    /* XP2 assembly
    0x228d1b0: jmp    1f41870 <GameCore::Definition::Discussion::SetEmergencyReference(GameCore::Definition::EmergencyAlliance const*)@plt>
    */
    xp2::unimplemented(0x228d1b0);
}

} // namespace xp2::GameCore::Definition
