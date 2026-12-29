#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.parts/DiplomaticVisibilitySource_XP1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.parts/DiplomaticVisibilitySource_XP1.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228cd60
    static const char * GetPropertySql();
    // XP2 declaration 0x228cda0
    static void AssignProperty(GameCore::Definition::DiplomaticVisibilitySource_XP1 * diplomaticVisibilitySource_XP1, const GameCore::Definition::Trait * tradePostTraitReference);
};

inline const char * DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join DiplomaticVisibilitySources_XP1 as T2 on T2.TradePostTrait = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticVisibilitySource_XP1 * row, const GameCore::Definition::Trait * value) {
    row->SetTradePostTraitReference(value);
}

// Linux XP2 RVA 0x21f4420
void DiplomaticVisibilitySource_XP1::SetTradePostTrait(const char * tradePostTrait) {
    if (tradePostTrait) m_TradePostTrait = tradePostTrait;
    else m_TradePostTrait.Clear();
}

// Linux XP2 RVA 0x231b9e0
const char * DiplomaticVisibilitySource_XP1::GetTypeName() const {
    return m_VisibilitySourceType.c_str();
}

// Linux XP2 RVA 0x21f44c0
GameCore::Definition::DiplomaticVisibilitySource_XP1 * DiplomaticVisibilitySource_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222e000
    auto* row = new DiplomaticVisibilitySource_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTradePostTrait(nullptr);
    } else {
        row->SetTradePostTrait(query->GetText(1));
    }
    row->SetVisibilitySourceType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f45a0
void ResolveReferences_DiplomaticVisibilitySource_XP1TradePostTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticVisibilitySource_XP1Collection & rows, const GameCore::Definition::TraitCollection & targets) {
    DiplomaticVisibilitySource_XP1TradePostTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f4480
void DiplomaticVisibilitySource_XP1::SetVisibilitySourceType(const char * visibilitySourceType) {
    if (visibilitySourceType) {
        m_VisibilitySourceType = visibilitySourceType;
        m_VisibilitySourceTypeHash = GameCore::Utilities::MakeHash(visibilitySourceType);
    } else {
        m_VisibilitySourceType.Empty();
        m_VisibilitySourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f4580
const char * DiplomaticVisibilitySource_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DiplomaticVisibilitySources_XP1";
}

// Linux XP2 RVA 0x21f4590
const char * DiplomaticVisibilitySource_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, TradePostTrait, VisibilitySourceType FROM DiplomaticVisibilitySources_XP1 ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
