#include "GameCore/Definition/CivilizationCitizenNameCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "au/GameCore/Definition/CivilizationCitizenNameCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efcd0
GameCore::Definition::CivilizationCitizenName * CivilizationCitizenNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a420
    auto* row = new CivilizationCitizenName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCitizenName(query->GetText(1));
    row->SetCivilizationType(query->GetText(2));
    row->SetIsFemale(query->GetBool(3));
    row->SetIsModern(query->GetBool(4));
    return row;
}





} // namespace GameCore::Definition
