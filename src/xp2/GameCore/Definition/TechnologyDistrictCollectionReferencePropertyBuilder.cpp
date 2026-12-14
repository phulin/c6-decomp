#include "xp2/GameCore/Definition/TechnologyDistrictCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321f30
const char * TechnologyDistrictCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321f30: lea    rax,[rip+0xb34600]        # 2e56537 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20917>
    0x2321f37: ret
    */
    xp2::unimplemented(0x2321f30);
}

// XP2 pending 0x2321f40
void TechnologyDistrictCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::DistrictReferenceCollection && districtCollectionReference) {
    /* XP2 assembly
    0x2321f40: jmp    1faff90 <GameCore::Definition::Technology::SetDistrictCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>&&)@plt>
    */
    xp2::unimplemented(0x2321f40);
}

} // namespace xp2::GameCore::Definition
