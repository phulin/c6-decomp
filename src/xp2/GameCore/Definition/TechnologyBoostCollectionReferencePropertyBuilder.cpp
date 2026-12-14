#include "xp2/GameCore/Definition/TechnologyBoostCollectionReferencePropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2321ed0
const char * TechnologyBoostCollectionReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2321ed0: lea    rax,[rip+0xb3453d]        # 2e56414 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x207f4>
    0x2321ed7: ret
    */
    xp2::unimplemented(0x2321ed0);
}

// XP2 pending 0x2321ee0
void TechnologyBoostCollectionReferencePropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::BoostReferenceCollection && boostCollectionReference) {
    /* XP2 assembly
    0x2321ee0: jmp    1f52e70 <GameCore::Definition::Technology::SetBoostCollectionReference(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>&&)@plt>
    */
    xp2::unimplemented(0x2321ee0);
}

} // namespace xp2::GameCore::Definition
