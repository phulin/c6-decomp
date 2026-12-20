#include "GameEffects/Requirements/PlayerIsHuman.hpp"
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

// Linux XP2 RVA 0x2386140
bool GameEffects::Requirements::PlayerIsHuman::IsEphemeral() const {
    return true;
}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386120
const char * PlayerIsHuman::GetTypeName() { return "REQUIREMENT_PLAYER_IS_HUMAN"; }

// Linux XP2 RVA 0x2386130
void PlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386280
// Linux XP2 RVA 0x2386300
PlayerIsHuman::~PlayerIsHuman() {
    m_OnPlayerConnectedHandle.Unsubscribe();
    m_OnPlayerDisconnectedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
