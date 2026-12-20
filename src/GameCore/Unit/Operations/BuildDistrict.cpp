#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "Serialization/Hash.hpp"
#include "GameCore/Unit/Operations/BuildDistrict.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/City/Districts.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/District/Pillage.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

namespace GameCore::Unit::Operations {
namespace ops = Simulation::SkipTurn;
namespace wire = Simulation::MessageStream;
using Simulation::Builder::Id;
using Simulation::Builder::Hash;

// Linux XP2 RVA 0x2d968a0
bool BuildDistrict::Register(Simulation::UnitOperations::Registry& registry, World& sites) {
    return registry.Register(Create(sites));
}

// Linux XP2 RVA 0x2d968d0
std::unique_ptr<BuildDistrict> BuildDistrict::Create(World& sites) {
    return std::make_unique<BuildDistrict>(sites);
}

// Linux XP2 RVA 0x2d96910
Id BuildDistrict::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(Hash(GetOperationHash()));
}

// Linux XP2 RVA 0x2d96a50
BuildDistrict::BuildDistrict(World& sites) : GameCore::Unit::Operations::BaseHandler(0), sites(sites) {}

// Linux XP2 RVA 0x2d96a70
bool BuildDistrict::CanStart(const GameCore::Unit::Operations::Manager& manager, const ops::Operation& request,
                             std::optional<Simulation::PlotCoord> location, bool) const {
    const auto& build = sites.terrain.builder;
    const auto& grants = build.game.grants;
    const auto& player = grants.players.at(manager.context.owner);
    const auto& unit = player.units.at(manager.context.unit_id);
    if (Simulation::Builder::GetBuildCharges(unit) <= 0 || unit.IsGreatPerson() || !manager.unit.CanMove())
        return false;
    const auto* params = GetParameters(request.parameters.get());
    if (!params || Hash(params->district) >= sites.definitions.size()) return false;
    const auto& row = sites.definitions[params->district];
    if (!row.present || (row.technology != -1 && !player.techs.HasTech(grants.techs, row.technology)) ||
        (row.civic != -1 && !player.culture.HasCivic(grants.civics, row.civic))) return false;
    const auto* plot = location ? build.yields.map.GetPlot(*location) : nullptr;
    return sites.CanHaveDistrict(plot, params->district, unit.owner, {}, nullptr);
}

// Linux XP2 RVA 0x2d96bd0
void BuildDistrict::Start(GameCore::Unit::Operations::Manager& manager, const Node& node, ops::StartData& data) const {
    const auto* params = GetParameters(node.parameters.get());
    if (!params || Simulation::DistrictTypeIndex(sites.definitions, params->district) == -1) return;
    const Id type = params->district;
    auto& build = sites.terrain.builder;
    auto& grants = build.game.grants;
    auto& player = grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("Build District requires the live unit and operation queue");
    build.ReportObserver(manager, unit);
    const auto& map = build.yields.map;
    const auto* plot = map.GetPlot(unit.operations.location);
    if (!plot) throw std::invalid_argument("Build District requires a placed unit");
    const Id old = build.yields.plots.at(plot->index).improvement;
    // The native operation ignores placement failure and looks up the district anew.
    sites.SetDistrictType(plot, type, unit.owner);
    manager.Send({ops::EventType::started, hash, type});
    const auto* local = build.GetLocalPlayerVisibility();
    const bool visible = local && local->IsVisible(unit.operations.location);
    if (visible) manager.Send({ops::EventType(0x981a9186), 0xb164c04c});
    if (auto* district = sites.EditDistrictAt(unit.operations.location)) {
        sites.SetComplete(district, true, true);
        const auto id = district->GetComponentID(build.yields);
        manager.effects.Send(int(id.GetOwner()), id.GetID(), {ops::EventType(0xc3183902), 0, 100, 0, district->GetLocation(map)});
        if (visible) manager.effects.Send(int(id.GetOwner()), id.GetID(), {ops::EventType(0x28d6ebbe), 0, 2});
    }
    if (old != -1 && build.plot_report) {
        if (visible) build.plot_report(0xf391d7b3, unit.operations.location, 0);
        build.plot_report(0xb1a27578, unit.operations.location, 0);
    }
    Simulation::Builder::ChangeBuildCharges(unit, -1, manager.effects);
    if (Simulation::Builder::GetBuildCharges(unit) > 0) {
        player.movement.FinishUnitMoves(unit.id, grants.reports);
    } else {
        manager.Send({ops::EventType(0xc1300ee7), 0, 0});
        build.game.DelayedDestroy(&unit);
    }
    data.action = true;
}

