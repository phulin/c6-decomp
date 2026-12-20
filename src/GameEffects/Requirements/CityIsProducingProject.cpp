#include "GameEffects/Requirements/CityIsProducingProject.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace Simulation::Requirements {
namespace ev = Simulation::Modifiers::Events;

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23774e0
void CityIsProducingProject::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2504180
CityIsProducingProject::CityIsProducingProject(Simulation::Modifiers::Events::SocietyBindings& data) : data_(data) {}

// Linux XP2 RVA 0x23775c0
// Linux XP2 RVA 0x2377620
CityIsProducingProject::~CityIsProducingProject() {
    if (m_OnTurnBeginsHandle) m_OnTurnBeginsHandle();
}

// Linux XP2 RVA 0x23774f0
bool CityIsProducingProject::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters, [this](const Object& object) { return data_.Resolve(object); });
    if (m_OnTurnBeginsHandle) m_OnTurnBeginsHandle();
    m_OnTurnBeginsHandle = data_.Signals().player_turn_start.Subscribe(
        // Linux XP2 RVA 0x23fed00
        [this](int player) { OnTurnBegins(player); });
    return true;
}

// Linux XP2 RVA 0x2377640
GameEffects::RequirementState CityIsProducingProject::Test() {
    const auto* ref = dynamic_cast<const Simulation::Modifiers::Events::CityInterface*>(data_.Resolve(GetSubject()).get());
    const auto* city = ref ? ref->GetCity() : nullptr;
    if (!city || city->GetBuildQueue().IsEmpty()) return GameEffects::RequirementState::NotMet;
    return city->GetBuildQueue().Front()->GetProjectType() != -1 ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23776b0
void CityIsProducingProject::OnTurnBegins(int player) {
    const auto* ref = dynamic_cast<const Simulation::Modifiers::Events::PlayerInterface*>(data_.Resolve(GetSubject()).get());
    if (ref && int(ref->GetPlayerId()) == player) Invalidate();
}

} // namespace GameEffects::Requirements
