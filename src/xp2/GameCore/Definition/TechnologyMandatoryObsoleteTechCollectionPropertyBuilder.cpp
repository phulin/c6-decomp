#include "xp2/GameCore/Definition/TechnologyMandatoryObsoleteTechCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2322310
const char * TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2322310: lea    rax,[rip+0xb344fd]        # 2e56814 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20bf4>
    0x2322317: ret
    */
    xp2::unimplemented(0x2322310);
}

// XP2 pending 0x2322320
void TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection) {
    /* XP2 assembly
    0x2322320: jmp    1e33fb0 <GameCore::Definition::Technology::SetMandatoryObsoleteTechCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    xp2::unimplemented(0x2322320);
}

} // namespace xp2::GameCore::Definition
