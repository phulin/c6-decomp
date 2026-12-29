#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ScoringLineItemCategoryReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ScoringLineItemCategoryReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f20
    static void AssignProperty(GameCore::Definition::ScoringLineItem * scoringLineItem, const GameCore::Definition::ScoringCategory * categoryReference);
};

inline const char * ScoringLineItemCategoryReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ScoringCategories as T1 "
           "inner join ScoringLineItems as T2 on T2.Category = T1.CategoryType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ScoringLineItemCategoryReferencePropertyBuilder::AssignProperty(GameCore::Definition::ScoringLineItem * row, const GameCore::Definition::ScoringCategory * value) {
    row->SetCategoryReference(value);
}

// Linux XP2 RVA 0x231e2e0
const char * ScoringLineItem::GetTypeName() const {
    return m_LineItemType.c_str();
}

// Linux XP2 RVA 0x2217320
GameCore::Definition::ScoringLineItem * ScoringLineItemCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226de60
    auto* row = new ScoringLineItem();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBuildings(query->GetBool(1));
    row->SetCategory(query->GetText(2));
    row->SetIsCities(query->GetBool(3));
    row->SetIsCivics(query->GetBool(4));
    row->SetIsConverted(query->GetBool(5));
    row->SetIsDistricts(query->GetBool(6));
    row->SetIsEraScore(query->GetBool(7));
    row->SetIsGoldPerTurn(query->GetBool(8));
    row->SetIsGreatPeople(query->GetBool(9));
    row->SetLineItemType(query->GetText(10));
    row->SetMultiplier(query->GetFloat(11));
    row->SetName(query->GetText(12));
    row->SetIsPillage(query->GetBool(13));
    row->SetIsPopulation(query->GetBool(14));
    row->SetIsReligion(query->GetBool(15));
    row->SetIsScaleByCost(query->GetBool(16));
    row->SetIsScoringScenario1(query->GetBool(17));
    row->SetIsScoringScenario2(query->GetBool(18));
    row->SetIsScoringScenario3(query->GetBool(19));
    row->SetIsTechs(query->GetBool(20));
    row->SetTieBreakerPriority(query->GetInt(21));
    row->SetIsTrade(query->GetBool(22));
    row->SetIsWonders(query->GetBool(23));
    return row;
}

// Linux XP2 RVA 0x2211aa0
void ResolveReferences_ScoringLineItemCategoryReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ScoringLineItemCollection & rows, const GameCore::Definition::ScoringCategoryCollection & targets) {
    ScoringLineItemCategoryReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22172a0
void ScoringLineItem::SetCategory(const char * category) {
    if (category) m_Category = category;
    else m_Category.Empty();
}

// Linux XP2 RVA 0x22172c0
void ScoringLineItem::SetLineItemType(const char * lineItemType) {
    if (lineItemType) {
        m_LineItemType = lineItemType;
        m_LineItemTypeHash = GameCore::Utilities::MakeHash(lineItemType);
    } else {
        m_LineItemType.Empty();
        m_LineItemTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2217300
void ScoringLineItem::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2217610
const char * ScoringLineItemCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ScoringLineItems";
}

// Linux XP2 RVA 0x2217620
const char * ScoringLineItemCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Buildings, Category, Cities, Civics, Converted, Districts, EraScore, GoldPerTurn, "
           "GreatPeople, LineItemType, Multiplier, Name, Pillage, Population, Religion, ScaleByCost, "
           "ScoringScenario1, ScoringScenario2, ScoringScenario3, Techs, TieBreakerPriority, Trade, Wonders FROM"
           " ScoringLineItems ORDER BY rowid";
}

} // namespace GameCore::Definition
