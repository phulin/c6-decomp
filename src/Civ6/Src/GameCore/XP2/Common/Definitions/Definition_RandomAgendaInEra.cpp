#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.parts/RandomAgendaInEra.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class RandomAgendaInEraAgendaTagCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaInEraAgendaTagCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaTag> > {
public:
    // XP2 declaration 0x229c670
    static const char * GetPropertySql();
    // XP2 declaration 0x229c6b0
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
};

inline const char * RandomAgendaInEraAgendaTagCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AgendaTags as T1 "
           "inner join RandomAgendaEraTags as T2 on T2.AgendaTag = T1.AgendaTagType "
           "inner join Eras as T3 on T3.EraType = T2.EraType "
           "inner join RandomAgendasInEra as T4 on T4.EraType = T3.EraType "
           "where T4.rowid = ? ORDER BY T1.rowid ASC";
}

inline void RandomAgendaInEraAgendaTagCollectionPropertyBuilder::AssignProperty(RandomAgendaInEra * randomAgendaInEra, AgendaTagReferenceCollection && agendaTagCollection) {
    randomAgendaInEra->SetAgendaTagCollection(std::move(agendaTagCollection));
}

class RandomAgendaInEraEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaInEraEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c6d0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c6e0
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Era * eraReference);
};

inline const char * RandomAgendaInEraEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join RandomAgendasInEra as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void RandomAgendaInEraEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

class RandomAgendaInEraVisibilityReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaInEraVisibilityReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c700
    static const char * GetPropertySql();
    // XP2 declaration 0x229c710
    static void AssignProperty(GameCore::Definition::RandomAgendaInEra * randomAgendaInEra, const GameCore::Definition::Visibility * visibilityReference);
};

inline const char * RandomAgendaInEraVisibilityReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Visibilities as T1 "
           "inner join RandomAgendasInEra as T2 on T2.VisibilityType = T1.VisibilityType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void RandomAgendaInEraVisibilityReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgendaInEra * row, const GameCore::Definition::Visibility * value) {
    row->SetVisibilityReference(value);
}

// Linux XP2 RVA 0x231d9d0
const char * RandomAgendaInEra::GetTypeName() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x2208290
GameCore::Definition::RandomAgendaInEra * RandomAgendaInEraCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244a80
    auto* row = new RandomAgendaInEra();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEraType(query->GetText(1));
    row->SetNumAgendas(query->GetInt(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2208380
void ResolveReferences_RandomAgendaInEraAgendaTagCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::AgendaTagCollection & targets) {
    RandomAgendaInEraAgendaTagCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208390
void ResolveReferences_RandomAgendaInEraEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::EraCollection & targets) {
    RandomAgendaInEraEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22083a0
void ResolveReferences_RandomAgendaInEraVisibilityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaInEraCollection & rows, const GameCore::Definition::VisibilityCollection & targets) {
    RandomAgendaInEraVisibilityReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208230
void RandomAgendaInEra::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2208270
void RandomAgendaInEra::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
    } else {
        m_VisibilityType.Empty();
    }
}

// Linux XP2 RVA 0x2208360
const char * RandomAgendaInEraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendasInEra";
}

// Linux XP2 RVA 0x2208370
const char * RandomAgendaInEraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EraType, NumAgendas, VisibilityType FROM RandomAgendasInEra ORDER BY rowid";
}

} // namespace GameCore::Definition
