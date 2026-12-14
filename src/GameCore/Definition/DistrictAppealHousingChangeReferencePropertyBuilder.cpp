#include "GameCore/Definition/DistrictAppealHousingChangeReferencePropertyBuilder.hpp"

namespace GameCore::Definition {

// XP2 pending 0x228d8f0
const char * DistrictAppealHousingChangeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x228d8f0: lea    rax,[rip+0xbbc993]        # 2e4a28a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1466a>
    0x228d8f7: ret
    */
    xp2::unimplemented(0x228d8f0);
}

// XP2 pending 0x228d980
void DistrictAppealHousingChangeReferencePropertyBuilder::AssignProperty(GameCore::Definition::District * district, GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference) {
    /* XP2 assembly
    0x228d980: jmp    1ef9d40 <GameCore::Definition::District::SetAppealHousingChangeReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>&&)@plt>
    */
    xp2::unimplemented(0x228d980);
}

} // namespace GameCore::Definition
