#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_Damage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Frequency.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class RandomEventDamageCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventDamageCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage> > {
public:
    // XP2 declaration 0x229c7c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c880
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection);
};

inline const char * RandomEventDamageCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_Damages as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void RandomEventDamageCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_DamageReferenceCollection && damageCollection) {
    randomEvent->SetDamageCollection(std::move(damageCollection));
}

class RandomEventFrequencyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency> > {
public:
    // XP2 declaration 0x229cb70
    static const char * GetPropertySql();
    // XP2 declaration 0x229cc00
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection);
};

inline const char * RandomEventFrequencyCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_Frequencies as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void RandomEventFrequencyCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_FrequencyReferenceCollection && frequencyCollection) {
    randomEvent->SetFrequencyCollection(std::move(frequencyCollection));
}

class RandomEventNaturalWonderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229cef0
    static const char * GetPropertySql();
    // XP2 declaration 0x229cf00
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, const GameCore::Definition::Feature * naturalWonderReference);
};

inline const char * RandomEventNaturalWonderReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join RandomEvents as T2 on T2.NaturalWonder = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void RandomEventNaturalWonderReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * row, const GameCore::Definition::Feature * value) {
    row->SetNaturalWonderReference(value);
}

class RandomEventPillagedImprovementCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement> > {
public:
    // XP2 declaration 0x229cf20
    static const char * GetPropertySql();
    // XP2 declaration 0x229cfb0
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection);
};

inline const char * RandomEventPillagedImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_PillagedImprovements as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void RandomEventPillagedImprovementCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection) {
    randomEvent->SetPillagedImprovementCollection(std::move(pillagedImprovementCollection));
}

class RandomEventTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain> > {
public:
    // XP2 declaration 0x229d2a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229d330
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection);
};

inline const char * RandomEventTerrainCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_Terrains as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void RandomEventTerrainCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_TerrainReferenceCollection && terrainCollection) {
    randomEvent->SetTerrainCollection(std::move(terrainCollection));
}

class RandomEventYieldCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield> > {
public:
    // XP2 declaration 0x229d620
    static const char * GetPropertySql();
    // XP2 declaration 0x229d6b0
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection);
};

inline const char * RandomEventYieldCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_Yields as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void RandomEventYieldCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_YieldReferenceCollection && yieldCollection) {
    randomEvent->SetYieldCollection(std::move(yieldCollection));
}

// Linux XP2 RVA 0x2208540
void RandomEvent::SetEffectOperatorType(const char * effectOperatorType) {
    if (effectOperatorType) {
        m_EffectOperatorType = effectOperatorType;
        m_EffectOperatorTypeHash = GameCore::Utilities::MakeHash(effectOperatorType);
    } else {
        m_EffectOperatorType.Clear();
        m_EffectOperatorTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22085c0
void RandomEvent::SetEffectString(const char * effectString) {
    if (effectString) m_EffectString = effectString;
    else m_EffectString.Clear();
}

// Linux XP2 RVA 0x2208620
void RandomEvent::SetIconLarge(const char * iconLarge) {
    if (iconLarge) m_IconLarge = iconLarge;
    else m_IconLarge.Clear();
}

// Linux XP2 RVA 0x2208690
void RandomEvent::SetIconSmall(const char * iconSmall) {
    if (iconSmall) m_IconSmall = iconSmall;
    else m_IconSmall.Clear();
}

// Linux XP2 RVA 0x2208700
void RandomEvent::SetLongDescription(const char * longDescription) {
    if (longDescription) m_LongDescription = longDescription;
    else m_LongDescription.Clear();
}

// Linux XP2 RVA 0x2208790
void RandomEvent::SetNaturalWonder(const char * naturalWonder) {
    if (naturalWonder) m_NaturalWonder = naturalWonder;
    else m_NaturalWonder.Clear();
}

// Linux XP2 RVA 0x227f3c0
// Linux XP2 RVA 0x227f480

// Linux XP2 RVA 0x2208840
GameCore::Definition::RandomEvent * RandomEventCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245100
    auto* row = new RandomEvent();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAvoidTerritory(query->GetBool(1));
    row->SetChanceIncreasePerDegree(query->GetInt(2));
    row->SetClimateChangePoints(query->GetInt(3));
    row->SetDescription(query->GetText(4));
    row->SetDuration(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEffectOperatorType(nullptr);
    } else {
        row->SetEffectOperatorType(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetEffectString(nullptr);
    } else {
        row->SetEffectString(query->GetText(7));
    }
    row->SetFertilityRemovalChance(query->GetInt(8));
    row->SetIsGlobal(query->GetBool(9));
    row->SetIsHaltsFloodFertility(query->GetBool(10));
    row->SetIsHaltsStormFertility(query->GetBool(11));
    row->SetHexes(query->GetInt(12));
    row->SetIceLoss(query->GetInt(13));
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIconLarge(nullptr);
    } else {
        row->SetIconLarge(query->GetText(14));
    }
    if (query->ColumnType(15) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIconSmall(nullptr);
    } else {
        row->SetIconSmall(query->GetText(15));
    }
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetLongDescription(nullptr);
    } else {
        row->SetLongDescription(query->GetText(16));
    }
    row->SetMinTurnAtRisk(query->GetInt(17));
    row->SetMitigatedYieldReduction(query->GetInt(18));
    row->SetMovement(query->GetInt(19));
    row->SetName(query->GetText(20));
    if (query->ColumnType(21) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetNaturalWonder(nullptr);
    } else {
        row->SetNaturalWonder(query->GetText(21));
    }
    row->SetRandomEventType(query->GetText(22));
    row->SetSeverity(query->GetInt(23));
    row->SetSpacing(query->GetInt(24));
    row->SetIsTargetCities(query->GetBool(25));
    row->SetIsUnitTriggered(query->GetBool(26));
    return row;
}

// Linux XP2 RVA 0x2208c40
void ResolveReferences_RandomEventDamageCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_DamageCollection & targets) {
    RandomEventDamageCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c50
void ResolveReferences_RandomEventFrequencyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_FrequencyCollection & targets) {
    RandomEventFrequencyCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c60
void ResolveReferences_RandomEventNaturalWonderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::FeatureCollection & targets) {
    RandomEventNaturalWonderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c70
void ResolveReferences_RandomEventPillagedImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_PillagedImprovementCollection & targets) {
    RandomEventPillagedImprovementCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c80
void ResolveReferences_RandomEventTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_TerrainCollection & targets) {
    RandomEventTerrainCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208c90
void ResolveReferences_RandomEventYieldCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & rows, const GameCore::Definition::RandomEvent_YieldCollection & targets) {
    RandomEventYieldCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208520
void RandomEvent::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2208770
void RandomEvent::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2208800
void RandomEvent::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2208c20
const char * RandomEventCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvents";
}

// Linux XP2 RVA 0x2208c30
const char * RandomEventCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AvoidTerritory, ChanceIncreasePerDegree, ClimateChangePoints, Description, Duration, "
           "EffectOperatorType, EffectString, FertilityRemovalChance, Global, HaltsFloodFertility, "
           "HaltsStormFertility, Hexes, IceLoss, IconLarge, IconSmall, LongDescription, MinTurnAtRisk, "
           "MitigatedYieldReduction, Movement, Name, NaturalWonder, RandomEventType, Severity, Spacing, "
           "TargetCities, UnitTriggered FROM RandomEvents ORDER BY rowid";
}

} // namespace GameCore::Definition
