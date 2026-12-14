#include "xp2/GameCore/Definition/CivicPrereqCivicCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2288ec0
const char * CivicPrereqCivicCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2288ec0: lea    rax,[rip+0xbbeeec]        # 2e47db3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12193>
    0x2288ec7: ret
    */
    xp2::unimplemented(0x2288ec0);
}

// XP2 pending 0x2288f50
void CivicPrereqCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection) {
    /* XP2 assembly
    0x2288f50: jmp    1f60020 <GameCore::Definition::Civic::SetPrereqCivicCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>&&)@plt>
    */
    xp2::unimplemented(0x2288f50);
}

} // namespace xp2::GameCore::Definition
