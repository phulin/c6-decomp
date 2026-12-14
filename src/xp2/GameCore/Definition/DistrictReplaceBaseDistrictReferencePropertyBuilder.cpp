#include "xp2/GameCore/Definition/DistrictReplaceBaseDistrictReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228f990
const char * DistrictReplaceBaseDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228f990: lea    rax,[rip+0xbbb395]        # 2e4ad2c <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1510c>
    0x228f997: ret
    */
    xp2::unimplemented(0x228f990);
}

// XP2 pending 0x228f9c0
void DistrictReplaceBaseDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * baseDistrictReference) {
    /* XP2 assembly
    0x228f9c0: jmp    1f586c0 <GameCore::Definition::DistrictReplace::SetBaseDistrictReference(GameCore::Definition::District const*)@plt>
    */
    xp2::unimplemented(0x228f9c0);
}

} // namespace xp2::GameCore::Definition
