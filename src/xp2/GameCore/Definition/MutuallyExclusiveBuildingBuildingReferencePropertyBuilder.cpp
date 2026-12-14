#include "xp2/GameCore/Definition/MutuallyExclusiveBuildingBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299df0
const char * MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299df0: lea    rax,[rip+0xbb74b9]        # 2e512b0 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b690>
    0x2299df7: ret
    */
    xp2::unimplemented(0x2299df0);
}

// XP2 pending 0x2299e20
void MutuallyExclusiveBuildingBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2299e20: jmp    1e6e520 <GameCore::Definition::MutuallyExclusiveBuilding::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x2299e20);
}

} // namespace xp2::GameCore::Definition
