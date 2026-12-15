#include "GameCore/City/Commands/Purchase.hpp"
#include "GameCore/City/Gold.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281c900
void Purchase::Register(Manager& manager) {
    manager.Register(Create());
}

// Linux XP2 RVA 0x281d580
std::shared_ptr<BaseHandler::Payload> Purchase::NewParameters() const {
    return std::shared_ptr<Payload>(new ClassParameters);
}

// Linux XP2 RVA 0x281dca0
Purchase::ClassParameters* Purchase::EditParameters(Payload* parameters) const {
    return static_cast<ClassParameters*>(parameters);
}

// Linux XP2 RVA 0x281dcb0
const Purchase::ClassParameters* Purchase::GetParameters(const Payload* parameters) const {
    return static_cast<const ClassParameters*>(parameters);
}

BaseHandler::Payload* Purchase::Prepare(const Manager& manager, Simulation::CityCommandRequests::Request& out) {
    const auto* handler = manager.GetHandlerFromHash(Simulation::CityCommand::purchase);
    if (!handler) return nullptr;
    out.type = handler->GetType();
    out.parameters = handler->NewParameters();
    return dynamic_cast<ClassParameters*>(out.parameters.get());
}

// Linux XP2 RVA 0x281d710
bool Purchase::MakeRequest(const Manager& manager, Id building, Simulation::CityCommandRequests::Request& out) {
    auto* parameters = Prepare(manager, out);
    if (!parameters) return false;
    Simulation::CityPurchase::SetBuildingParameters(building, parameters);
    return true;
}

// Linux XP2 RVA 0x281d880
bool Purchase::MakeRequest(const Manager& manager, Id unit, Id formation, Simulation::CityCommandRequests::Request& out) {
    auto* parameters = Prepare(manager, out);
    if (!parameters) return false;
    Simulation::CityPurchase::SetUnitParameters(unit, formation, parameters);
    return true;
}

bool Purchase::UpdatesBlocking(const Simulation::CityCommandManager& manager) const {
    return manager.purchase && manager.purchase->UpdatesEndTurnBlockingState();
}

// Linux XP2 RVA 0x281c930
std::unique_ptr<Purchase> Purchase::Create() {
    return std::make_unique<Purchase>();
}

// Linux XP2 RVA 0x281c970
Purchase::Purchase() { hash = Simulation::CityCommand::purchase; }

// Linux XP2 RVA 0x281dc80
Purchase::~Purchase() = default;

bool Purchase::CanStart(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request,
                        bool preview, Simulation::CityCommandResults* results) const {
    const auto* item = std::get_if<Simulation::PurchaseRequest>(&request.parameters);
    return manager.purchase && item && manager.purchase->CanStartBase(*item, preview,
        results ? &results->plots : nullptr, results ? &results->production : nullptr);
}

bool Purchase::Start(const Simulation::CityCommandManager& manager, const Simulation::CityCommand& request) const {
    const auto* item = std::get_if<Simulation::PurchaseRequest>(&request.parameters);
    return manager.purchase && item && manager.purchase->StartBase(*item, manager.context);
}

bool Purchase::Supported() const { return true; }

} // namespace GameCore::City::Commands
