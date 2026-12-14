#include "xp2/GameCore/Definition/MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2299e40
const char * MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2299e40: lea    rax,[rip+0xbb750c]        # 2e51353 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1b733>
    0x2299e47: ret
    */
    xp2::unimplemented(0x2299e40);
}

// XP2 pending 0x2299e50
void MutuallyExclusiveBuildingMutuallyExclusiveBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveBuilding * mutuallyExclusiveBuilding, const GameCore::Definition::Building * mutuallyExclusiveBuildingReference) {
    /* XP2 assembly
    0x2299e50: jmp    1f09610 <GameCore::Definition::MutuallyExclusiveBuilding::SetMutuallyExclusiveBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x2299e50);
}

} // namespace xp2::GameCore::Definition
