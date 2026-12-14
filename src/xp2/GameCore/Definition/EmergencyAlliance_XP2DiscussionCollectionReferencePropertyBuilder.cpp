#include "xp2/GameCore/Definition/EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22904f0
const char * EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22904f0: lea    rax,[rip+0xbbb208]        # 2e4b6ff <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15adf>
    0x22904f7: ret
    */
    xp2::unimplemented(0x22904f0);
}

// XP2 pending 0x2290560
void EmergencyAlliance_XP2DiscussionCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, GameCore::Definition::DiscussionReferenceCollection && discussionCollectionReference) {
    /* XP2 assembly
    0x2290560: jmp    1e818e0 <GameCore::Definition::EmergencyAlliance_XP2::SetDiscussionCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>&&)@plt>
    */
    xp2::unimplemented(0x2290560);
}

} // namespace xp2::GameCore::Definition
