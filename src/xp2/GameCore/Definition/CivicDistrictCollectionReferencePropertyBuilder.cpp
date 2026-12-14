#include "xp2/GameCore/Definition/CivicDistrictCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22880f0
const char * CivicDistrictCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22880f0: lea    rax,[rip+0xbbf8fe]        # 2e479f5 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11dd5>
    0x22880f7: ret
    */
    xp2::unimplemented(0x22880f0);
}

// XP2 pending 0x2288130
void CivicDistrictCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference) {
    /* XP2 assembly
    0x2288130: jmp    1ee7cf0 <GameCore::Definition::Civic::SetDistrictCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>&&)@plt>
    */
    xp2::unimplemented(0x2288130);
}

} // namespace xp2::GameCore::Definition
