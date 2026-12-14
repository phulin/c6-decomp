#include "xp2/GameCore/Definition/BoostTechnologyReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22844d0
const char * BoostTechnologyReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22844d0: lea    rax,[rip+0xbc1491]        # 2e45968 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfd48>
    0x22844d7: ret
    */
    xp2::unimplemented(0x22844d0);
}

// XP2 pending 0x22844e0
void BoostTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x22844e0: jmp    1ee9210 <GameCore::Definition::Boost::SetTechnologyReference(GameCore::Definition::Technology const*)@plt>
    */
    xp2::unimplemented(0x22844e0);
}

} // namespace xp2::GameCore::Definition
