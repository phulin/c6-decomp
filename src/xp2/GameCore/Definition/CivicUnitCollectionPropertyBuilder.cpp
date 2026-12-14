#include "xp2/GameCore/Definition/CivicUnitCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22895c0
const char * CivicUnitCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x22895c0: lea    rax,[rip+0xbbe8f6]        # 2e47ebd <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x1229d>
    0x22895c7: ret
    */
    xp2::unimplemented(0x22895c0);
}

// XP2 pending 0x22895d0
void CivicUnitCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && unitCollection) {
    /* XP2 assembly
    0x22895d0: jmp    1f63260 <GameCore::Definition::Civic::SetUnitCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x22895d0);
}

} // namespace xp2::GameCore::Definition
