#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class SecretSocietyGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::SecretSocietyGovernorReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320f40
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f50
    static void AssignProperty(GameCore::Definition::SecretSociety * secretSociety, const GameCore::Definition::Governor * governorReference);
};

inline const char * SecretSocietyGovernorReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governors as T1 "
           "inner join SecretSocieties as T2 on T2.GovernorType = T1.GovernorType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void SecretSocietyGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::SecretSociety * row, const GameCore::Definition::Governor * value) {
    row->SetGovernorReference(value);
}

void SecretSociety::SetGovernorType(const char * governorType) {
    if (governorType) m_GovernorType = governorType;
    else m_GovernorType.Clear();
}

void SecretSociety::SetSecretSocietyType(const char * secretSocietyType) {
    if (secretSocietyType) {
        m_SecretSocietyType = secretSocietyType;
        m_SecretSocietyTypeHash = GameCore::Utilities::MakeHash(secretSocietyType);
    } else {
        m_SecretSocietyType.Empty();
        m_SecretSocietyTypeHash = 0;
    }
}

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

// Linux XP2 RVA 0x2211ab0
void ResolveReferences_SecretSocietyGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::SecretSocietyCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    SecretSocietyGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.parts/SecretSociety.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217750
void SecretSociety::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x2217770
void SecretSociety::SetDiscoveryText(const char * discoveryText) {
    if (discoveryText) m_DiscoveryText = discoveryText;
    else m_DiscoveryText.Empty();
}

// Linux XP2 RVA 0x22177f0
void SecretSociety::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}

// Linux XP2 RVA 0x2217810
void SecretSociety::SetMembershipText(const char * membershipText) {
    if (membershipText) m_MembershipText = membershipText;
    else m_MembershipText.Empty();
}

// Linux XP2 RVA 0x2217830
void SecretSociety::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2217890
void SecretSociety::SetSmallIcon(const char * smallIcon) {
    if (smallIcon) m_SmallIcon = smallIcon;
    else m_SmallIcon.Empty();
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
