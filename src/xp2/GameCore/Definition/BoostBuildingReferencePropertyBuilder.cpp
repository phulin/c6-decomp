#include "xp2/GameCore/Definition/BoostBuildingReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284350
const char * BoostBuildingReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284350: lea    rax,[rip+0xbc1297]        # 2e455ee <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf9ce>
    0x2284357: ret
    */
    xp2::unimplemented(0x2284350);
}

// XP2 pending 0x2284360
void BoostBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2284360: jmp    1ed06d0 <GameCore::Definition::Boost::SetBuildingReference(GameCore::Definition::Building const*)@plt>
    */
    xp2::unimplemented(0x2284360);
}

} // namespace xp2::GameCore::Definition
