#include "xp2/GameCore/Definition/EraStartingCivicCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2291a20
const char * EraStartingCivicCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2291a20: lea    rax,[rip+0xbba1f2]        # 2e4bc19 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x15ff9>
    0x2291a27: ret
    */
    xp2::unimplemented(0x2291a20);
}

// XP2 pending 0x2291a30
void EraStartingCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Era * era, GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection) {
    /* XP2 assembly
    0x2291a30: jmp    1e29da0 <GameCore::Definition::Era::SetStartingCivicCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>&&)@plt>
    */
    xp2::unimplemented(0x2291a30);
}

} // namespace xp2::GameCore::Definition
