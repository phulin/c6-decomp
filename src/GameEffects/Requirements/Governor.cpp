#include "GameEffects/Requirements/Governor.hpp"
#include "GameEffects/RequirementSystem.hpp"

namespace Simulation::Governors {

GovernorRequirement::GovernorRequirement(GovernorQueries queries, std::optional<bool> established)
    : queries_(std::move(queries)), require_established_(established.value_or(true)) {}

namespace req = Requirements;

void GovernorSignals::Dispatch(Signal event, const GameCore::Governor::Instance& governor, Site* city, Int promotion) {
    switch (event) {
    case Signal::established: established.Emit(*city); break;
    case Signal::assigned: assigned.Emit(*city); break;
    case Signal::removed: removed.Emit(*city); break;
    case Signal::promoted: promoted.Emit(governor, promotion); break;
    case Signal::appointed: break;
    }
}

bool GovernorQueries::Register(GameEffects::RequirementSystem& system, Hash type, std::string_view name) const {
    if (name == GameEffects::Requirements::CityHasGovernor::GetTypeName())
        system.leaf_types[type].create = [q = *this] { return std::make_shared<GameEffects::Requirements::CityHasGovernor>(q); };
    else if (name == GameEffects::Requirements::CityHasGovernorWithXTitles::GetTypeName())
        system.leaf_types[type].create = [q = *this] { return std::make_shared<GameEffects::Requirements::CityHasGovernorWithXTitles>(q); };
    else if (name == GameEffects::Requirements::CityHasSpecificGovernorPromotion::GetTypeName())
        system.leaf_types[type].create = [q = *this] {
            return std::make_shared<GameEffects::Requirements::CityHasSpecificGovernorPromotion>(q, -1);
        };
    else return false;
    return true;
}

GovernorRequirement::~GovernorRequirement() { Unsubscribe(); }

void GovernorRequirement::Unsubscribe() {
    if (auto stop = std::exchange(first_, {})) stop();
    if (auto stop = std::exchange(second_, {})) stop();
    if (auto stop = std::exchange(third_, {})) stop();
}

}

namespace GameCore::Governor {

// Linux XP2 RVA 0x2429930
bool Instance::IsEstablished() const { return established; }

} // namespace GameCore::Governor

namespace Simulation::Governors {

const GameCore::Governor::Instance* GovernorRequirement::Assigned() const {
    auto view = queries_.city(GetSubject());
    if (!view) view = queries_.city(GetContext());
    if (!view || !*view) return nullptr;
    const auto* manager = queries_.player((*view)->identity.owner);
    const auto* governor = manager ? manager->GetAssignedGovernor(**view) : nullptr;
    if (!governor || (!governor->IsEstablished() && require_established_)) return nullptr;
    return governor;
}

void GovernorRequirement::CheckCity(const Site& site) {
    auto view = queries_.city(GetSubject());
    if (view && *view && (*view)->key() == site.key()) Invalidate();
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25a8530
CityHasGovernor::CityHasGovernor(Simulation::Governors::GovernorQueries queries, std::optional<bool> established)
    : Simulation::Governors::GovernorRequirement(std::move(queries), established) {}

// Linux XP2 RVA 0x23b1130
std::string_view CityHasGovernor::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_GOVERNOR";
}

// Linux XP2 RVA 0x23b1150
bool CityHasGovernor::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    Unsubscribe();
    if (queries_.arguments) {
        const auto args = queries_.arguments(parameters);
        require_established_ = args.established.value_or(true);
    }
    first_ = queries_.signals.established.Subscribe(
        // Linux XP2 RVA 0x240f930
        [this](const Simulation::Governors::Site& site) { OnGovernorEstablished(site); });
    second_ = queries_.signals.assigned.Subscribe(
        // Linux XP2 RVA 0x240fa10
        [this](const Simulation::Governors::Site& site) { OnGovernorAssigned(site); });
    third_ = queries_.signals.removed.Subscribe(
        // Linux XP2 RVA 0x240faf0
        [this](const Simulation::Governors::Site& site) { OnGovernorRemoved(site); });
    return true;
}

// Linux XP2 RVA 0x23b1430
GameEffects::RequirementState CityHasGovernor::Test() { return Assigned() ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet; }

