#include "xp2/GameCore/Definition/TechnologyObsoleteTechCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322340
const char * TechnologyObsoleteTechCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322340: lea    rax,[rip+0xb34565]        # 2e568ac <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20c8c>
    0x2322347: ret
    */
    xp2::unimplemented(0x2322340);
}

// XP2 pending 0x2322350
void TechnologyObsoleteTechCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection) {
    /* XP2 assembly
    0x2322350: jmp    1e7e8d0 <GameCore::Definition::Technology::SetObsoleteTechCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2322350);
}

} // namespace xp2::GameCore::Definition
