#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_FavoredReligion.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/FavoredReligion.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8740
void FavoredReligion::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) m_CivilizationType = civilizationType;
    else m_CivilizationType.Clear();
}

// Linux XP2 RVA 0x21f87a0
void FavoredReligion::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/FavoredReligionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8820
GameCore::Definition::FavoredReligion * FavoredReligionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2233670
    auto* row = new FavoredReligion();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCivilizationType(nullptr);
    } else {
        row->SetCivilizationType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLeaderType(nullptr);
    } else {
        row->SetLeaderType(query->GetText(2));
    }
    row->SetReligionType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
