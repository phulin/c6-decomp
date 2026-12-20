#include "GameCore/City/Instance.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/City/ProductionDiagnostics.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x28219d0
std::unique_ptr<Build> Build::Create() {
    return std::make_unique<Build>();
}

// Linux XP2 RVA 0x2821a10
Build::Build() {
    hash = Simulation::CityBuildOperation::hash;
}

void Build::Start(GameCore::City::Instance* city, const Request& request) {
    if (city && request.parameters) Start({}, city->EditBuildQueue(), request);
}

bool Build::Write(Serialization::OStream& out, const Operation& order) const {
    if (!out.city_operations) return false;
    out.city_operations->WriteBuild(out.bytes, order);
    return true;
}

bool Build::Read(Serialization::IStream& in, Operation& order) {
    if (!in.city_operations) return false;
    in.city_operations->ReadBuild(in.bytes, order);
    return true;
}

std::shared_ptr<Simulation::BuildParameters> Build::MakeParameters() const {
    return Simulation::CityBuildOperation::MakeParameters();
}

// Linux XP2 RVA 0x2822a90
Build::~Build() = default;

bool Build::CanStart(const Simulation::CityBuildOperation& operation, const GameCore::City::BuildQueue& queue,
                     const Simulation::BuildRequest& request, bool preview, Simulation::ProductionDiagnostics* diagnostics) const {
    return operation.CanStartBase(queue, request, preview, diagnostics);
}

bool Build::Start(const Simulation::CityBuildOperation& operation, GameCore::City::BuildQueue& queue, const Simulation::BuildRequest& request) const {
    return operation.StartBase(queue, request);
}

} // namespace GameCore::City::Operations

namespace GameCore::City::Operations::XP2 {

// Linux XP2 RVA 0x2824330
std::unique_ptr<Build> Build::Create() {
    return std::make_unique<Build>();
}

// Linux XP2 RVA 0x28243a0
Build::Build() {
    hash = Simulation::CityBuildOperation::hash;
}

// Linux XP2 RVA 0x2824720
Build::~Build() = default;

bool Build::CanStart(const Simulation::CityBuildOperation& operation, const GameCore::City::BuildQueue& queue,
                     const Simulation::BuildRequest& request, bool preview, Simulation::ProductionDiagnostics* diagnostics) const {
    return operation.CanStart(queue, request, preview, diagnostics);
}

bool Build::Start(const Simulation::CityBuildOperation& operation, GameCore::City::BuildQueue& queue, const Simulation::BuildRequest& request) const {
    return operation.Start(queue, request);
}

} // namespace GameCore::City::Operations::XP2
