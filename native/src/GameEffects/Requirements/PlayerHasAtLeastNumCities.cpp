#include "GameEffects/Requirements/PlayerHasAtLeastNumCities.hpp"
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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bc000
const char * PlayerHasAtLeastNumCities::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUMBER_CITIES"; }

// Linux XP2 RVA 0x23bc010
void PlayerHasAtLeastNumCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bc2e0
// Linux XP2 RVA 0x23bc3b0
PlayerHasAtLeastNumCities::~PlayerHasAtLeastNumCities() {
    m_OnCityOccupiedHandle.Unsubscribe();
    m_OnLastCityOccupiedHandle.Unsubscribe();
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bc3d0
RequirementState PlayerHasAtLeastNumCities::Test() {
    const auto* view = GetContext()->QueryInterface<IPlayerInterface>();
    if (view) {
        if (view->GetPlayer()->GetStats().GetNumCities() >= m_iNumCities)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
