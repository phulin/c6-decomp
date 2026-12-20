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

} // namespace GameEffects::Requirements
