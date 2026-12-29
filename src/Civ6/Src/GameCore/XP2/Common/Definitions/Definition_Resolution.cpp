#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ResolutionAiChangeCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResolutionAiChangeCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange> > {
public:
    // XP2 declaration 0x231f4c0
    static const char * GetPropertySql();
    // XP2 declaration 0x231f4d0
    static void AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
};

inline const char * ResolutionAiChangeCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CongressAiChanges as T1 "
           "inner join Resolutions as T2 on T2.ResolutionType = T1.ResolutionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResolutionAiChangeCollectionReferencePropertyBuilder::AssignProperty(Resolution * resolution, CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    resolution->SetAiChangeCollectionReference(std::move(aiChangeCollectionReference));
}

class ResolutionEffectsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ResolutionEffectsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect> > {
public:
    // XP2 declaration 0x231f4f0
    static const char * GetPropertySql();
    // XP2 declaration 0x231f580
    static void AssignProperty(GameCore::Definition::Resolution * resolution, GameCore::Definition::ResolutionEffectReferenceCollection && effects);
};

inline const char * ResolutionEffectsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ResolutionEffects as T1 "
           "inner join Resolutions as T2 on T2.ResolutionType = T1.ResolutionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ResolutionEffectsPropertyBuilder::AssignProperty(Resolution * resolution, ResolutionEffectReferenceCollection && effects) {
    resolution->SetEffects(std::move(effects));
}

// Linux XP2 RVA 0x2214980
void Resolution::SetAILuaTargetChooser(const char * aILuaTargetChooser) {
    if (aILuaTargetChooser) m_AILuaTargetChooser = ::String::Basic(aILuaTargetChooser);
    else m_AILuaTargetChooser.Clear();
}

// Linux XP2 RVA 0x22149e0
void Resolution::SetAITargetChooser(const char * aITargetChooser) {
    if (aITargetChooser) {
        m_AITargetChooser = ::String::Basic(aITargetChooser);
        m_AITargetChooserHash = GameCore::Utilities::MakeHash(aITargetChooser);
    } else {
        m_AITargetChooser.Clear();
        m_AITargetChooserHash = 0;
    }
}

// Linux XP2 RVA 0x2214a60
void Resolution::SetEarliestEra(const char * earliestEra) {
    if (earliestEra) {
        m_EarliestEra = ::String::Basic(earliestEra);
        m_EarliestEraHash = GameCore::Utilities::MakeHash(earliestEra);
    } else {
        m_EarliestEra.Clear();
        m_EarliestEraHash = 0;
    }
}

// Linux XP2 RVA 0x280cd60
const char * Resolution::GetEffect1Description() const {
    return m_Effect1Description.IsValid() ? m_Effect1Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2214ae0
void Resolution::SetEffect1Description(const char * effect1Description) {
    if (effect1Description) m_Effect1Description = ::String::Basic(effect1Description);
    else m_Effect1Description.Clear();
}

// Linux XP2 RVA 0x280cd90
const char * Resolution::GetEffect2Description() const {
    return m_Effect2Description.IsValid() ? m_Effect2Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2214b40
void Resolution::SetEffect2Description(const char * effect2Description) {
    if (effect2Description) m_Effect2Description = ::String::Basic(effect2Description);
    else m_Effect2Description.Clear();
}

// Linux XP2 RVA 0x2214bb0
void Resolution::SetLatestEra(const char * latestEra) {
    if (latestEra) {
        m_LatestEra = ::String::Basic(latestEra);
        m_LatestEraHash = GameCore::Utilities::MakeHash(latestEra);
    } else {
        m_LatestEra.Clear();
        m_LatestEraHash = 0;
    }
}

// Linux XP2 RVA 0x2214cd0
void Resolution::SetValidationLua(const char * validationLua) {
    if (validationLua) m_ValidationLua = ::String::Basic(validationLua);
    else m_ValidationLua.Clear();
}

// Linux XP2 RVA 0x2214d40
GameCore::Definition::Resolution * ResolutionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226b060
    auto* row = new Resolution();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAILuaTargetChooser(nullptr);
    } else {
        row->SetAILuaTargetChooser(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAITargetChooser(nullptr);
    } else {
        row->SetAITargetChooser(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEarliestEra(nullptr);
    } else {
        row->SetEarliestEra(query->GetText(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEffect1Description(nullptr);
    } else {
        row->SetEffect1Description(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEffect2Description(nullptr);
    } else {
        row->SetEffect2Description(query->GetText(5));
    }
    row->SetIsInjectionOnly(query->GetBool(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLatestEra(nullptr);
    } else {
        row->SetLatestEra(query->GetText(7));
    }
    row->SetName(query->GetText(8));
    row->SetResolutionType(query->GetText(9));
    row->SetTargetKind(query->GetText(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetValidationLua(nullptr);
    } else {
        row->SetValidationLua(query->GetText(11));
    }
    return row;
}

// Linux XP2 RVA 0x22118d0
void ResolveReferences_ResolutionAiChangeCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResolutionCollection & rows, const GameCore::Definition::CongressAiChangeCollection & targets) {
    ResolutionAiChangeCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22118e0
void ResolveReferences_ResolutionEffects(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResolutionCollection & rows, const GameCore::Definition::ResolutionEffectCollection & targets) {
    ResolutionEffectsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2214c30
void Resolution::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2214c50
void Resolution::SetResolutionType(const char * resolutionType) {
    if (resolutionType) {
        m_ResolutionType = resolutionType;
        m_ResolutionTypeHash = GameCore::Utilities::MakeHash(resolutionType);
    } else {
        m_ResolutionType.Empty();
        m_ResolutionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2214c90
void Resolution::SetTargetKind(const char * targetKind) {
    if (targetKind) {
        m_TargetKind = targetKind;
        m_TargetKindHash = GameCore::Utilities::MakeHash(targetKind);
    } else {
        m_TargetKind.Empty();
        m_TargetKindHash = 0;
    }
}

// Linux XP2 RVA 0x2215000
const char * ResolutionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resolutions";
}

// Linux XP2 RVA 0x2215010
const char * ResolutionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AILuaTargetChooser, AITargetChooser, EarliestEra, Effect1Description, "
           "Effect2Description, InjectionOnly, LatestEra, Name, ResolutionType, TargetKind, ValidationLua FROM "
           "Resolutions ORDER BY rowid";
}

} // namespace GameCore::Definition
