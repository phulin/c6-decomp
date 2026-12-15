#pragma once

#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/Districts.hpp"
#include "Serialization/PlayerStream.hpp"

namespace Simulation::Initialization {

// Read after the map ownership layer and the city's district ID lists.
// Placement nodes remain stable as the temporary map joins the live one.
struct DistrictStream {
    using Hashes = std::span<const Hash>;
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

    std::ostream& WriteYield(std::ostream&, const GameCore::Player::DistrictCreateYield&) const;
    std::istream& ReadYield(std::istream&, GameCore::Player::DistrictCreateYield&) const;
    std::ostream& WriteUnit(std::ostream&, const GameCore::Player::DistrictCreateUnit&) const;
    std::istream& ReadUnit(std::istream&, GameCore::Player::DistrictCreateUnit&) const;
    std::ostream& WriteAbility(std::ostream&, const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass&) const;
    std::istream& ReadAbility(std::istream&, GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass&) const;
    std::ostream& WriteTech(std::ostream&, const GameCore::Player::DistrictUnlockTech&) const;
    std::istream& ReadTech(std::istream&, GameCore::Player::DistrictUnlockTech&) const;
    std::ostream& WriteCivic(std::ostream&, const GameCore::Player::DistrictUnlockCivic&) const;
    std::istream& ReadCivic(std::istream&, GameCore::Player::DistrictUnlockCivic&) const;
    std::ostream& WriteDistricts(std::ostream&) const;
    std::istream& ReadDistricts(std::istream&) const;
};

} // namespace Simulation::Initialization
