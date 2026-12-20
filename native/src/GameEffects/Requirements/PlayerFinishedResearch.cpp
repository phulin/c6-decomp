#include "GameEffects/Requirements/PlayerFinishedResearch.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237eaa0
const char * PlayerFinishedResearch::GetTypeName() { return "REQUIREMENT_PLAYER_FINISHED_RESEARCH"; }

// Linux XP2 RVA 0x237eab0
void PlayerFinishedResearch::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237ec80
// Linux XP2 RVA 0x237ed00
PlayerFinishedResearch::~PlayerFinishedResearch() {
    m_OnTechnologyResearchedHandle.Unsubscribe();
    m_OnCivicCulturevatedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
