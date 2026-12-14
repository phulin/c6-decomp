#include "xp2/GameCore/Definition/EraCivicCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2290fd0
const char * EraCivicCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2290fd0: lea    rax,[rip+0xbbaa38]        # 2e4ba0f <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15def>
    0x2290fd7: ret
    */
    xp2::unimplemented(0x2290fd0);
}

// XP2 pending 0x2291010
void EraCivicCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::CivicReferenceCollection && civicCollectionReference) {
    /* XP2 assembly
    0x2291010: jmp    1efba90 <GameCore::Definition::Era::SetCivicCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>&&)@plt>
    */
    xp2::unimplemented(0x2291010);
}

} // namespace xp2::GameCore::Definition
