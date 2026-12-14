#include "xp2/GameCore/Definition/StartingBuildingDifficultyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23211e0
const char * StartingBuildingDifficultyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23211e0: lea    rax,[rip+0xb349d1]        # 2e55bb8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1ff98>
    0x23211e7: ret
    */
    xp2::unimplemented(0x23211e0);
}

// XP2 pending 0x23211f0
void StartingBuildingDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Difficulty * difficultyReference) {
    /* XP2 assembly
    0x23211f0: jmp    1fa3df0 <GameCore::Definition::StartingBuilding::SetDifficultyReference(GameCore::Definition::Difficulty const*)@plt>
    */
    xp2::unimplemented(0x23211f0);
}

} // namespace xp2::GameCore::Definition
