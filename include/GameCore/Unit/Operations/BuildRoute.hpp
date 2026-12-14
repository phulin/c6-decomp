#pragma once

#include "c6/unit_operations/unit_operations.hpp"

namespace c6::builder {
struct Routes;
struct RouteParameters;
}

namespace GameCore::Unit::Operations {

class BuildRoute : public BaseHandler {
protected:
    using Id = std::int32_t;
    using Parameters = c6::skip_turn::Parameters;
    using Routes = c6::builder::Routes;

    Routes& routes;
    Id PlaceRoute(c6::skip_turn::Manager&, c6::initialization::StartingUnit&, bool xp2) const;
    void SpendCharges(c6::skip_turn::Manager&, c6::initialization::StartingUnit&, Id charges) const;

public:
    using ClassParameters = c6::builder::RouteParameters;
    explicit BuildRoute(Routes&);
    ~BuildRoute() override;
    static bool Register(c6::unit_operations::Registry&, Routes&);
    static std::unique_ptr<BuildRoute> Create(Routes&);
    static Id GetOperationType(const c6::skip_turn::Context&);
    static std::uint32_t GetOperationHash();
    std::shared_ptr<Parameters> MakeParameters() const override;
    Id GetRequestRouteType(const std::shared_ptr<Parameters>&) const;
    void SetAsRequestRouteType(const std::shared_ptr<Parameters>&, Id) const;
    bool CanStart(const c6::skip_turn::Manager&, const c6::skip_turn::Operation&,
                  std::optional<c6::PlotCoord>, bool) const override;
    void Start(c6::skip_turn::Manager&, const Node&, c6::skip_turn::StartData&) const override;
};

} // namespace GameCore::Unit::Operations
