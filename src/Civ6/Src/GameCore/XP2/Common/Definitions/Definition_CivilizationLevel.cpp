#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/CivilizationLevelCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eff50
GameCore::Definition::CivilizationLevel * CivilizationLevelCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a540
    auto* row = new CivilizationLevel();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCanAnnexTilesWithCulture(query->GetBool(1));
    row->SetIsCanAnnexTilesWithGold(query->GetBool(2));
    row->SetIsCanAnnexTilesWithReceivedInfluence(query->GetBool(3));
    row->SetIsCanBuildWonders(query->GetBool(4));
    row->SetIsCanEarnGreatPeople(query->GetBool(5));
    row->SetIsCanFoundCities(query->GetBool(6));
    row->SetIsCanGiveInfluence(query->GetBool(7));
    row->SetIsCanReceiveInfluence(query->GetBool(8));
    row->SetCivilizationLevelType(query->GetText(9));
    row->SetIsIgnoresUnitStrategicResourceRequirements(query->GetBool(10));
    row->SetStartingTilesForCity(query->GetInt(11));
    return row;
}

} // namespace GameCore::Definition
