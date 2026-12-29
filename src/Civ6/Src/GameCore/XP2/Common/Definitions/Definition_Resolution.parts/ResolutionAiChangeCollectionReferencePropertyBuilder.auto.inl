#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
namespace GameCore::Definition {
inline const char * ResolutionAiChangeCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CongressAiChanges as T1 "
           "inner join Resolutions as T2 on T2.ResolutionType = T1.ResolutionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ResolutionAiChangeCollectionReferencePropertyBuilder::AssignProperty(Resolution * resolution, CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    resolution->SetAiChangeCollectionReference(std::move(aiChangeCollectionReference));
}
}
