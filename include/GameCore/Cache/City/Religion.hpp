#pragma once

#include "XP2/Types.hpp"
#include "GameCore/CityReligion/Reflection/CityReligiousPressure.hpp"
#include "GameCore/CityReligion/Reflection/ReligionInCity1.hpp"
#include <EASTL/vector.h>
#include "GameCore/CityReligion/Reflection/Variants1.hpp"

#include <span>
namespace Simulation::World { struct Religion; }
namespace GameCore::Player { struct Diplomacy; }
namespace Simulation::Deals { struct Treaties; }

namespace GameCore::Cache::City {

// Implicit special members.
// Linux XP2 RVA 0x271b260
class Religion {
public:
    using CityReligiousPressureVector = eastl::vector<GameCore::CityReligion::Reflection::CityReligiousPressure>;
    using ReligionInCityVector = eastl::vector<GameCore::CityReligion::Reflection::ReligionInCity1>;
    // Implicit special members.
    // Linux XP2 RVA 0x27180e0 0x27185c0 0x271fa80
    class Values {
    public:
        GameCore::CityReligion::Reflection::Variants1 m_kVariants;  // 0x0
        ReligionInCityVector m_vkReligionsInCity;  // 0x18
        CityReligiousPressureVector m_vkReligiousPressureSources;  // 0x38
    };
    Religion(GameCore::Cache::City::Instance * pkParent);
    void Initialize(const GameCore::City::Religion * pkCityReligion, bool bInitailizeChildObjects,
        const Simulation::World::Religion& world, const GameCore::Game::Religion& game,
        std::span<const GameCore::Player::Diplomacy> players = {}, const Simulation::Deals::Treaties* treaties = nullptr);
    // DWARF: static void Fill(const GameCore::City::Religion * pkCityReligion, GameCore::Cache::City::Religion::Values & kValues);
    static void Fill(const GameCore::City::Religion * pkCityReligion, Values & kValues,
        const Simulation::World::Religion& world, const GameCore::Game::Religion& game,
        std::span<const GameCore::Player::Diplomacy> players = {}, const Simulation::Deals::Treaties* treaties = nullptr);
    void Update(const GameCore::City::Religion * pkCityReligion, bool bUpdateChildObjects, bool bSyncCheck,
        const Simulation::World::Religion& world, const GameCore::Game::Religion& game,
        std::span<const GameCore::Player::Diplomacy> players = {}, const Simulation::Deals::Treaties* treaties = nullptr);
    // DWARF: static void Check(const GameCore::City::Religion * pkCityReligion, const GameCore::Cache::City::Religion::Values & kValues);
    static void Check(const GameCore::City::Religion * pkCityReligion, const Values & kValues,
        const Simulation::World::Religion& world, const GameCore::Game::Religion& game,
        std::span<const GameCore::Player::Diplomacy> players = {}, const Simulation::Deals::Treaties* treaties = nullptr);
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    GameCore::Cache::City::Instance * GetCity() const;
    GameCore::ReligionTypes GetMajorityReligion() const;
    GameCore::BeliefTypes GetActivePantheon() const;
    // DWARF: void GetReligionsInCity(GameCore::Cache::City::Religion::ReligionInCityVector & kReligionsInCity) const;
    void GetReligionsInCity(ReligionInCityVector & kReligionsInCity) const;
    FixedPointT<8> GetPressureFromCity() const;
    FixedPointT<8> GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const;
    FixedPointT<8> GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const;
    GameCore::ReligionTypes GetNextReligion() const;
    int GetTurnsToNextReligion() const;
    // DWARF: const GameCore::Cache::City::Religion::CityReligiousPressureVector & GetReligiousPressureSources() const;
    const CityReligiousPressureVector & GetReligiousPressureSources() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::City
