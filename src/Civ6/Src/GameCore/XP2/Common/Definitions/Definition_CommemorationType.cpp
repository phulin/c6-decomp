#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ComplimentModifiers.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class CommemorationTypeCommemorationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeCommemorationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CommemorationModifiers> > {
public:
    // XP2 declaration 0x228b360
    static const char * GetPropertySql();
    // XP2 declaration 0x228b410
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection);
};

inline const char * CommemorationTypeCommemorationCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CommemorationModifiers as T1 "
           "inner join CommemorationTypes as T2 on T2.CommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CommemorationTypeCommemorationCollectionPropertyBuilder::AssignProperty(CommemorationType * commemorationType, CommemorationModifiersReferenceCollection && commemorationCollection) {
    commemorationType->SetCommemorationCollection(std::move(commemorationCollection));
}

class CommemorationTypeComplimentCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CommemorationTypeComplimentCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ComplimentModifiers> > {
public:
    // XP2 declaration 0x228b700
    static const char * GetPropertySql();
    // XP2 declaration 0x228b790
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, GameCore::Definition::ComplimentModifiersReferenceCollection && complimentCollection);
};

inline const char * CommemorationTypeComplimentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ComplimentModifiers as T1 "
           "inner join CommemorationTypes as T2 on T2.CommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CommemorationTypeComplimentCollectionPropertyBuilder::AssignProperty(CommemorationType * commemorationType, ComplimentModifiersReferenceCollection && complimentCollection) {
    commemorationType->SetComplimentCollection(std::move(complimentCollection));
}

class CommemorationTypeMaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMaximumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228ba80
    static const char * GetPropertySql();
    // XP2 declaration 0x228ba90
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * maximumGameEraReference);
};

inline const char * CommemorationTypeMaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join CommemorationTypes as T2 on T2.MaximumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void CommemorationTypeMaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType * row, const GameCore::Definition::Era * value) {
    row->SetMaximumGameEraReference(value);
}

class CommemorationTypeMinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CommemorationTypeMinimumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bab0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bac0
    static void AssignProperty(GameCore::Definition::CommemorationType * commemorationType, const GameCore::Definition::Era * minimumGameEraReference);
};

inline const char * CommemorationTypeMinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join CommemorationTypes as T2 on T2.MinimumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void CommemorationTypeMinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType * row, const GameCore::Definition::Era * value) {
    row->SetMinimumGameEraReference(value);
}

// Linux XP2 RVA 0x21f0590
void CommemorationType::SetCategoryDescription(const char * categoryDescription) {
    if (categoryDescription) m_CategoryDescription = categoryDescription;
    else m_CategoryDescription.Clear();
}

// Linux XP2 RVA 0x21f0630
void CommemorationType::SetDarkAgeBonusDescription(const char * darkAgeBonusDescription) {
    if (darkAgeBonusDescription) m_DarkAgeBonusDescription = darkAgeBonusDescription;
    else m_DarkAgeBonusDescription.Clear();
}

// Linux XP2 RVA 0x21f0690
void CommemorationType::SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription) {
    if (goldenAgeBonusDescription) m_GoldenAgeBonusDescription = goldenAgeBonusDescription;
    else m_GoldenAgeBonusDescription.Clear();
}

// Linux XP2 RVA 0x21f06f0
void CommemorationType::SetMaximumGameEra(const char * maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.Clear();
}

// Linux XP2 RVA 0x21f0750
void CommemorationType::SetMinimumGameEra(const char * minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.Clear();
}

// Linux XP2 RVA 0x21f07b0
void CommemorationType::SetNormalAgeBonusDescription(const char * normalAgeBonusDescription) {
    if (normalAgeBonusDescription) m_NormalAgeBonusDescription = normalAgeBonusDescription;
    else m_NormalAgeBonusDescription.Clear();
}

// Linux XP2 RVA 0x21f0810
GameCore::Definition::CommemorationType * CommemorationTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a990
    auto* row = new CommemorationType();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCategoryDescription(nullptr);
    } else {
        row->SetCategoryDescription(query->GetText(1));
    }
    row->SetCommemorationType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDarkAgeBonusDescription(nullptr);
    } else {
        row->SetDarkAgeBonusDescription(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGoldenAgeBonusDescription(nullptr);
    } else {
        row->SetGoldenAgeBonusDescription(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaximumGameEra(nullptr);
    } else {
        row->SetMaximumGameEra(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinimumGameEra(nullptr);
    } else {
        row->SetMinimumGameEra(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetNormalAgeBonusDescription(nullptr);
    } else {
        row->SetNormalAgeBonusDescription(query->GetText(7));
    }
    return row;
}

// Linux XP2 RVA 0x21f0a50
void ResolveReferences_CommemorationTypeCommemorationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::CommemorationModifiersCollection & targets) {
    CommemorationTypeCommemorationCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0a60
void ResolveReferences_CommemorationTypeComplimentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::ComplimentModifiersCollection & targets) {
    CommemorationTypeComplimentCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0a70
void ResolveReferences_CommemorationTypeMaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::EraCollection & targets) {
    CommemorationTypeMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f0a80
void ResolveReferences_CommemorationTypeMinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & rows, const GameCore::Definition::EraCollection & targets) {
    CommemorationTypeMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f05f0
void CommemorationType::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) {
        m_CommemorationType = commemorationType;
        m_CommemorationTypeHash = GameCore::Utilities::MakeHash(commemorationType);
    } else {
        m_CommemorationType.Empty();
        m_CommemorationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f0a30
const char * CommemorationTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CommemorationTypes";
}

// Linux XP2 RVA 0x21f0a40
const char * CommemorationTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CategoryDescription, CommemorationType, DarkAgeBonusDescription, "
           "GoldenAgeBonusDescription, MaximumGameEra, MinimumGameEra, NormalAgeBonusDescription FROM "
           "CommemorationTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
