#include "c6/builder/builder.hpp"
#include "c6/builder/builder_operations.hpp"
#include "c6/city_command_requests/city_command_requests.hpp"
#include "c6/city_combat/city_range_attack.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/coastal_raid/coastal_raid.hpp"
#include "c6/culture_operations/culture_operations.hpp"
#include "c6/formation_commands/formation_commands.hpp"
#include "c6/movement_operations/movement_operations.hpp"
#include "c6/production.hpp"
#include "c6/purchase.hpp"
#include "c6/ranged_operations/ranged_operations.hpp"
#include "c6/religious_units/religious_units.hpp"
#include "c6/relocation_commands/relocation_commands.hpp"
#include "c6/skip_turn/skip_turn.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"
#include "c6/unit_commands/unit_commands.hpp"
#include "c6/unit_operations/unit_operations.hpp"
#include "c6/unit_pillage/unit_pillage.hpp"
#include "construction_fixture.hpp"

#include <stdexcept>
#include <utility>

namespace {
using namespace c6;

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
    std::shared_ptr<unit_commands::Parameters> p = std::make_shared<Payload>();
    if (Handler::EditParameters(p) != p.get() || Handler::GetParameters(p) != p.get() ||
        p.use_count() != 1 || Handler::EditParameters({}) || Handler::GetParameters({}))
        throw std::runtime_error("shared command parameter identity");
}
}

int main() {
    c6::test::ConstructionFixture fixture;
    check_raw<CityPurchase, city_command_requests::Purchase>();
    city_command_requests::Purchase order;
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
    check_raw<city_transfer::Destroy, city_command_requests::Destroy>();
    check_raw<RangeAttack, city_command_requests::RangeAttack>();
    check_raw<CityBuildOperation, BuildParameters>();
    check_shared<relocation_commands::Airlift, relocation_commands::Location>();
    check_shared<formation_commands::FormArmy, formation_commands::SingleUnit>();
    check_shared<formation_commands::FormCorps, formation_commands::SingleUnit>();
    check_shared<formation_commands::EnterFormation, formation_commands::SingleUnit>();
    check_shared<relocation_commands::Jump, relocation_commands::Location>();
    check_shared<relocation_commands::Paradrop, relocation_commands::Location>();
    check_shared<unit_commands::Promote, unit_commands::Promote::ClassParameters>();
    check_raw<ranged_operations::AirAttack, unit_operations::SingleLocation>();
    check_raw<skip_turn::BaseHandler, unit_operations::SingleLocation>();
    check_raw<coastal_raid::CoastalRaid, unit_operations::SingleLocation>();
    check_raw<culture_operations::DesignatePark, unit_operations::SingleLocation>();
    check_raw<skip_turn::MoveTo, unit_operations::SingleLocation>();
    check_raw<movement_operations::MoveToUnit, movement_operations::UnitTarget>();
    check_raw<unit_pillage::Pillage, unit_operations::PillageParameters>(fixture.builder);
    check_raw<ranged_operations::RangeAttack, unit_operations::SingleLocation>();
    check_raw<teleport_operations::ReBase, unit_operations::SingleLocation>();
    check_raw<religious_units::SpreadReligion, unit_operations::SingleLocation>();
    check_raw<unit_pillage::Repair, unit_operations::RepairParameters>(fixture.builder);
    check_raw<movement_operations::SwapUnits, unit_operations::SingleLocation>();
    check_raw<teleport_operations::TeleportTo, unit_operations::SingleLocation>();
    check_raw<teleport_operations::TeleportToCity, unit_operations::SingleLocation>();
    check_raw<builder::BuildImprovement, unit_operations::BuildParameters>(fixture.builder);
    check_raw<builder::BuildImprovementAdjacent, builder::AdjacentParameters>(fixture.builder);
    check_raw<culture_operations::TourismBomb, unit_operations::SingleLocation>();
}
