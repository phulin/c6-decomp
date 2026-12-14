#include "xp2/GameCore/Definition/DistrictGreatPersonPointsReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228e720
const char * DistrictGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228e720: lea    rax,[rip+0xbbbe69]        # 2e4a590 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14970>
    0x228e727: ret
    */
    xp2::unimplemented(0x228e720);
}

// XP2 pending 0x228e7b0
void DistrictGreatPersonPointsReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    /* XP2 assembly
    0x228e7b0: jmp    1f98000 <GameCore::Definition::District::SetGreatPersonPointsReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>&&)@plt>
    */
    xp2::unimplemented(0x228e7b0);
}

} // namespace xp2::GameCore::Definition
