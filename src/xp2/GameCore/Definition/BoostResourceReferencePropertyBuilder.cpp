#include "xp2/GameCore/Definition/BoostResourceReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22844a0
const char * BoostResourceReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22844a0: lea    rax,[rip+0xbc142e]        # 2e458d5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfcb5>
    0x22844a7: ret
    */
    xp2::unimplemented(0x22844a0);
}

// XP2 pending 0x22844b0
void BoostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x22844b0: jmp    1e9b620 <GameCore::Definition::Boost::SetResourceReference(GameCore::Definition::Resource const*)@plt>
    */
    xp2::unimplemented(0x22844b0);
}

} // namespace xp2::GameCore::Definition
