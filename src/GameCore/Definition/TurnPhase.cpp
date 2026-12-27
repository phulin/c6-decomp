#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/TurnPhase.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/TurnSegment.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "au/GameCore/Definition/TurnPhase.cpp.h"

namespace GameCore::Definition {













// Linux XP2 RVA 0x221a6e0
void TurnPhase::SetActiveSegmentType(const char * activeSegmentType) {
    if (activeSegmentType) m_ActiveSegmentType = activeSegmentType;
    else m_ActiveSegmentType.Empty();
    m_ActiveSegmentTypeHash = activeSegmentType ? GameCore::Utilities::MakeHash(activeSegmentType) : 0;
}



// Linux XP2 RVA 0x221a720
void TurnPhase::SetInactiveSegmentType(const char * inactiveSegmentType) {
    if (inactiveSegmentType) m_InactiveSegmentType = ::String::Basic(inactiveSegmentType);
    else m_InactiveSegmentType.Clear();
    m_InactiveSegmentTypeHash = inactiveSegmentType ? GameCore::Utilities::MakeHash(inactiveSegmentType) : 0;
}







// Linux XP2 RVA 0x221a7a0
void TurnPhase::SetTurnMode(const char * turnMode) {
    if (turnMode) m_TurnMode = turnMode;
    else m_TurnMode.Empty();
    m_TurnModeHash = turnMode ? GameCore::Utilities::MakeHash(turnMode) : 0;
}



// Linux XP2 RVA 0x221a7e0
void TurnPhase::SetTurnPhaseType(const char * turnPhaseType) {
    if (turnPhaseType) m_TurnPhaseType = turnPhaseType;
    else m_TurnPhaseType.Empty();
    m_TurnPhaseTypeHash = turnPhaseType ? GameCore::Utilities::MakeHash(turnPhaseType) : 0;
}







} // namespace GameCore::Definition
