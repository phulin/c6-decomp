#include "xp2/GameCore/Definition/StartingBuildingEraReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321240
const char * StartingBuildingEraReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321240: lea    rax,[rip+0xb34aaf]        # 2e55cf6 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x200d6>
    0x2321247: ret
    */
    xp2::unimplemented(0x2321240);
}

// XP2 pending 0x2321250
void StartingBuildingEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321250: jmp    1e6a320 <GameCore::Definition::StartingBuilding::SetEraReference(GameCore::Definition::Era const*)@plt>
    */
    xp2::unimplemented(0x2321250);
}

} // namespace xp2::GameCore::Definition
