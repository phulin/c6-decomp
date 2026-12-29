#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GovernorPromotionGovernorCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionGovernorCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Governor> > {
public:
    // XP2 declaration 0x2295630
    static const char * GetPropertySql();
    // XP2 declaration 0x22956e0
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorReferenceCollection && governorCollection);
};

inline const char * GovernorPromotionGovernorCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governors as T1 "
           "inner join GovernorPromotionSets as T2 on T2.GovernorType = T1.GovernorType "
           "inner join GovernorPromotions as T3 on T3.GovernorPromotionType = T2.GovernorPromotion "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GovernorPromotionGovernorCollectionPropertyBuilder::AssignProperty(GovernorPromotion * governorPromotion, GovernorReferenceCollection && governorCollection) {
    governorPromotion->SetGovernorCollection(std::move(governorCollection));
}

class GovernorPromotionPrereqGovernorPromotionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion> > {
public:
    // XP2 declaration 0x22959c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22959d0
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
};

inline const char * GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernorPromotions as T1 "
           "inner join GovernorPromotionPrereqs as T2 on T2.PrereqGovernorPromotion = T1.GovernorPromotionType "
           "inner join GovernorPromotions as T3 on T3.GovernorPromotionType = T2.GovernorPromotionType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::AssignProperty(GovernorPromotion * governorPromotion, GovernorPromotionReferenceCollection && prereqGovernorPromotions) {
    governorPromotion->SetPrereqGovernorPromotions(std::move(prereqGovernorPromotions));
}

// Linux XP2 RVA 0x21fb9c0
GameCore::Definition::GovernorPromotion * GovernorPromotionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236cd0
    auto* row = new GovernorPromotion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBaseAbility(query->GetBool(1));
    row->SetColumn(query->GetInt(2));
    row->SetDescription(query->GetText(3));
    row->SetGovernorPromotionType(query->GetText(4));
    row->SetLevel(query->GetInt(5));
    row->SetName(query->GetText(6));
    return row;
}

// Linux XP2 RVA 0x21fbb00
void ResolveReferences_GovernorPromotionGovernorCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    GovernorPromotionGovernorCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbb10
void ResolveReferences_GovernorPromotionPrereqGovernorPromotions(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorPromotionCollection & rows, const GameCore::Definition::GovernorPromotionCollection & targets) {
    GovernorPromotionPrereqGovernorPromotionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb940
void GovernorPromotion::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21fb960
void GovernorPromotion::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
        m_GovernorPromotionTypeHash = GameCore::Utilities::MakeHash(governorPromotionType);
    } else {
        m_GovernorPromotionType.Empty();
        m_GovernorPromotionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fb9a0
void GovernorPromotion::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21fbae0
const char * GovernorPromotionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorPromotions";
}

// Linux XP2 RVA 0x21fbaf0
const char * GovernorPromotionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BaseAbility, Column, Description, GovernorPromotionType, Level, Name FROM "
           "GovernorPromotions ORDER BY rowid";
}

} // namespace GameCore::Definition
