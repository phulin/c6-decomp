#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GovernmentTierGovernmentsOfTierPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernmentTierGovernmentsOfTierPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government> > {
public:
    // XP2 declaration 0x2294dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294e00
    static void AssignProperty(GameCore::Definition::GovernmentTier * governmentTier, GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier);
};

inline const char * GovernmentTierGovernmentsOfTierPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governments as T1 "
           "inner join GovernmentTiers as T2 on T2.TierType = T1.Tier "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GovernmentTierGovernmentsOfTierPropertyBuilder::AssignProperty(GovernmentTier * governmentTier, GovernmentReferenceCollection && governmentsOfTier) {
    governmentTier->SetGovernmentsOfTier(std::move(governmentsOfTier));
}

// Linux XP2 RVA 0x231c490
const char * GovernmentTier::GetTypeName() const {
    return m_TierType.c_str();
}

// Linux XP2 RVA 0x21fb0b0
GameCore::Definition::GovernmentTier * GovernmentTierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22363d0
    auto* row = new GovernmentTier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetSorting(query->GetInt(1));
    row->SetTierType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fb170
void ResolveReferences_GovernmentTierGovernmentsOfTier(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernmentTierCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    GovernmentTierGovernmentsOfTierPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.parts/GovernmentTier.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb070
void GovernmentTier::SetTierType(const char * tierType) {
    if (tierType) {
        m_TierType = tierType;
        m_TierTypeHash = GameCore::Utilities::MakeHash(tierType);
    } else {
        m_TierType.Empty();
        m_TierTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fb150
const char * GovernmentTierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernmentTiers";
}

// Linux XP2 RVA 0x21fb160
const char * GovernmentTierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Sorting, TierType FROM GovernmentTiers ORDER BY rowid";
}

} // namespace GameCore::Definition
