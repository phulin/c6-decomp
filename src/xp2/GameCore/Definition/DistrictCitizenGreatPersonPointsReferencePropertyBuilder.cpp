#include "xp2/GameCore/Definition/DistrictCitizenGreatPersonPointsReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x228dca0
const char * DistrictCitizenGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228dca0: lea    rax,[rip+0xbbc70c]        # 2e4a3b3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x14793>
    0x228dca7: ret
    */
    xp2::unimplemented(0x228dca0);
}

// XP2 pending 0x228dd30
void DistrictCitizenGreatPersonPointsReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference) {
    /* XP2 assembly
    0x228dd30: jmp    1f0a930 <GameCore::Definition::District::SetCitizenGreatPersonPointsReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&&)@plt>
    */
    xp2::unimplemented(0x228dd30);
}

} // namespace xp2::GameCore::Definition
