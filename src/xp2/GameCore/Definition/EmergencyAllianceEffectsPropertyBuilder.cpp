#include "xp2/GameCore/Definition/EmergencyAllianceEffectsPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228fcb0
const char * EmergencyAllianceEffectsPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228fcb0: lea    rax,[rip+0xbbb7cd]        # 2e4b484 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15864>
    0x228fcb7: ret
    */
    xp2::unimplemented(0x228fcb0);
}

// XP2 pending 0x228fd60
void EmergencyAllianceEffectsPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyBuffReferenceCollection && effects) {
    /* XP2 assembly
    0x228fd60: jmp    1e02a10 <GameCore::Definition::EmergencyAlliance::SetEffects(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyBuff>&&)@plt>
    */
    xp2::unimplemented(0x228fd60);
}

} // namespace xp2::GameCore::Definition
