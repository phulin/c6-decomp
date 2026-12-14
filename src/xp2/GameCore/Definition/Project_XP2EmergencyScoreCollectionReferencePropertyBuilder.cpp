#include "xp2/GameCore/Definition/Project_XP2EmergencyScoreCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x229bdc0
const char * Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x229bdc0: lea    rax,[rip+0xbb7489]        # 2e53250 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1d630>
    0x229bdc7: ret
    */
    xp2::unimplemented(0x229bdc0);
}

// XP2 pending 0x229bdd0
void Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference) {
    /* XP2 assembly
    0x229bdd0: jmp    1f30520 <GameCore::Definition::Project_XP2::SetEmergencyScoreCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource>&&)@plt>
    */
    xp2::unimplemented(0x229bdd0);
}

} // namespace xp2::GameCore::Definition
