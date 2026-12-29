#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/SecretSocietyCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22178b0
GameCore::Definition::SecretSociety * SecretSocietyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226e250
    auto* row = new SecretSociety();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetDiscoverAtBarbarianCampBaseChance(query->GetInt(2));
    row->SetDiscoverAtCityStateBaseChance(query->GetInt(3));
    row->SetDiscoverAtGoodyHutBaseChance(query->GetInt(4));
    row->SetDiscoverAtNaturalWonderBaseChance(query->GetInt(5));
    row->SetDiscoveryText(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGovernorType(nullptr);
    } else {
        row->SetGovernorType(query->GetText(7));
    }
    row->SetIconString(query->GetText(8));
    row->SetMembershipText(query->GetText(9));
    row->SetName(query->GetText(10));
    row->SetSecretSocietyType(query->GetText(11));
    row->SetSmallIcon(query->GetText(12));
    return row;
}

} // namespace GameCore::Definition
