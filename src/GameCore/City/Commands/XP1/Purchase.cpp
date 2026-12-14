#include "GameCore/City/Commands/XP1/Purchase.hpp"
#include "GameCore/City/Gold.hpp"

namespace GameCore::City::Commands::XP1 {

// Linux XP2 RVA 0x2820660
void Purchase::Register(Manager& manager) {
    manager.Register(Create());
}

std::shared_ptr<BaseHandler::Payload> Purchase::NewParameters() const {
    return ClassParameters::MakeParameters();
}

// Linux XP2 RVA 0x2821300
bool Purchase::MakeRequest(const Manager& manager, Id district, c6::city_command_requests::Request& out) {
    auto* parameters = Prepare(manager, out);
    if (!dynamic_cast<ClassParameters*>(parameters)) return false;
    c6::CityPurchase::SetDistrictParameters(district, parameters);
    return true;
}

// Linux XP2 RVA 0x28213b0
bool Purchase::MakeRequest(const Manager& manager, Id district, const c6::PlotCoord&,
                           c6::city_command_requests::Request& out) {
    auto* parameters = Prepare(manager, out);
    if (!dynamic_cast<ClassParameters*>(parameters)) return false;
    // Both overloads use slot 0x80. The coordinate argument is discarded.
    c6::CityPurchase::SetDistrictParameters(district, parameters);
    return true;
}

// Linux XP2 RVA 0x2820690
std::unique_ptr<Purchase> Purchase::Create() {
    return std::make_unique<Purchase>();
}

// Linux XP2 RVA 0x2820700
Purchase::Purchase() = default;

// Linux XP2 RVA 0x2821540
Purchase::~Purchase() = default;

bool Purchase::CanStart(const c6::CityCommandManager& manager, const c6::CityCommand& request,
                        bool preview, c6::CityCommandResults* results) const {
    const auto* item = std::get_if<c6::PurchaseRequest>(&request.parameters);
    return manager.purchase && item && manager.purchase->CanStartXP1(*item, preview,
        results ? &results->plots : nullptr, results ? &results->production : nullptr);
}

bool Purchase::Start(const c6::CityCommandManager& manager, const c6::CityCommand& request) const {
    const auto* item = std::get_if<c6::PurchaseRequest>(&request.parameters);
    return manager.purchase && item && manager.purchase->StartXP1(*item, manager.context);
}

} // namespace GameCore::City::Commands::XP1
