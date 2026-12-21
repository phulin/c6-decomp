#include "GameEffects/Requirements/PlayerPopulationLead.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c2b20
const char * PlayerPopulationLead::GetTypeName() { return "REQUIREMENT_PLAYER_POPULATION_LEAD"; }

// Linux XP2 RVA 0x23c2b30
void PlayerPopulationLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c2ec0
void PlayerPopulationLead::OnPopulationChanged() {
    Invalidate();
}

// Linux XP2 RVA 0x23c2d60
// Linux XP2 RVA 0x23c2de0
PlayerPopulationLead::~PlayerPopulationLead() {
    m_OnCityConstructedHandle.Unsubscribe();
    m_OnCityPopulationChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c2e00
RequirementState PlayerPopulationLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetPopulation();
    const auto b = subject->GetStats().GetPopulation();
    const auto delta = static_cast<unsigned>(a) - b;
    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);
    if (magnitude >= m_MinimumDelta) {
        if (m_PopulationRatio > 0) {
            if (b >= a * m_PopulationRatio) return RequirementState::Met;
        } else if (a >= -(b * m_PopulationRatio)) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
