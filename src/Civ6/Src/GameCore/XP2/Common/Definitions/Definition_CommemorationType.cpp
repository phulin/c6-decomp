#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/CommemorationType.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0590
void CommemorationType::SetCategoryDescription(const char * categoryDescription) {
    if (categoryDescription) m_CategoryDescription = categoryDescription;
    else m_CategoryDescription.Clear();
}

// Linux XP2 RVA 0x21f0630
void CommemorationType::SetDarkAgeBonusDescription(const char * darkAgeBonusDescription) {
    if (darkAgeBonusDescription) m_DarkAgeBonusDescription = darkAgeBonusDescription;
    else m_DarkAgeBonusDescription.Clear();
}

// Linux XP2 RVA 0x21f0690
void CommemorationType::SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription) {
    if (goldenAgeBonusDescription) m_GoldenAgeBonusDescription = goldenAgeBonusDescription;
    else m_GoldenAgeBonusDescription.Clear();
}

// Linux XP2 RVA 0x21f06f0
void CommemorationType::SetMaximumGameEra(const char * maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.Clear();
}

// Linux XP2 RVA 0x21f0750
void CommemorationType::SetMinimumGameEra(const char * minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.Clear();
}

// Linux XP2 RVA 0x21f07b0
void CommemorationType::SetNormalAgeBonusDescription(const char * normalAgeBonusDescription) {
    if (normalAgeBonusDescription) m_NormalAgeBonusDescription = normalAgeBonusDescription;
    else m_NormalAgeBonusDescription.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/CommemorationTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0810
GameCore::Definition::CommemorationType * CommemorationTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a990
    auto* row = new CommemorationType();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCategoryDescription(nullptr);
    } else {
        row->SetCategoryDescription(query->GetText(1));
    }
    row->SetCommemorationType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDarkAgeBonusDescription(nullptr);
    } else {
        row->SetDarkAgeBonusDescription(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGoldenAgeBonusDescription(nullptr);
    } else {
        row->SetGoldenAgeBonusDescription(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaximumGameEra(nullptr);
    } else {
        row->SetMaximumGameEra(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinimumGameEra(nullptr);
    } else {
        row->SetMinimumGameEra(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetNormalAgeBonusDescription(nullptr);
    } else {
        row->SetNormalAgeBonusDescription(query->GetText(7));
    }
    return row;
}

} // namespace GameCore::Definition
