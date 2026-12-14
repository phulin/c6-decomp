#include "GameCore/Definition/TechnologyPrereqTechCollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23223a0
const char* TechnologyPrereqTechCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TechnologyPrereqs as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.Technology "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// XP2 pending 0x2322430
void TechnologyPrereqTechCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection) {
    /* XP2 assembly
    0x2322430: jmp    1f42560 <GameCore::Definition::Technology::SetPrereqTechCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>&&)@plt>
    */
    xp2::unimplemented(0x2322430);
}

} // namespace GameCore::Definition
