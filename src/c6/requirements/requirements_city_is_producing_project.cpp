#include "c6/requirements/requirements_city_is_producing_project.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/modifiers/modifier_arguments.hpp"

namespace c6::requirements {
namespace ev = c6::modifiers::events;

// Linux XP2 RVA 0x23774e0
void CityIsProducingProject::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2504180
CityIsProducingProject::CityIsProducingProject(ev::SocietyBindings& data) : data_(data) {}

// Linux XP2 RVA 0x23775c0
// Linux XP2 RVA 0x2377620
CityIsProducingProject::~CityIsProducingProject() {
    if (m_OnTurnBeginsHandle) m_OnTurnBeginsHandle();
}

// Linux XP2 RVA 0x23774f0
bool CityIsProducingProject::OnInitialize(const Parameters& parameters) {
    modifiers::ArgumentProcessor args(parameters, [this](const Object& object) { return data_.Resolve(object); });
    if (m_OnTurnBeginsHandle) m_OnTurnBeginsHandle();
    m_OnTurnBeginsHandle = data_.Signals().player_turn_start.Subscribe(
        // Linux XP2 RVA 0x23fed00
        [this](int player) { OnTurnBegins(player); });
    return true;
}

// Linux XP2 RVA 0x2377640
State CityIsProducingProject::Test() {
    const auto* ref = dynamic_cast<const ev::CityInterface*>(data_.Resolve(GetSubject()).get());
    const auto* city = ref ? ref->GetCity() : nullptr;
    if (!city || city->GetBuildQueue().IsEmpty()) return NotMet;
    return city->GetBuildQueue().Front()->GetProjectType() != -1 ? Met : NotMet;
}

// Linux XP2 RVA 0x23776b0
void CityIsProducingProject::OnTurnBegins(int player) {
    const auto* ref = dynamic_cast<const ev::PlayerInterface*>(data_.Resolve(GetSubject()).get());
    if (ref && ref->GetPlayerId() == player) Invalidate();
}

} // namespace c6::requirements
