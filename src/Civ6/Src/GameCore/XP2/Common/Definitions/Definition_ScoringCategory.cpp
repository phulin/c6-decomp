#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ScoringCategoryScoringLineItemCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ScoringCategoryScoringLineItemCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ScoringLineItem> > {
public:
    // XP2 declaration 0x2320b30
    static const char * GetPropertySql();
    // XP2 declaration 0x2320bd0
    static void AssignProperty(GameCore::Definition::ScoringCategory * scoringCategory, GameCore::Definition::ScoringLineItemReferenceCollection && scoringLineItemCollection);
};

inline const char * ScoringCategoryScoringLineItemCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ScoringLineItems as T1 "
           "inner join ScoringCategories as T2 on T2.CategoryType = T1.Category "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ScoringCategoryScoringLineItemCollectionPropertyBuilder::AssignProperty(ScoringCategory * scoringCategory, ScoringLineItemReferenceCollection && scoringLineItemCollection) {
    scoringCategory->SetScoringLineItemCollection(std::move(scoringLineItemCollection));
}

// Linux XP2 RVA 0x231e280
const char * ScoringCategory::GetTypeName() const {
    return m_CategoryType.c_str();
}

// Linux XP2 RVA 0x22171c0
GameCore::Definition::ScoringCategory * ScoringCategoryCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226dca0
    auto* row = new ScoringCategory();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCategoryType(query->GetText(1));
    row->SetMultiplier(query->GetFloat(2));
    row->SetName(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2211a90
void ResolveReferences_ScoringCategoryScoringLineItemCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ScoringCategoryCollection & rows, const GameCore::Definition::ScoringLineItemCollection & targets) {
    ScoringCategoryScoringLineItemCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.parts/ScoringCategory.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217160
void ScoringCategory::SetCategoryType(const char * categoryType) {
    if (categoryType) {
        m_CategoryType = categoryType;
        m_CategoryTypeHash = GameCore::Utilities::MakeHash(categoryType);
    } else {
        m_CategoryType.Empty();
        m_CategoryTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22171a0
void ScoringCategory::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2217280
const char * ScoringCategoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ScoringCategories";
}

// Linux XP2 RVA 0x2217290
const char * ScoringCategoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CategoryType, Multiplier, Name FROM ScoringCategories ORDER BY rowid";
}

} // namespace GameCore::Definition
