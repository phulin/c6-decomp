#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/Moment.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class MomentCommemorationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentCommemorationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2299d40
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::CommemorationType * commemorationReference);
};

inline const char * MomentCommemorationReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CommemorationTypes as T1 "
           "inner join Moments as T2 on T2.CommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MomentCommemorationReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * row, const GameCore::Definition::CommemorationType * value) {
    row->SetCommemorationReference(value);
}

class MomentMaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299d60
    static const char * GetPropertySql();
    // XP2 declaration 0x2299d70
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * maximumGameEraReference);
};

inline const char * MomentMaximumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Moments as T2 on T2.MaximumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MomentMaximumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * row, const GameCore::Definition::Era * value) {
    row->SetMaximumGameEraReference(value);
}

class MomentMinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299d90
    static const char * GetPropertySql();
    // XP2 declaration 0x2299da0
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * minimumGameEraReference);
};

inline const char * MomentMinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Moments as T2 on T2.MinimumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MomentMinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * row, const GameCore::Definition::Era * value) {
    row->SetMinimumGameEraReference(value);
}

class MomentObsoleteEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299dc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299dd0
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * obsoleteEraReference);
};

inline const char * MomentObsoleteEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Moments as T2 on T2.ObsoleteEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MomentObsoleteEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * row, const GameCore::Definition::Era * value) {
    row->SetObsoleteEraReference(value);
}

// Linux XP2 RVA 0x2202860
void Moment::SetBackgroundTexture(const char * backgroundTexture) {
    if (backgroundTexture) m_BackgroundTexture = backgroundTexture;
    else m_BackgroundTexture.Clear();
}

// Linux XP2 RVA 0x22028c0
void Moment::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) m_CommemorationType = commemorationType;
    else m_CommemorationType.Clear();
}

// Linux XP2 RVA 0x2202940
void Moment::SetIconTexture(const char * iconTexture) {
    if (iconTexture) m_IconTexture = iconTexture;
    else m_IconTexture.Clear();
}

// Linux XP2 RVA 0x22029a0
void Moment::SetInstanceDescription(const char * instanceDescription) {
    if (instanceDescription) m_InstanceDescription = instanceDescription;
    else m_InstanceDescription.Clear();
}

// Linux XP2 RVA 0x2202a10
void Moment::SetMaximumGameEra(const char * maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.Clear();
}

// Linux XP2 RVA 0x2202a70
void Moment::SetMinimumGameEra(const char * minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.Clear();
}

// Linux XP2 RVA 0x2202ad0
void Moment::SetMomentIllustrationType(const char * momentIllustrationType) {
    if (momentIllustrationType) m_MomentIllustrationType = momentIllustrationType;
    else m_MomentIllustrationType.Clear();
}

// Linux XP2 RVA 0x2202ba0
void Moment::SetObsoleteEra(const char * obsoleteEra) {
    if (obsoleteEra) m_ObsoleteEra = obsoleteEra;
    else m_ObsoleteEra.Clear();
}

// Linux XP2 RVA 0x2792530
const char * Moment::GetMomentType() const {
    return m_MomentType.c_str();
}

// Linux XP2 RVA 0x2202c10
Moment * MomentCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223ed30
    auto* row = new Moment();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetBackgroundTexture(nullptr);
    } else {
        row->SetBackgroundTexture(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCommemorationType(nullptr);
    } else {
        row->SetCommemorationType(query->GetText(2));
    }
    row->SetDescription(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEraScore(Optional<int>(nullptr));
    } else {
        row->SetEraScore(Optional<int>(query->GetInt(4)));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIconTexture(nullptr);
    } else {
        row->SetIconTexture(query->GetText(5));
    }
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInstanceDescription(nullptr);
    } else {
        row->SetInstanceDescription(query->GetText(6));
    }
    row->SetInterestLevel(query->GetInt(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaximumGameEra(nullptr);
    } else {
        row->SetMaximumGameEra(query->GetText(8));
    }
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinimumGameEra(nullptr);
    } else {
        row->SetMinimumGameEra(query->GetText(9));
    }
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMomentIllustrationType(nullptr);
    } else {
        row->SetMomentIllustrationType(query->GetText(10));
    }
    row->SetMomentType(query->GetText(11));
    row->SetName(query->GetText(12));
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteEra(nullptr);
    } else {
        row->SetObsoleteEra(query->GetText(13));
    }
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRepeatTurnCooldown(Optional<int>(nullptr));
    } else {
        row->SetRepeatTurnCooldown(Optional<int>(query->GetInt(14)));
    }
    return row;
}

// Linux XP2 RVA 0x2202ff0
void ResolveReferences_MomentCommemorationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::CommemorationTypeCollection & targets) {
    MomentCommemorationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203000
void ResolveReferences_MomentMaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentMaximumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203010
void ResolveReferences_MomentMinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentMinimumGameEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203020
void ResolveReferences_MomentObsoleteEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MomentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    MomentObsoleteEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2202920
void Moment::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2202b40
void Moment::SetMomentType(const char * momentType) {
    if (momentType) {
        m_MomentType = momentType;
        m_MomentTypeHash = GameCore::Utilities::MakeHash(momentType);
    } else {
        m_MomentType.Empty();
        m_MomentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2202b80
void Moment::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2202fd0
const char * MomentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Moments";
}

// Linux XP2 RVA 0x2202fe0
const char * MomentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BackgroundTexture, CommemorationType, Description, EraScore, IconTexture, "
           "InstanceDescription, InterestLevel, MaximumGameEra, MinimumGameEra, MomentIllustrationType, "
           "MomentType, Name, ObsoleteEra, RepeatTurnCooldown FROM Moments ORDER BY rowid";
}

} // namespace GameCore::Definition
