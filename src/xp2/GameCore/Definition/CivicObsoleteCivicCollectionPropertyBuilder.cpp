#include "xp2/GameCore/Definition/CivicObsoleteCivicCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2288b70
const char * CivicObsoleteCivicCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2288b70: lea    rax,[rip+0xbbf131]        # 2e47ca8 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x12088>
    0x2288b77: ret
    */
    xp2::unimplemented(0x2288b70);
}

// XP2 pending 0x2288b80
void CivicObsoleteCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection) {
    /* XP2 assembly
    0x2288b80: jmp    1ea4150 <GameCore::Definition::Civic::SetObsoleteCivicCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2288b80);
}

} // namespace xp2::GameCore::Definition