// Linux XP2 RVA 0x2d96ed0
Id BuildDistrict::GetRequestDistrictType(const std::shared_ptr<ops::Parameters>& parameters) {
    return GetParameters(parameters.get())->district;
}

// Linux XP2 RVA 0x2d96ee0
void BuildDistrict::SetAsRequestDistrictType(const std::shared_ptr<ops::Parameters>& parameters, Id type) {
    EditParameters(parameters.get())->district = type;
}

// Linux XP2 RVA 0x2d96ef0
std::shared_ptr<ops::Parameters> BuildDistrict::MakeParameters() const {
    return std::make_shared<ClassParameters>(sites);
}

// Linux XP2 RVA 0x2d97060
BuildDistrict::ClassParameters* BuildDistrict::EditParameters(ops::Parameters* parameters) {
    return static_cast<ClassParameters*>(parameters);
}

// Linux XP2 RVA 0x2d97070
const BuildDistrict::ClassParameters* BuildDistrict::GetParameters(const ops::Parameters* parameters) {
    return static_cast<const ClassParameters*>(parameters);
}

namespace {
using DistrictCodec = Simulation::CityOperations::ProductionHashes;

std::vector<Hash> district_hashes(const Simulation::DistrictConstruction::World& sites) {
    std::vector<Hash> hashes;
    hashes.reserve(sites.definitions.size());
    for (const auto& row : sites.definitions) hashes.push_back(row.present ? row.hash : UINT32_MAX);
    return hashes;
}
} // namespace

// Linux XP2 RVA 0x2d96940
void BuildDistrict::ClassParameters::WriteStream(std::ostream& out) const {
    wire::Write(out, Id{1});
    wire::Write(out, modifiers);
    Serialization::WriteIndexToHash(out, district, DistrictCodec{district_hashes(sites)});
}

// Linux XP2 RVA 0x2d96980
void BuildDistrict::ClassParameters::ReadStream(std::istream& in) {
    Id version;
    wire::Read(in, version);
    wire::Read(in, modifiers);
    district = Serialization::ReadHashToIndex(in, DistrictCodec{district_hashes(sites)});
}

// Linux XP2 RVA 0x2d969c0
bool BuildDistrict::ClassParameters::Read(const Simulation::UnitOperations::Arguments& args) {
    if (const auto it = args.find(0x72206d37); it != args.end())
        district = Simulation::DistrictTypeIndex(sites.definitions, Id(it->second));
    return true;
}

// Linux XP2 RVA 0x2d96f90
BuildDistrict::ClassParameters::ClassParameters(const World& sites) : sites(sites) {}

// Linux XP2 RVA 0x2d97020
BuildDistrict::ClassParameters::~ClassParameters() = default;

// Linux XP2 RVA 0x2d96f80
GameCore::Unit::Operations::Types::TypeHash BuildDistrict::GetOperationHash() {
    return Types::TypeHash::INVALID;
}

// Linux XP2 RVA 0x2d97040
BuildDistrict::~BuildDistrict() = default;

// Linux XP2 RVA 0x2d969f0
std::string BuildDistrict::ClassParameters::toString() const {
    const Id index = Simulation::DistrictTypeIndex(sites.definitions, district);
    const auto& rows = sites.definitions;
    const char* name = index != -1 && rows[index].present ? rows[index].type.c_str() : "";
    return "district type: " + std::to_string(district) + " (" + name +
           "), uiModifiers: " + std::to_string(Hash(modifiers));
}

} // namespace GameCore::Unit::Operations
