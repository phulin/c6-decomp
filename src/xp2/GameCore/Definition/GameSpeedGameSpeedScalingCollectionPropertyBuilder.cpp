#include "xp2/GameCore/Definition/GameSpeedGameSpeedScalingCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2293a50
const char * GameSpeedGameSpeedScalingCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2293a50: lea    rax,[rip+0xbb91f4]        # 2e4cc4b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1702b>
    0x2293a57: ret
    */
    xp2::unimplemented(0x2293a50);
}

// XP2 pending 0x2293b10
void GameSpeedGameSpeedScalingCollectionPropertyBuilder::AssignProperty(GameCore::Definition::GameSpeed * gameSpeed, GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection) {
    /* XP2 assembly
    0x2293b10: jmp    1e9b200 <GameCore::Definition::GameSpeed::SetGameSpeedScalingCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>&&)@plt>
    */
    xp2::unimplemented(0x2293b10);
}

} // namespace xp2::GameCore::Definition
