#include "GameCore/Definition/CivicPrereqCivicCollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2288ec0
const char* CivicPrereqCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivicPrereqs as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.Civic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// XP2 pending 0x2288f50
void CivicPrereqCivicCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Civic * civic, GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection) {
    /* XP2 assembly
    0x2288f50: jmp    1f60020 <GameCore::Definition::Civic::SetPrereqCivicCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>&&)@plt>
    */
    xp2::unimplemented(0x2288f50);
}

} // namespace GameCore::Definition
