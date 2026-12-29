#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/RandomEvents.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class TurnPhaseActiveSegmentPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseActiveSegmentPropertyBuilder> {
public:
    // XP2 declaration 0x2323790
    static const char * GetPropertySql();
    // XP2 declaration 0x2323800
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * activeSegment);
};

inline const char * TurnPhaseActiveSegmentPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TurnSegments as T1 "
           "inner join TurnPhases as T2 on T2.ActiveSegmentType = T1.TurnSegmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void TurnPhaseActiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase * row, const GameCore::Definition::TurnSegment * value) {
    row->SetActiveSegment(value);
}

class TurnPhaseInactiveSegmentPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TurnPhaseInactiveSegmentPropertyBuilder> {
public:
    // XP2 declaration 0x2323830
    static const char * GetPropertySql();
    // XP2 declaration 0x2323840
    static void AssignProperty(GameCore::Definition::TurnPhase * turnPhase, const GameCore::Definition::TurnSegment * inactiveSegment);
};

inline const char * TurnPhaseInactiveSegmentPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TurnSegments as T1 "
           "inner join TurnPhases as T2 on T2.InactiveSegmentType = T1.TurnSegmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void TurnPhaseInactiveSegmentPropertyBuilder::AssignProperty(GameCore::Definition::TurnPhase * row, const GameCore::Definition::TurnSegment * value) {
    row->SetInactiveSegment(value);
}

// Linux XP2 RVA 0x221a720
void TurnPhase::SetInactiveSegmentType(const char * inactiveSegmentType) {
    if (inactiveSegmentType) {
        m_InactiveSegmentType = ::String::Basic(inactiveSegmentType);
        m_InactiveSegmentTypeHash = GameCore::Utilities::MakeHash(inactiveSegmentType);
    } else {
        m_InactiveSegmentType.Clear();
        m_InactiveSegmentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221a820
TurnPhase * TurnPhaseCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2272e60
    auto* row = new TurnPhase();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActiveSegmentType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetID(Optional<int>(nullptr));
    } else {
        row->SetID(Optional<int>(query->GetInt(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInactiveSegmentType(nullptr);
    } else {
        row->SetInactiveSegmentType(query->GetText(3));
    }
    row->SetPhaseOrder(query->GetInt(4));
    row->SetTurnMode(query->GetText(5));
    row->SetTurnPhaseType(query->GetText(6));
    return row;
}

// Linux XP2 RVA 0x2211e10
void ResolveReferences_TurnPhaseActiveSegment(::Database::IDatabaseConnection1 * db, GameCore::Definition::TurnPhaseCollection & rows, const GameCore::Definition::TurnSegmentCollection & targets) {
    TurnPhaseActiveSegmentPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211e20
void ResolveReferences_TurnPhaseInactiveSegment(::Database::IDatabaseConnection1 * db, GameCore::Definition::TurnPhaseCollection & rows, const GameCore::Definition::TurnSegmentCollection & targets) {
    TurnPhaseInactiveSegmentPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a6e0
void TurnPhase::SetActiveSegmentType(const char * activeSegmentType) {
    if (activeSegmentType) {
        m_ActiveSegmentType = activeSegmentType;
        m_ActiveSegmentTypeHash = GameCore::Utilities::MakeHash(activeSegmentType);
    } else {
        m_ActiveSegmentType.Empty();
        m_ActiveSegmentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221a7a0
void TurnPhase::SetTurnMode(const char * turnMode) {
    if (turnMode) {
        m_TurnMode = turnMode;
        m_TurnModeHash = GameCore::Utilities::MakeHash(turnMode);
    } else {
        m_TurnMode.Empty();
        m_TurnModeHash = 0;
    }
}

// Linux XP2 RVA 0x221a7e0
void TurnPhase::SetTurnPhaseType(const char * turnPhaseType) {
    if (turnPhaseType) {
        m_TurnPhaseType = turnPhaseType;
        m_TurnPhaseTypeHash = GameCore::Utilities::MakeHash(turnPhaseType);
    } else {
        m_TurnPhaseType.Empty();
        m_TurnPhaseTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221a9b0
const char * TurnPhaseCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TurnPhases";
}

// Linux XP2 RVA 0x221a9c0
const char * TurnPhaseCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ActiveSegmentType, ID, InactiveSegmentType, PhaseOrder, TurnMode, TurnPhaseType FROM "
           "TurnPhases ORDER BY rowid";
}

} // namespace GameCore::Definition
