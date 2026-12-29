#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.parts/Unit_RockbandResult_XP2.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e7b0
GameCore::Definition::Unit_RockbandResult_XP2 * Unit_RockbandResult_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277320
    auto* row = new Unit_RockbandResult_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAlbumSales(query->GetInt(1));
    row->SetBaseProbability(query->GetInt(2));
    row->SetDescription(query->GetText(3));
    row->SetIsDies(query->GetBool(4));
    row->SetIsExtraPromotion(query->GetBool(5));
    row->SetIsGainsLevel(query->GetBool(6));
    row->SetName(query->GetText(7));
    row->SetPerformanceStars(query->GetInt(8));
    row->SetResultType(query->GetText(9));
    row->SetTourismBomb(query->GetInt(10));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.parts/Unit_RockbandResult_XP2.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e730
void Unit_RockbandResult_XP2::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x221e750
void Unit_RockbandResult_XP2::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221e770
void Unit_RockbandResult_XP2::SetResultType(const char * resultType) {
    if (resultType) {
        m_ResultType = resultType;
        m_ResultTypeHash = GameCore::Utilities::MakeHash(resultType);
    } else {
        m_ResultType.Empty();
        m_ResultTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221e940
const char * Unit_RockbandResult_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Unit_RockbandResults_XP2";
}

// Linux XP2 RVA 0x221e950
const char * Unit_RockbandResult_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AlbumSales, BaseProbability, Description, Dies, ExtraPromotion, GainsLevel, Name, "
           "PerformanceStars, ResultType, TourismBomb FROM Unit_RockbandResults_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
