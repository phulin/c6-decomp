#include "GameEffects/Requirements/PlayerHasSameGovernment.hpp"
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

// Linux XP2 RVA 0x2385120
const char * PlayerHasSameGovernment::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_SAME_GOVERNMENT"; }

// Linux XP2 RVA 0x2385130
void PlayerHasSameGovernment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23851f0
// Linux XP2 RVA 0x2385250
PlayerHasSameGovernment::~PlayerHasSameGovernment() {
    m_OnGovernmentChangedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
