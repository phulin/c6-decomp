#pragma once

#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Types.hpp"
#include "Simulation/Religion/Store.hpp"
#include "Simulation/Requirements/Signal.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <memory>
#include <span>

namespace GameCore::Map { struct IInstance; }
namespace GameCore::Game { class IInstance; }
namespace Simulation::Components { struct Game; }
namespace GameCore::City { struct Religion; }
namespace GameCore::Player { struct Religion; }
namespace Simulation::World { struct Religion; }

namespace GameCore::Game {

struct Religion final : GameCore::Game::Component::IInstance {
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Religion> CreateComponent(const GameCore::Map::IInstance& map, Simulation::Religion::Effects& effects,
        Simulation::World::Religion& selector);
    static Religion* Edit(Simulation::Components::Game&);
    void Initialize(GameCore::Game::IInstance*) override;
    void DoTurn() override;
    ~Religion() override;

    const GameCore::Map::IInstance& map;
    Simulation::Religion::Effects& effects;
    Simulation::Religion::Rules rules{};
    Simulation::Religion::ReligionStore religions{};
    // Player order, then city order, for each manager query.
    std::span<GameCore::City::Religion* const> alive_cities{};
    std::span<GameCore::City::Religion* const> ever_alive_cities{};
    std::int32_t minimum_faith_next_pantheon = 25;
    std::span<const Simulation::Religion::Id> ever_alive_players{};
    Simulation::Religion::BeliefDefinitions beliefs{};
    std::span<const std::uint32_t> religion_hashes{};

    // Binds the pantheon selector owned by the world turn manager.
    Simulation::World::Religion* world = nullptr;
    Simulation::Requirements::Signal<Simulation::Religion::Id, Simulation::Religion::Id> pantheon_founded{};
    Simulation::Requirements::Signal<Simulation::Religion::Id, Simulation::Religion::Id, Simulation::Religion::Id> belief_added{};
    Simulation::Requirements::Signal<Simulation::Religion::Id, Simulation::Religion::Id> inquisition_launched{}, religion_founded{};
    Simulation::Requirements::Signal<const GameCore::City::Religion*, Simulation::Religion::Id, Simulation::Religion::Id> city_changed_religion{};
    std::uint64_t archive_id = UINT32_MAX;
    Religion(const GameCore::Map::IInstance&, Simulation::Religion::Effects&, Simulation::World::Religion&);
    Religion(const GameCore::Map::IInstance&, Simulation::Religion::Effects&, Simulation::Religion::Rules = {},
             Simulation::Religion::ReligionStore = {}, std::span<GameCore::City::Religion* const> = {},
             std::span<GameCore::City::Religion* const> = {});
    [[nodiscard]] static const Religion* Get(const Simulation::Components::Game&);
    void Initialize(Simulation::World::Religion&);
    void Reset();
    void Uninitialize() override;

    [[nodiscard]] std::span<const ReligionData> GetReligions() const;
    [[nodiscard]] ReligionData* EditReligionCreatedByPlayer(Simulation::Religion::Id player);
    void FoundReligion(const GameCore::Player::Religion&, std::uint32_t religion, const char* name,
                       Simulation::Religion::Id turn, Simulation::Religion::FoundingEffects&);
    void AddBelief(Simulation::Religion::Id player, std::uint32_t belief, Simulation::Religion::FoundingEffects&);
    void UpdateCitiesInReligion(Simulation::Religion::Id type) const;
    void AddBuilding(Simulation::Religion::Id type, Simulation::Religion::Id building);
    void AddUnit(Simulation::Religion::Id type, Simulation::Religion::Id unit);
    [[nodiscard]] bool IsEnabledByThisReligion(Simulation::Religion::Id type, Simulation::Religion::Id building) const;
    [[nodiscard]] bool IsUnitEnabledByThisReligion(Simulation::Religion::Id type, Simulation::Religion::Id unit) const;
    [[nodiscard]] bool IsInSomeReligion(Simulation::Religion::Id belief) const;
    [[nodiscard]] bool HasBeliefEachType(Simulation::Religion::Id type, const GameCore::Player::Religion&) const;
    [[nodiscard]] bool HasBeliefOfClass(std::uint32_t class_hash, Simulation::Religion::Id type) const;
    [[nodiscard]] bool IsNewTypeForReligion(Simulation::Religion::Id belief, Simulation::Religion::Id type) const;

    [[nodiscard]] bool IsInSomePantheon(Simulation::Religion::Id belief, const Simulation::World::Religion&) const;
    void UpdatePlayerCities(Simulation::Religion::Id player) const;
    void FoundPantheon(GameCore::Player::Religion&, std::uint32_t belief, Simulation::World::Religion&, Simulation::Religion::PantheonEffects&) const;

    [[nodiscard]] std::int32_t GetMinimumFaithNextPantheon() const;
    void UpdateNextReligionForCities() const;

    [[nodiscard]] ReligionData* EditReligion(Simulation::Religion::Id type);
    [[nodiscard]] const ReligionData* GetReligion(Simulation::Religion::Id type) const;
    [[nodiscard]] const ReligionData* GetReligionCreatedByPlayer(Simulation::Religion::Id player) const;
    void MarkNearbyCitiesDirty(Simulation::PlotCoord location) const;

    bool HasBeenFounded(GameCore::ReligionTypes eReligion) const;
    bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
    int GetNumBeliefsOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const;
};

} // namespace GameCore::Game
