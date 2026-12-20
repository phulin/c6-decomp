#pragma once

#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "Simulation/FoundCity/Types.hpp"

#include <map>
#include <memory>
#include <optional>

namespace GameCore::City { struct Placement; }

namespace GameCore::Unit::Operations {

struct FoundCity : BaseHandler {
    static std::unique_ptr<FoundCity> Create(GameCore::City::Placement& world);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::City::Placement& world);
    GameCore::City::Placement& world;
    // Optional native preview result map. Only key 0x947248c1 is written.
    std::map<Simulation::FoundCity::Hash, Simulation::FoundCity::Id>* results;
    explicit FoundCity(GameCore::City::Placement&, std::map<Simulation::FoundCity::Hash, Simulation::FoundCity::Id>* = nullptr);
    [[nodiscard]] static Simulation::FoundCity::Hash GetOperationHash();
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    static Simulation::FoundCity::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::SkipTurn::Request&);
    ~FoundCity() override;
};

} // namespace GameCore::Unit::Operations
