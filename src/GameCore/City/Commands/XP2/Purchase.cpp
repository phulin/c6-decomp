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

bool Purchase::CanStart(const c6::CityCommandManager& manager, const c6::CityCommand& request,
                        bool preview, c6::CityCommandResults* results) const {
    const auto* item = std::get_if<c6::PurchaseRequest>(&request.parameters);
    return manager.purchase && item && manager.purchase->CanStart(*item, preview,
        results ? &results->plots : nullptr, results ? &results->production : nullptr);
}

bool Purchase::Start(const c6::CityCommandManager& manager, const c6::CityCommand& request) const {
    const auto* item = std::get_if<c6::PurchaseRequest>(&request.parameters);
    return manager.purchase && item && manager.purchase->Start(*item, manager.context);
}

} // namespace GameCore::City::Commands::XP2
