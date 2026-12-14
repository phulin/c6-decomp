#pragma once

#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Map::Route { struct Builder; }

namespace Simulation::Builder {
struct RouteParameters;
}

namespace GameCore::Unit::Operations {

class BuildRoute : public BaseHandler {
protected:
    using Id = std::int32_t;
    using Parameters = Simulation::SkipTurn::Parameters;
    using Routes = GameCore::Map::Route::Builder;

    Routes& routes;
    Id PlaceRoute(GameCore::Unit::Operations::Manager&, GameCore::Unit::Instance&, bool xp2) const;
    void SpendCharges(GameCore::Unit::Operations::Manager&, GameCore::Unit::Instance&, Id charges) const;

public:
    using ClassParameters = Simulation::Builder::RouteParameters;
    explicit BuildRoute(Routes&);
    ~BuildRoute() override;
    static bool Register(Simulation::UnitOperations::Registry&, Routes&);
    static std::unique_ptr<BuildRoute> Create(Routes&);
    static Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::uint32_t GetOperationHash();
    std::shared_ptr<Parameters> MakeParameters() const override;
    Id GetRequestRouteType(const std::shared_ptr<Parameters>&) const;
    void SetAsRequestRouteType(const std::shared_ptr<Parameters>&, Id) const;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(GameCore::Unit::Operations::Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
};

} // namespace GameCore::Unit::Operations
