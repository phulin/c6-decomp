#include "xp2/GameCore/Definition/CivicMandatoryObsoleteCivicCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2288b40
const char * CivicMandatoryObsoleteCivicCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2288b40: lea    rax,[rip+0xbbf0d3]        # 2e47c1a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x11ffa>
    0x2288b47: ret
    */
    xp2::unimplemented(0x2288b40);
}

// XP2 pending 0x2288b50
void CivicMandatoryObsoleteCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection) {
    /* XP2 assembly
    0x2288b50: jmp    1e67530 <GameCore::Definition::Civic::SetMandatoryObsoleteCivicCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2288b50);
}

} // namespace xp2::GameCore::Definition
