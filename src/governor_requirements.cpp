#include "c6/governor_requirements.hpp"

namespace c6::governors {
namespace req = requirements;

void GovernorSignals::Dispatch(Signal event, const Instance& governor, Site* city, Int promotion) {
    switch (event) {
    case Signal::established: established.Emit(*city); break;
    case Signal::assigned: assigned.Emit(*city); break;
    case Signal::removed: removed.Emit(*city); break;
    case Signal::promoted: promoted.Emit(governor, promotion); break;
    case Signal::appointed: break;
    }
}

GovernorRequirement::~GovernorRequirement() { Unsubscribe(); }

void GovernorRequirement::Unsubscribe() {
    if (auto stop = std::exchange(third_, {})) stop();
    if (auto stop = std::exchange(second_, {})) stop();
    if (auto stop = std::exchange(first_, {})) stop();
}

// Linux XP2 RVA 0x2429930
bool Instance::IsEstablished() const { return established; }

const Instance* GovernorRequirement::Assigned() const {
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

// Linux XP2 RVA 0x23b1150
bool CityHasGovernor::OnInitialize(const req::Parameters&) {
    Unsubscribe();
    first_ = queries_.signals.established.Subscribe(
        // Linux XP2 RVA 0x240f930
        [this](const Site& site) { OnGovernorEstablished(site); });
    second_ = queries_.signals.assigned.Subscribe(
        // Linux XP2 RVA 0x240fa10
        [this](const Site& site) { OnGovernorAssigned(site); });
    third_ = queries_.signals.removed.Subscribe(
        // Linux XP2 RVA 0x240faf0
        [this](const Site& site) { OnGovernorRemoved(site); });
    return true;
}

// Linux XP2 RVA 0x23b1430
req::State CityHasGovernor::Test() { return Assigned() ? req::Met : req::NotMet; }

// Linux XP2 RVA 0x23b14c0
void CityHasGovernor::OnGovernorEstablished(const Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b1540
void CityHasGovernor::OnGovernorAssigned(const Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b15c0
void CityHasGovernor::OnGovernorRemoved(const Site& site) { CheckCity(site); }

CityHasGovernorWithXTitles::CityHasGovernorWithXTitles(GovernorQueries queries,
    std::optional<Int> amount_q8, std::optional<bool> established)
    : GovernorRequirement(std::move(queries), established), amount_q8_(amount_q8) {}

// Linux XP2 RVA 0x23b1660
bool CityHasGovernorWithXTitles::OnInitialize(const req::Parameters&) {
    Unsubscribe();
    titles_ = amount_q8_.value_or(0) >> 8;
    first_ = queries_.signals.established.Subscribe(
        // Linux XP2 RVA 0x240fbd0
        [this](const Site& site) { OnGovernorEstablished(site); });
    second_ = queries_.signals.removed.Subscribe(
        // Linux XP2 RVA 0x240fcb0
        [this](const Site& site) { OnGovernorRemoved(site); });
    third_ = queries_.signals.promoted.Subscribe(
        // Linux XP2 RVA 0x240fd90
        [this](const Instance& governor, Int promotion) { OnGovernorPromoted(governor, promotion); });
    return true;
}

// Linux XP2 RVA 0x23b19b0
req::State CityHasGovernorWithXTitles::Test() {
    const auto* governor = Assigned();
    return governor && governor->GetNumTitles() >= titles_ ? req::Met : req::NotMet;
}

// Linux XP2 RVA 0x23b1a50
void CityHasGovernorWithXTitles::OnGovernorEstablished(const Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b1ad0
void CityHasGovernorWithXTitles::OnGovernorRemoved(const Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b1b50
void CityHasGovernorWithXTitles::OnGovernorPromoted(const Instance&, Int) { Invalidate(); }

CityHasSpecificGovernorPromotion::CityHasSpecificGovernorPromotion(
    GovernorQueries queries, Int promotion, std::optional<bool> established)
    : GovernorRequirement(std::move(queries), established), promotion_(promotion) {}

// Linux XP2 RVA 0x23b1fc0
bool CityHasSpecificGovernorPromotion::OnInitialize(const req::Parameters&) {
    Unsubscribe();
    first_ = queries_.signals.established.Subscribe(
        // Linux XP2 RVA 0x2410030
        [this](const Site& site) { OnGovernorEstablished(site); });
    second_ = queries_.signals.removed.Subscribe(
        // Linux XP2 RVA 0x2410110
        [this](const Site& site) { OnGovernorRemoved(site); });
    return true;
}

// Linux XP2 RVA 0x23b2230
req::State CityHasSpecificGovernorPromotion::Test() {
    const auto* governor = Assigned();
    return governor && governor->HasPromotion(promotion_) ? req::Met : req::NotMet;
}

// Linux XP2 RVA 0x23b22e0
void CityHasSpecificGovernorPromotion::OnGovernorEstablished(const Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b2360
void CityHasSpecificGovernorPromotion::OnGovernorRemoved(const Site& site) { CheckCity(site); }

} // namespace c6::governors
