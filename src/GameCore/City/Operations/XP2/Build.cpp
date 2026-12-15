#include "GameCore/City/BuildQueue.hpp"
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
