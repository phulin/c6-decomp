#pragma once

#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "Simulation/CityTransfer/CityRules.hpp"
#include "Simulation/CityTransfer/Effects.hpp"
#include "Simulation/CityTransfer/State.hpp"
#include "Simulation/PlotYield/PropertyMap.hpp"

#include <array>
#include <map>
#include <set>
#include <span>
#include <vector>

namespace Simulation::DistrictConstruction { struct World; }
namespace GameCore::FreeCities { struct Manager; }
namespace GameCore::City { struct Placement; }
namespace GameCore::Map::Improvement { struct Builder; }
namespace Simulation::UnitPillage { struct World; }
namespace GameCore::Unit { struct Manager; }
namespace GameCore::Game { struct Eras; }
namespace GameCore::City { struct Religion; struct GreatWorkBuilding; }
namespace GameCore::Map::Plot { struct CityAttributes; }
namespace Simulation::Relics { struct Culture; }

namespace Simulation::CityTransfer {

struct World {
    GameCore::City::Placement& cities;
    GameCore::Game::Eras* eras = nullptr;
    GameCore::FreeCities::Manager* free_cities = nullptr;
    Rules rules{};
    bool paused = false;
    Effects effects{};
    // Each AI embeds 64 opponent slots. Keep the game-owned array off the stack.
    std::vector<GameCore::AI::Diplomatic> diplomacy{64};
    std::array<std::map<Hash, State>, 64> states{};
    Identity::Context pressure{};
    std::vector<GameCore::Player::CulturalIdentity> loyalty{}, inactive{};
    std::vector<const GameCore::City::CulturalIdentity*> identities{};
    std::vector<GameCore::City::Religion*> alive{}, ever_alive{};
    std::array<CityRules, 64> city_rules{};
    GameCore::Unit::Manager* lifetime = nullptr;
    bool world_builder = false;
    CityEndEffects* damage = nullptr;
    Relics::Culture* culture = nullptr;
    GameCore::Map::Improvement::Builder* improvements = nullptr;
    UnitPillage::World* pillage = nullptr;
    std::set<Int> capture_removes_district{};
    std::map<Int, Int> base_district{}; // First resolved DistrictReplace row.

    // This object owns the borrowed views used by the bound managers. Keep
    // its address stable. Refresh after external changes to the rosters.
    void RefreshViews();
    GameCore::City::Instance* Find(WorkerCityID) const;
    State& state(const GameCore::City::Instance&);
    ActivationCity* FindCity(Int owner, Hash id);
    void Signal(Step, GameCore::City::Instance&, Int value = -1) const;

    [[nodiscard]] bool IsOccupied(const GameCore::City::Instance&, bool raw) const;
    void SetOccupied(GameCore::City::Instance&, bool);
    void CheckIfOccupyingCities(Int player, Int other);
    Relics::Buildings& GreatWorks(GameCore::City::Instance&);
    void MoveCapital(Int player, GameCore::City::Instance* destination);
    void FindandMovetoNewCapital(Int player, std::span<const GameCore::City::GreatWorkBuilding> saved = {},
                                std::vector<Int>* removed = nullptr);
    Hash GetPurchasedPlots(WorkerCityID, std::vector<Int>& result) const;
    void SetPurchasedPlots(WorkerCityID, std::span<const Int> plots);
    void DoCityTransferred(GameCore::City::Instance&, const std::vector<GameCore::City::PlayerIdentityPresence>& previous,
                           Int from, Hash type, Int previous_loyalty_q8);
    [[nodiscard]] bool CanLiberateCityTo(Int player, Int other, bool play_by_cloud) const;
    [[nodiscard]] bool CanRaze(const GameCore::City::Instance&, Int player = -1) const;
    [[nodiscard]] std::span<const Int> GetAliveFreeCityIDs() const;
    bool ExpelForeignUnitsFromTerritory(Int player, Int reason) const;
    bool RemovePlotYields(GameCore::Map::Plot::CityAttributes&);
    void Clear(WorkerCityID);
    void RemoveAllBuildings(GameCore::City::Instance&);
    void DestroyAll(GameCore::City::Instance&);
    void Remove(GameCore::City::Instance&);
    void CheckSeaDestination(const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&, PlotCoord&) const;
    void Destroy(GameCore::City::Instance* city, bool transferring = true);
    void DestroyCity(GameCore::City::Instance* city, bool transferring);
    void DestroyDistrict(DistrictConstruction::World&, DistrictWork*, bool transferring);
    bool DestroyCityAndMoveCapital(GameCore::City::Instance*, bool transferring);
    GameCore::City::Instance* Transfer(GameCore::City::Instance&, Int target, Hash type);
};

void TransferCityProperties(const PlotYield::PropertyMap& saved, GameCore::City::Instance& city);
[[nodiscard]] Int GetOriginalOwner(const GameCore::City::Instance&);
[[nodiscard]] bool IsOriginalCapital(const GameCore::City::Instance&);
[[nodiscard]] Int GetLiberator(const GameCore::City::Instance&);
void SetLiberator(GameCore::City::Instance&, Int player);
[[nodiscard]] Int GetOwnerBeforeOccupation(const GameCore::City::Instance&);
void SetOwnerBeforeOccupation(GameCore::City::Instance&, Int);
[[nodiscard]] Hash GetLastTransferType(const GameCore::City::Instance&);
void SetLastTransferType(GameCore::City::Instance&, Hash);
[[nodiscard]] Int GetTurnCityFounded(const GameCore::City::Instance&);
void SetTurnCityFounded(GameCore::City::Instance&, Int turn);

} // namespace Simulation::CityTransfer
