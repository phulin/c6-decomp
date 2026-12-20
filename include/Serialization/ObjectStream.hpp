#pragma once

#include "GameEffects/Memory/Allocator.hpp"
namespace GameEffects { class Instance; }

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
    using Units = CityOperations::ProductionHashes;
    using Districts = CityOperations::ProductionHashes;
    template<class T> using Catalog = GameCore::Definition::DefinitionCollectionWithTypeIndex<T>;
    using Alliances = Catalog<GameCore::Definition::Alliance>;
    using Emergencies = Catalog<GameCore::Definition::EmergencyAlliance>;
    using Beliefs = Catalog<GameCore::Definition::Belief>;
    using Religions = Catalog<GameCore::Definition::Religion>;

    const Alliances* alliances = nullptr;
    const Emergencies* emergencies = nullptr;
    const Beliefs* beliefs = nullptr;
    const Religions* religions = nullptr;
    const UnitOperations::Improvements* improvements = nullptr;
    const Congress::EmergencyStore* emergency_store = nullptr;
    const GameCore::City::CManager* cities = nullptr;
    const Collections::TradeRoster* routes = nullptr;
    std::function<GameCore::Player::Governors*(Id)> governors{};
    Units units{};
    Districts districts{};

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

namespace Serialization {
OStream& operator<<(OStream&, const Types::guid_t&);
IStream& operator>>(IStream&, Types::guid_t&);
OStream& operator<<(OStream&, const GameEffects::ModifierObjectReferenceList&);
IStream& operator>>(IStream&, GameEffects::ModifierObjectReferenceList&);


OStream& operator<<(OStream&, const GameEffects::ModifierObjectReference&);
IStream& operator>>(IStream&, GameEffects::ModifierObjectReference&);

OStream& operator<<(OStream&, const GameEffects::Instance&);
IStream& operator>>(IStream&, GameEffects::Instance&);

// Hold these temporary references through both nested system operators.
GameEffects::ModifierObjectReferenceList WriteObjectPool(OStream&, const GameEffects::Instance&);
GameEffects::ModifierObjectReferenceList ReadObjectPool(IStream&, GameEffects::Instance&);
} // namespace Serialization
