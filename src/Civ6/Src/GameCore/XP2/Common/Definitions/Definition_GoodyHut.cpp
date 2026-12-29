#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.parts/GoodyHutSubType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.parts/GoodyHutSubType.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GoodyHutImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GoodyHutImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22945c0
    static const char * GetPropertySql();
    // XP2 declaration 0x2294600
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * GoodyHutImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join GoodyHuts as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GoodyHutImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::GoodyHut * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

class GoodyHutSubTypeGoodyHutCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GoodyHutSubTypeGoodyHutCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GoodyHutSubType> > {
public:
    // XP2 declaration 0x2294620
    static const char * GetPropertySql();
    // XP2 declaration 0x22946b0
    static void AssignProperty(GameCore::Definition::GoodyHut * goodyHut, GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection);
};

inline const char * GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GoodyHutSubTypes as T1 "
           "inner join GoodyHuts as T2 on T2.GoodyHutType = T1.GoodyHut "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::AssignProperty(GoodyHut * goodyHut, GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection) {
    goodyHut->SetSubTypeGoodyHutCollection(std::move(subTypeGoodyHutCollection));
}

// Linux XP2 RVA 0x21fa140
GameCore::Definition::GoodyHut * GoodyHutCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22357a0
    auto* row = new GoodyHut();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGoodyHutType(query->GetText(1));
    row->SetImprovementType(query->GetText(2));
    row->SetIsShowMoment(query->GetBool(3));
    row->SetWeight(query->GetInt(4));
    return row;
}

// Linux XP2 RVA 0x21fa240
void ResolveReferences_GoodyHutImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GoodyHutCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    GoodyHutImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fa250
void ResolveReferences_GoodyHutSubTypeGoodyHutCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GoodyHutCollection & rows, const GameCore::Definition::GoodyHutSubTypeCollection & targets) {
    GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fa0e0
void GoodyHut::SetGoodyHutType(const char * goodyHutType) {
    if (goodyHutType) {
        m_GoodyHutType = goodyHutType;
        m_GoodyHutTypeHash = GameCore::Utilities::MakeHash(goodyHutType);
    } else {
        m_GoodyHutType.Empty();
        m_GoodyHutTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fa120
void GoodyHut::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x21fa220
const char * GoodyHutCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GoodyHuts";
}

// Linux XP2 RVA 0x21fa230
const char * GoodyHutCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GoodyHutType, ImprovementType, ShowMoment, Weight FROM GoodyHuts ORDER BY rowid";
}

} // namespace GameCore::Definition
