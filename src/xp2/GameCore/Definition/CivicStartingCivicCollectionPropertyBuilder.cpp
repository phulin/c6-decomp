#include "xp2/GameCore/Definition/CivicStartingCivicCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2289240
const char * CivicStartingCivicCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2289240: lea    rax,[rip+0xbbebf0]        # 2e47e37 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12217>
    0x2289247: ret
    */
    xp2::unimplemented(0x2289240);
}

// XP2 pending 0x22892d0
void CivicStartingCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection) {
    /* XP2 assembly
    0x22892d0: jmp    1e3d0f0 <GameCore::Definition::Civic::SetStartingCivicCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>&&)@plt>
    */
    xp2::unimplemented(0x22892d0);
}

} // namespace xp2::GameCore::Definition
