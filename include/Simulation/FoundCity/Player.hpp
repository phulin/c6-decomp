#pragma once

#include "GameCore/Player/Cities.hpp"
#include "Simulation/FoundCity/CityConstruction.hpp"
#include "Simulation/FoundCity/Types.hpp"
#include "Simulation/PlayerRoster.hpp"

#include <map>
#include <vector>

namespace GameCore::Player { struct Religion; }
namespace Simulation { struct PlayerBuildingProduction; }

namespace Simulation::FoundCity {

struct Player {
    Player(GameCore::Player::Instance* parent = nullptr);
    using List = PlayerRoster<GameCore::City::Instance, GameCore::Player::Cities>;
    List cities;
    Hash peak = 0;
    [[nodiscard]] Hash Capacity() const;
    [[nodiscard]] Hash Size() const;
    [[nodiscard]] Hash FreeSize() const;
    [[nodiscard]] Hash BeginFreeEntryIndex() const;
    [[nodiscard]] Hash NextFreeEntryIndex(Hash index) const;
    [[nodiscard]] Id GetLastIndex() const;
    [[nodiscard]] const GameCore::City::Instance* GetAtIndex(Id index) const;
    [[nodiscard]] const GameCore::City::Instance* BeginIndex(Id& cursor) const;
    [[nodiscard]] const GameCore::City::Instance* NextIndex(Id& cursor) const;
    void Destroy();
    void Reserve(Hash count);
    GameCore::City::Instance* AddAt(Hash id, const GameCore::Player::Religion&, const CityConstruction& = {});
    GameCore::City::Instance* CreateAt(Hash id, const GameCore::Player::Religion&, const CityConstruction& = {});

    // Storage behind the player production manager's borrowed queue span.
    std::vector<GameCore::City::BuildQueue*> queues{};
    PlayerBuildingProduction* production = nullptr;
    void RefreshQueues();
    void AddBlock();
    GameCore::City::Instance* Add(Id owner, const GameCore::Player::Religion&, const CityConstruction& = {});
    void Remove(Hash id);
    Id home_continent = -1, extra_off_continent = 0, modified_tiles = 0;
    std::vector<Id> continents{};
    bool fresh_water_housing = false, annex_with_tokens = false;
    Id most_tokens = 0;
    std::map<Id, Id> tokens{};
    GameCore::Player::Instance* owner = nullptr;
    [[nodiscard]] const GameCore::Player::Instance& GetPlayer() const;
    [[nodiscard]] const List& GetList() const;
    [[nodiscard]] List::iterator Begin();
    [[nodiscard]] List::iterator End();
    [[nodiscard]] List::const_iterator Begin() const;
    [[nodiscard]] List::const_iterator End() const;
    [[nodiscard]] Hash GetPeakCities() const;
    [[nodiscard]] Id GetNumOriginalCapitalsCaptured() const;
    void SetCitiesFreshWaterHousingBonus(bool enabled);
    [[nodiscard]] bool HasCitiesFreshWaterHousingBonus() const;
    void SetHomeContinent(Id continent);
    void ChangeExtraStartingPopulationOffHomeContinent(Id delta);
    [[nodiscard]] Id GetExtraStartingPopulationOffHomeContinent() const;
};

} // namespace Simulation::FoundCity
