#pragma once

#include "c6/modifiers/events/external_types.hpp"
#include "c6/city_operation_requests.hpp"
#include "c6/builder/resource_stream.hpp"

namespace c6::modifiers::events {
struct AllianceObject;
struct ArtifactExtractionObject;
struct CongressObject;
struct EmergencyObject;
struct GameObject;
struct PotentialTradeRouteObject;
struct TradeRouteObject;
struct UnitDeathObject;

// Each overload takes the catalogs or live managers used by its native operator.
struct ObjectStream {
    Objects& objects;
    using Units = city_operations::Types<ProductionKind::unit>;
    using Districts = city_operations::Types<ProductionKind::district>;
    template<class T> using Catalog = GameCore::Definition::DefinitionCollectionWithTypeIndex<T>;
    using Alliances = Catalog<GameCore::Definition::Alliance>;
    using Emergencies = Catalog<GameCore::Definition::EmergencyAlliance>;
    using Beliefs = Catalog<GameCore::Definition::Belief>;
    using Religions = Catalog<GameCore::Definition::Religion>;

    std::ostream& Write(std::ostream&, const std::shared_ptr<AllianceObject>&, const Alliances&) const;
    std::istream& Read(std::istream&, std::shared_ptr<AllianceObject>&, const Alliances&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<BeliefObject>&, const Beliefs&, const Religions&) const;
    std::istream& Read(std::istream&, std::shared_ptr<BeliefObject>&, const Beliefs&, const Religions&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<EmergencyObject>&, const Emergencies&) const;
    std::istream& Read(std::istream&, std::shared_ptr<EmergencyObject>&, const Emergencies&,
                       const congress::EmergencyStore&, map::CityManager) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<ImprovementObject>&, const unit_operations::Improvements&) const;
    std::istream& Read(std::istream&, std::shared_ptr<ImprovementObject>&, const unit_operations::Improvements&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<UnitDeathObject>&, Units, Districts) const;
    std::istream& Read(std::istream&, std::shared_ptr<UnitDeathObject>&, Units, Districts) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<TradeRouteObject>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<TradeRouteObject>&, const collections::TradeRoster&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<PotentialTradeRouteObject>&) const;
    std::istream& ReadPotentialTradeRoute(std::istream&, Object&, const collections::TradeRoster&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<CongressObject>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<CongressObject>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameObject>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameObject>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<TeamObject>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<TeamObject>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<PlayerObject>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<PlayerObject>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<DistrictObject>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<DistrictObject>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<UnitObject>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<UnitObject>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<ArtifactExtractionObject>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<ArtifactExtractionObject>&) const;
};
} // namespace c6::modifiers::events
