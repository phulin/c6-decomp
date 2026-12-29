#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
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
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221a9d0
void TurnSegment::SetName(const char * name) {
    if (name) m_Name = ::String::Basic(name);
    else m_Name.Clear();
}

// Linux XP2 RVA 0x221aa30
void TurnSegment::SetSound(const char * sound) {
    if (sound) m_Sound = ::String::Basic(sound);
    else m_Sound.Clear();
}

// Linux XP2 RVA 0x221aad0
GameCore::Definition::TurnSegment * TurnSegmentCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2273130
    auto* row = new TurnSegment();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowStrategicCommands(query->GetBool(1));
    row->SetIsAllowTacticalCommands(query->GetBool(2));
    row->SetIsAllowTurnUnready(query->GetBool(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSound(nullptr);
    } else {
        row->SetSound(query->GetText(5));
    }
    row->SetTimeLimit_Base(query->GetInt(6));
    row->SetTimeLimit_PerCity(query->GetInt(7));
    row->SetTimeLimit_PerUnit(query->GetInt(8));
    row->SetTurnSegmentType(query->GetText(9));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnSegment.parts/TurnSegment.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221aa90
void TurnSegment::SetTurnSegmentType(const char * turnSegmentType) {
    if (turnSegmentType) {
        m_TurnSegmentType = turnSegmentType;
        m_TurnSegmentTypeHash = GameCore::Utilities::MakeHash(turnSegmentType);
    } else {
        m_TurnSegmentType.Empty();
        m_TurnSegmentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221ac80
const char * TurnSegmentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TurnSegments";
}

// Linux XP2 RVA 0x221ac90
const char * TurnSegmentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowStrategicCommands, AllowTacticalCommands, AllowTurnUnready, Name, Sound, "
           "TimeLimit_Base, TimeLimit_PerCity, TimeLimit_PerUnit, TurnSegmentType FROM TurnSegments ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
