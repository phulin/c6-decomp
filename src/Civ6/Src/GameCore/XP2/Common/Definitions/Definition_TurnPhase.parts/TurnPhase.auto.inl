#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
namespace GameCore::Definition {
inline void TurnPhase::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline int32 TurnPhase::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 TurnPhase::GetActiveSegmentTypeHash() const {
    return m_ActiveSegmentTypeHash;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetActiveSegmentType(const char * activeSegmentType) {
    if (activeSegmentType) {
        m_ActiveSegmentType = activeSegmentType;
        m_ActiveSegmentTypeHash = GameCore::Utilities::MakeHash(activeSegmentType);
    } else {
        m_ActiveSegmentType.Empty();
        m_ActiveSegmentTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetID(const GameCore::Optional<int> & iD) {
    m_ID = iD;
}
}
namespace GameCore::Definition {
inline int32 TurnPhase::GetPhaseOrder() const {
    return m_PhaseOrder;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetPhaseOrder(int32 phaseOrder) {
    m_PhaseOrder = phaseOrder;
}
}
namespace GameCore::Definition {
inline uint32 TurnPhase::GetTurnModeHash() const {
    return m_TurnModeHash;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetTurnMode(const char * turnMode) {
    if (turnMode) {
        m_TurnMode = turnMode;
        m_TurnModeHash = GameCore::Utilities::MakeHash(turnMode);
    } else {
        m_TurnMode.Empty();
        m_TurnModeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline uint32 TurnPhase::GetTurnPhaseTypeHash() const {
    return m_TurnPhaseTypeHash;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetTurnPhaseType(const char * turnPhaseType) {
    if (turnPhaseType) {
        m_TurnPhaseType = turnPhaseType;
        m_TurnPhaseTypeHash = GameCore::Utilities::MakeHash(turnPhaseType);
    } else {
        m_TurnPhaseType.Empty();
        m_TurnPhaseTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline const TurnSegment * TurnPhase::GetActiveSegment() const {
    return m_ActiveSegment;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetActiveSegment(const TurnSegment * activeSegment) {
    m_ActiveSegment = activeSegment;
}
}
namespace GameCore::Definition {
inline void TurnPhase::SetInactiveSegment(const TurnSegment * inactiveSegment) {
    m_InactiveSegment = inactiveSegment;
}
}
