#include "xp2/GameCore/Definition/TechnologyPrereqTechCollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x23223a0
const char * TechnologyPrereqTechCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x23223a0: lea    rax,[rip+0xb34624]        # 2e569cb <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x20dab>
    0x23223a7: ret
    */
    xp2::unimplemented(0x23223a0);
}

// XP2 pending 0x2322430
void TechnologyPrereqTechCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection) {
    /* XP2 assembly
    0x2322430: jmp    1f42560 <GameCore::Definition::Technology::SetPrereqTechCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>&&)@plt>
    */
    xp2::unimplemented(0x2322430);
}

} // namespace xp2::GameCore::Definition
