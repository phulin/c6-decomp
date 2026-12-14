#pragma once

#include "GameEffects/ExternalTypes.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "Serialization/MapResources.hpp"

namespace GameEffects::Objects {

struct Alliance;

struct ArtifactExtraction;

struct Congress;

struct Emergency;

struct Game;

struct PotentialTradeRoute;

struct TradeRoute;

struct UnitDeath;

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

// Each overload takes the catalogs or live managers used by its native operator.
struct ObjectStream {
    Objects& objects;
    using Units = CityOperations::Types<ProductionKind::unit>;
    using Districts = CityOperations::Types<ProductionKind::district>;
    template<class T> using Catalog = GameCore::Definition::DefinitionCollectionWithTypeIndex<T>;
    using Alliances = Catalog<GameCore::Definition::Alliance>;
    using Emergencies = Catalog<GameCore::Definition::EmergencyAlliance>;
    using Beliefs = Catalog<GameCore::Definition::Belief>;
    using Religions = Catalog<GameCore::Definition::Religion>;

    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::Alliance>&, const Alliances&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::Alliance>&, const Alliances&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::Belief>&, const Beliefs&, const Religions&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::Belief>&, const Beliefs&, const Religions&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::Emergency>&, const Emergencies&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::Emergency>&, const Emergencies&,
                       const Congress::EmergencyStore&, GameCore::City::CManager) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::Improvement>&, const UnitOperations::Improvements&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::Improvement>&, const UnitOperations::Improvements&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::UnitDeath>&, Units, Districts) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::UnitDeath>&, Units, Districts) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::TradeRoute>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::TradeRoute>&, const Collections::TradeRoster&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::PotentialTradeRoute>&) const;
    std::istream& ReadPotentialTradeRoute(std::istream&, Object&, const Collections::TradeRoster&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::Congress>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::Congress>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::Game>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::Game>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::Team>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::Team>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::Player>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::Player>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::District>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::District>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::Unit>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::Unit>&) const;
    std::ostream& Write(std::ostream&, const std::shared_ptr<GameEffects::Objects::ArtifactExtraction>&) const;
    std::istream& Read(std::istream&, std::shared_ptr<GameEffects::Objects::ArtifactExtraction>&) const;
};
} // namespace Simulation::Modifiers::Events
