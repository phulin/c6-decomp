#include "xp2/GameCore/Definition/BoostDistrictReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22843b0
const char * BoostDistrictReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22843b0: lea    rax,[rip+0xbc1354]        # 2e4570b <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xfaeb>
    0x22843b7: ret
    */
    xp2::unimplemented(0x22843b0);
}

// XP2 pending 0x22843c0
void BoostDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * boost, const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x22843c0: jmp    1e63620 <GameCore::Definition::Boost::SetDistrictReference(GameCore::Definition::District const*)@plt>
    */
    xp2::unimplemented(0x22843c0);
}

} // namespace xp2::GameCore::Definition
