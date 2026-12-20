#include <utility>
#include "GameCore/Definition/ResolutionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/Resolution.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f4c0
const char * ResolutionAiChangeCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CongressAiChanges as T1 "
           "inner join Resolutions as T2 on T2.ResolutionType = T1.ResolutionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x231f4d0
void ResolutionAiChangeCollectionReferencePropertyBuilder::AssignProperty(Resolution * resolution, CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    resolution->SetAiChangeCollectionReference(std::move(aiChangeCollectionReference));
}

} // namespace GameCore::Definition
