#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/SecretSocietyCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/SecretSociety.hpp"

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

// Linux XP2 RVA 0x2217aa0
const char * SecretSocietyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from SecretSocieties";
}

// Linux XP2 RVA 0x2217ab0
const char * SecretSocietyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, DiscoverAtBarbarianCampBaseChance, DiscoverAtCityStateBaseChance, "
           "DiscoverAtGoodyHutBaseChance, DiscoverAtNaturalWonderBaseChance, DiscoveryText, GovernorType, "
           "IconString, MembershipText, Name, SecretSocietyType, SmallIcon FROM SecretSocieties ORDER BY rowid";
}

} // namespace GameCore::Definition
