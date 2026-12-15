#pragma once

#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/Districts.hpp"
#include "Serialization/PlayerStream.hpp"

namespace Simulation::Initialization {

// Read after the map ownership layer and the city's district ID lists.
// Placement nodes remain stable as the temporary map joins the live one.
struct DistrictStream {
    using Hashes = std::span<const Hash>;
    using Unlock = std::pair<Id, Id>;
    using Storage = std::map<Id, DistrictConstruction::Placed>;
    GameCore::Player::Districts& manager;
    DistrictConstruction::World& world;
    CityOperations::Types<ProductionKind::district> districts;
    Hashes yields, person_classes, features;
    Hashes improvements{}, abilities{}, promotion_classes{}, techs{}, civics{};

    std::ostream& WriteMirror(std::ostream&, const GameCore::District::AdjacencyBonusMirror&) const;
    std::istream& ReadMirror(std::istream&, GameCore::District::AdjacencyBonusMirror&) const;
    std::istream& ReadAppeal(std::istream&, DistrictAppeal&) const;
    static FAutoArchive* LoadArchive(GameCore::Player::Districts&, GameCore::Player::ComponentID, Serialization::IStream&);
    static void DestroyArchive(GameCore::Player::Districts&, DistrictWork&);
    std::ostream& WriteInstance(std::ostream&, const DistrictConstruction::Placed&) const;
    struct Position { Hash id; PlotCoord location; Id plot; };
    DistrictWork& ReadInstance(std::istream&, Storage&, DistrictWork* occupied = nullptr,
                               Position* pending = nullptr) const;
    static void DestroyContainer(GameCore::Player::Districts&);
    std::ostream& WriteContainer(std::ostream&) const;
    std::istream& ReadContainer(std::istream&, GameCore::Player::Districts&, Storage&) const;

    std::ostream& WriteYield(std::ostream&, const DistrictCreateYield&) const;
    std::istream& ReadYield(std::istream&, DistrictCreateYield&) const;
    std::ostream& WriteUnit(std::ostream&, const DistrictCreationUnit&) const;
    std::istream& ReadUnit(std::istream&, DistrictCreationUnit&) const;
    std::ostream& WriteAbility(std::ostream&, const DistrictManager::AbilityGrant&) const;
    std::istream& ReadAbility(std::istream&, DistrictManager::AbilityGrant&) const;
    std::ostream& WriteTech(std::ostream&, const Unlock&) const;
    std::istream& ReadTech(std::istream&, Unlock&) const;
    std::ostream& WriteCivic(std::ostream&, const Unlock&) const;
    std::istream& ReadCivic(std::istream&, Unlock&) const;
    std::ostream& WriteDistricts(std::ostream&) const;
    std::istream& ReadDistricts(std::istream&) const;
};

} // namespace Simulation::Initialization
