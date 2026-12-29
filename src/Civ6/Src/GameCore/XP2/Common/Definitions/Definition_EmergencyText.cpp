#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7570
void EmergencyText::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f75d0
void EmergencyText::SetDescriptionShorter(const char * descriptionShorter) {
    if (descriptionShorter) m_DescriptionShorter = descriptionShorter;
    else m_DescriptionShorter.Clear();
}

// Linux XP2 RVA 0x21f7630
void EmergencyText::SetExtraEffects(const char * extraEffects) {
    if (extraEffects) m_ExtraEffects = extraEffects;
    else m_ExtraEffects.Clear();
}

// Linux XP2 RVA 0x21f7690
void EmergencyText::SetExtraFailureRewards(const char * extraFailureRewards) {
    if (extraFailureRewards) m_ExtraFailureRewards = extraFailureRewards;
    else m_ExtraFailureRewards.Clear();
}

// Linux XP2 RVA 0x21f76f0
void EmergencyText::SetExtraRewards(const char * extraRewards) {
    if (extraRewards) m_ExtraRewards = extraRewards;
    else m_ExtraRewards.Clear();
}

// Linux XP2 RVA 0x21f7750
void EmergencyText::SetFlavor(const char * flavor) {
    if (flavor) m_Flavor = flavor;
    else m_Flavor.Clear();
}

// Linux XP2 RVA 0x231bd90
const char * EmergencyText::GetTypeName() const {
    return m_Type.c_str();
}

// Linux XP2 RVA 0x21f77f0
GameCore::Definition::EmergencyText * EmergencyTextCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2231fb0
    auto* row = new EmergencyText();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescriptionShorter(nullptr);
    } else {
        row->SetDescriptionShorter(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetExtraEffects(nullptr);
    } else {
        row->SetExtraEffects(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetExtraFailureRewards(nullptr);
    } else {
        row->SetExtraFailureRewards(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetExtraRewards(nullptr);
    } else {
        row->SetExtraRewards(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetFlavor(nullptr);
    } else {
        row->SetFlavor(query->GetText(6));
    }
    row->SetType(query->GetText(7));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyText.parts/EmergencyText.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f77b0
void EmergencyText::SetType(const char * type) {
    if (type) {
        m_Type = type;
        m_TypeHash = GameCore::Utilities::MakeHash(type);
    } else {
        m_Type.Empty();
        m_TypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f79f0
const char * EmergencyTextCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from EmergencyTexts";
}

// Linux XP2 RVA 0x21f7a00
const char * EmergencyTextCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, DescriptionShorter, ExtraEffects, ExtraFailureRewards, ExtraRewards, "
           "Flavor, Type FROM EmergencyTexts ORDER BY rowid";
}

} // namespace GameCore::Definition