// Linux XP2 RVA 0x23b14c0
void CityHasGovernor::OnGovernorEstablished(const Simulation::Governors::Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b1540
void CityHasGovernor::OnGovernorAssigned(const Simulation::Governors::Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b15c0
void CityHasGovernor::OnGovernorRemoved(const Simulation::Governors::Site& site) { CheckCity(site); }

CityHasGovernorWithXTitles::CityHasGovernorWithXTitles(Simulation::Governors::GovernorQueries queries,
    std::optional<Simulation::Governors::Int> amount_q8, std::optional<bool> established)
    : Simulation::Governors::GovernorRequirement(std::move(queries), established), amount_q8_(amount_q8) {}

// Linux XP2 RVA 0x23b1640
std::string_view CityHasGovernorWithXTitles::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_GOVERNOR_WITH_X_TITLES";
}

// Linux XP2 RVA 0x23b1660
bool CityHasGovernorWithXTitles::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    Unsubscribe();
    if (queries_.arguments) {
        const auto args = queries_.arguments(parameters);
        require_established_ = args.established.value_or(true);
        amount_q8_ = args.amount_q8;
    }
    titles_ = amount_q8_.value_or(0) >> 8;
    first_ = queries_.signals.established.Subscribe(
        // Linux XP2 RVA 0x240fbd0
        [this](const Simulation::Governors::Site& site) { OnGovernorEstablished(site); });
    second_ = queries_.signals.removed.Subscribe(
        // Linux XP2 RVA 0x240fcb0
        [this](const Simulation::Governors::Site& site) { OnGovernorRemoved(site); });
    third_ = queries_.signals.promoted.Subscribe(
        // Linux XP2 RVA 0x240fd90
        [this](const GameCore::Governor::Instance& governor, Simulation::Governors::Int promotion) { OnGovernorPromoted(governor, promotion); });
    return true;
}

// Linux XP2 RVA 0x23b19b0
GameEffects::RequirementState CityHasGovernorWithXTitles::Test() {
    const auto* governor = Assigned();
    return governor && governor->GetNumTitles() >= titles_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b1a50
void CityHasGovernorWithXTitles::OnGovernorEstablished(const Simulation::Governors::Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b1ad0
void CityHasGovernorWithXTitles::OnGovernorRemoved(const Simulation::Governors::Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b1b50
void CityHasGovernorWithXTitles::OnGovernorPromoted(const GameCore::Governor::Instance&, Simulation::Governors::Int) { Invalidate(); }

CityHasSpecificGovernorPromotion::CityHasSpecificGovernorPromotion(
    Simulation::Governors::GovernorQueries queries, Simulation::Governors::Int promotion, std::optional<bool> established)
    : Simulation::Governors::GovernorRequirement(std::move(queries), established), promotion_(promotion) {}

// Linux XP2 RVA 0x23b1fa0
std::string_view CityHasSpecificGovernorPromotion::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_SPECIFIC_GOVERNOR_PROMOTION_TYPE";
}

// Linux XP2 RVA 0x23b1fc0
bool CityHasSpecificGovernorPromotion::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    Unsubscribe();
    if (queries_.arguments) {
        const auto args = queries_.arguments(parameters);
        require_established_ = args.established.value_or(true);
        promotion_ = args.promotion;
    }
    first_ = queries_.signals.established.Subscribe(
        // Linux XP2 RVA 0x2410030
        [this](const Simulation::Governors::Site& site) { OnGovernorEstablished(site); });
    second_ = queries_.signals.removed.Subscribe(
        // Linux XP2 RVA 0x2410110
        [this](const Simulation::Governors::Site& site) { OnGovernorRemoved(site); });
    return true;
}

// Linux XP2 RVA 0x23b2230
GameEffects::RequirementState CityHasSpecificGovernorPromotion::Test() {
    const auto* governor = Assigned();
    return governor && static_cast<Simulation::Governors::Hash>(promotion_) < governor->promotions.size() &&
           governor->HasPromotion(promotion_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b22e0
void CityHasSpecificGovernorPromotion::OnGovernorEstablished(const Simulation::Governors::Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b2360
void CityHasSpecificGovernorPromotion::OnGovernorRemoved(const Simulation::Governors::Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b1140
void CityHasGovernor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b1650
void CityHasGovernorWithXTitles::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b1fb0
void CityHasSpecificGovernorPromotion::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
