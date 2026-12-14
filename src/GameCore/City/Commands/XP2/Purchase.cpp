#include "GameCore/City/Commands/XP2/Purchase.hpp"
#include "GameCore/City/Gold.hpp"

namespace GameCore::City::Commands::XP2 {

// Linux XP2 RVA 0x2704f60
std::unique_ptr<Purchase> Purchase::Create() {
    return std::make_unique<Purchase>();
}

// Linux XP2 RVA 0x2704fd0
Purchase::Purchase() = default;

// Linux XP2 RVA 0x2705d10
Purchase::~Purchase() = default;

bool Purchase::CanStart(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request,
                        bool preview, Simulation::CityCommandResults* results) const {
    const auto* item = std::get_if<Simulation::PurchaseRequest>(&request.parameters);
    return manager.purchase && item && manager.purchase->CanStart(*item, preview,
        results ? &results->plots : nullptr, results ? &results->production : nullptr);
}

bool Purchase::Start(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request) const {
    const auto* item = std::get_if<Simulation::PurchaseRequest>(&request.parameters);
    return manager.purchase && item && manager.purchase->Start(*item, manager.context);
}

} // namespace GameCore::City::Commands::XP2
