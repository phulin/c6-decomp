#include "Simulation/CityTransfer/Destroy.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/Commands/Relocation.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "ConstructionFixture.hpp"

#include <stdexcept>
#include <utility>

namespace {
using namespace Simulation;

template<class Handler, class Payload, class... Args>
void check_raw(Args&... args) {
    Payload payload{args...};
    if (Handler::EditParameters(&payload) != &payload ||
        Handler::GetParameters(&std::as_const(payload)) != &payload ||
        Handler::EditParameters(nullptr) || Handler::GetParameters(nullptr))
        throw std::runtime_error("operation parameter identity");
}

template<class Handler, class Payload>
void check_shared() {
    std::shared_ptr<UnitCommands::Parameters> p = std::make_shared<Payload>();
    if (Handler::EditParameters(p) != p.get() || Handler::GetParameters(p) != p.get() ||
        p.use_count() != 1 || Handler::EditParameters({}) || Handler::GetParameters({}))
        throw std::runtime_error("shared command parameter identity");
}
}

int main() {
    Simulation::Test::ConstructionFixture fixture;
    check_raw<CityPurchase, CityCommandRequests::Purchase>();
    CityCommandRequests::Purchase order;
    order.location = {2, 3};
    CityPurchase::SetUnitParameters(15, 4, &order);
    if (order.kind || order.index != 15 || order.formation != 4) throw std::runtime_error("unit purchase");
    CityPurchase::SetBuildingParameters(3, &order);
    if (order.kind != 1 || order.index != 3 || order.formation != 4) throw std::runtime_error("building purchase");
    CityPurchase::SetDistrictParameters(8, &order);
    if (order.kind != 2 || order.index != 8 || order.location != PlotCoord{2, 3})
        throw std::runtime_error("district purchase");
    CityPurchase::SetDistrictParameters(7, {5, 6}, &order);
    if (order.kind != 2 || order.index != 7 || order.location != PlotCoord{5, 6})
        throw std::runtime_error("district location");
    check_raw<CityTransfer::Destroy, CityCommandRequests::Destroy>();
    check_raw<GameCore::City::Commands::RangeAttack, CityCommandRequests::RangeAttack>();
    check_raw<CityBuildOperation, BuildParameters>();
    check_shared<GameCore::Unit::Commands::Airlift, RelocationCommands::Location>();
    check_shared<GameCore::Unit::Commands::FormArmy, GameCore::SharedParameters::SingleUnit>();
    check_shared<GameCore::Unit::Commands::FormCorps, GameCore::SharedParameters::SingleUnit>();
    check_shared<GameCore::Unit::Commands::EnterFormation, GameCore::SharedParameters::SingleUnit>();
    check_shared<GameCore::Unit::Commands::Jump, RelocationCommands::Location>();
    check_shared<GameCore::Unit::Commands::Paradrop, RelocationCommands::Location>();
    check_shared<GameCore::Unit::Commands::Promote, GameCore::Unit::Commands::Promote::ClassParameters>();
    check_raw<GameCore::Unit::Operations::AirAttack, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::BaseHandler, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::CoastalRaid, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::DesignatePark, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::MoveTo, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::MoveToUnit, MovementOperations::UnitTarget>();
    check_raw<GameCore::Unit::Operations::Pillage, UnitOperations::PillageParameters>(fixture.builder);
    check_raw<GameCore::Unit::Operations::RangeAttack, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::ReBase, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::SpreadReligion, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::Repair, UnitOperations::RepairParameters>(fixture.builder);
    check_raw<GameCore::Unit::Operations::SwapUnits, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::TeleportTo, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::TeleportToCity, GameCore::SharedParameters::SingleLocation>();
    check_raw<GameCore::Unit::Operations::XP2::BuildImprovement, UnitOperations::BuildParameters>(fixture.builder);
    check_raw<GameCore::Unit::Operations::XP2::BuildImprovementAdjacent, Builder::AdjacentParameters>(fixture.builder);
    check_raw<GameCore::Unit::Operations::XP2::TourismBomb, GameCore::SharedParameters::SingleLocation>();
}
