#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.parts/RandomAgendaForCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.parts/Visibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class RandomAgendaForCivicAgendaTagCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaForCivicAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag> > {
public:
    // XP2 declaration 0x229c210
    static const char * GetPropertySql();
    // XP2 declaration 0x229c2d0
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
};

inline const char * RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AgendaTags as T1 "
           "inner join RandomAgendaCivicTags as T2 on T2.AgendaTag = T1.AgendaTagType "
           "inner join Civics as T3 on T3.CivicType = T2.CivicType "
           "inner join RandomAgendasForCivic as T4 on T4.CivicType = T3.CivicType "
           "where T4.rowid = ? ORDER BY T1.rowid ASC";
}

inline void RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::AssignProperty(RandomAgendaForCivic * randomAgendaForCivic, AgendaTagReferenceCollection && agendaTagCollection) {
    randomAgendaForCivic->SetAgendaTagCollection(std::move(agendaTagCollection));
}

class RandomAgendaForCivicCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaForCivicCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c5c0
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, const GameCore::Definition::Civic * civicReference);
};

inline const char * RandomAgendaForCivicCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join RandomAgendasForCivic as T2 on T2.CivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void RandomAgendaForCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}

class RandomAgendaForCivicVisibilityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaForCivicVisibilityReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c5e0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c640
    static void AssignProperty(GameCore::Definition::RandomAgendaForCivic * randomAgendaForCivic, const GameCore::Definition::Visibility * visibilityReference);
};

inline const char * RandomAgendaForCivicVisibilityReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Visibilities as T1 "
           "inner join RandomAgendasForCivic as T2 on T2.VisibilityType = T1.VisibilityType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void RandomAgendaForCivicVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaForCivic * row, const GameCore::Definition::Visibility * value) {
    row->SetVisibilityReference(value);
}

// Linux XP2 RVA 0x231d990
const char * RandomAgendaForCivic::GetTypeName() const {
    return m_CivicType.c_str();
}

// Linux XP2 RVA 0x2208110
GameCore::Definition::RandomAgendaForCivic * RandomAgendaForCivicCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22446c0
    auto* row = new RandomAgendaForCivic();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicType(query->GetText(1));
    row->SetNumAgendas(query->GetInt(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2208200
void ResolveReferences_RandomAgendaForCivicAgendaTagCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::AgendaTagCollection & targets) {
    RandomAgendaForCivicAgendaTagCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208210
void ResolveReferences_RandomAgendaForCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    RandomAgendaForCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208220
void ResolveReferences_RandomAgendaForCivicVisibilityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaForCivicCollection & rows, const GameCore::Definition::VisibilityCollection & targets) {
    RandomAgendaForCivicVisibilityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22080b0
void RandomAgendaForCivic::SetCivicType(const char * civicType) {
    if (civicType) {
        m_CivicType = civicType;
        m_CivicTypeHash = GameCore::Utilities::MakeHash(civicType);
    } else {
        m_CivicType.Empty();
        m_CivicTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22080f0
void RandomAgendaForCivic::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
    } else {
        m_VisibilityType.Empty();
    }
}

// Linux XP2 RVA 0x22081e0
const char * RandomAgendaForCivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendasForCivic";
}

// Linux XP2 RVA 0x22081f0
const char * RandomAgendaForCivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, NumAgendas, VisibilityType FROM RandomAgendasForCivic ORDER BY rowid";
}

} // namespace GameCore::Definition
