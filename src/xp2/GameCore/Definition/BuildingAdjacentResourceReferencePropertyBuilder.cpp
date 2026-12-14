#include "xp2/GameCore/Definition/BuildingAdjacentResourceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2284630
const char * BuildingAdjacentResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2284630: lea    rax,[rip+0xbc16b1]        # 2e45ce8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x100c8>
    0x2284637: ret
    */
    xp2::unimplemented(0x2284630);
}

// XP2 pending 0x2284640
void BuildingAdjacentResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * building, const GameCore::Definition::Resource * adjacentResourceReference) {
    /* XP2 assembly
    0x2284640: jmp    1f2e310 <GameCore::Definition::Building::SetAdjacentResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x2284640);
}

} // namespace xp2::GameCore::Definition
