#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/City/ReligionInCity.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Types.hpp"
#include "XP2/Types.hpp"

#include <EASTL/vector.h>

#include <cstdint>
#include <span>

namespace GameCore::Game { struct Religion; }
namespace GameCore::Player { struct Diplomacy; struct Instance; struct Religion; }
namespace GameCore::City { struct CityReligiousPressure; }
namespace Simulation::Deals { struct Treaties; }
namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::City {

struct Religion {
    const Simulation::Religion::CityView* parent = nullptr;
    Simulation::Religion::Id majority = Simulation::Religion::none;
    ReligionInCityList entries{};
    Simulation::Religion::Id previous_majority = Simulation::Religion::none;
    Simulation::Religion::Id next = Simulation::Religion::none;
    std::int32_t turns = 0;
    std::int32_t pressure_modifier = 0;
    Simulation::Religion::Id religious_combat_bonus = 0;
    Simulation::Religion::Id extra_religious_heal = 0;
    bool ignore_pressure = false;
    bool ignore_combat = false;
    Simulation::Religion::Id extra_promotions = 0;
    void ChangeNumExtraPromotions(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetNumExtraPromotions() const;
    void ChangeExtraReligiousHeal(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetExtraReligiousHeal() const;
    void ChangeReligiousCombatBonus(Simulation::Religion::Id delta);
    [[nodiscard]] Simulation::Religion::Id GetReligiousCombatBonus() const;
    [[nodiscard]] bool IsReligionIgnoreCombat() const;
    void SetReligionIgnoreCombat(bool);

    [[nodiscard]] static Religion Default();
    [[nodiscard]] static Religion Copy(const Religion&);
    [[nodiscard]] GameCore::Player::Instance& EditPlayer(Simulation::Initialization::Initializer&);
    [[nodiscard]] Simulation::Religion::Id GetLastRealReligion() const;
    void Initialize(const Simulation::Religion::CityView&);
    void Uninitialize();
    [[nodiscard]] const Simulation::Religion::CityView& GetCity() const;
    [[nodiscard]] const GameCore::Player::Religion& GetPlayer() const;
    void DoConquest(Simulation::Religion::Id previous, Simulation::Religion::Id responsible, const Simulation::Religion::CityView&, const GameCore::Game::Religion&);
    [[nodiscard]] Simulation::Religion::Id GetActivePantheon(const Simulation::World::Religion&) const;
    [[nodiscard]] Simulation::Religion::Id GetMajorityReligion() const;
    void SetMajorityReligion(Simulation::Religion::Id type);
    [[nodiscard]] std::int32_t GetNumFollowers(Simulation::Religion::Id type) const;
    static bool MatchesInitiationQuery(Simulation::Religion::Id type, const ReligionInCity&);
    static bool MatchesInitiationUpdate(Simulation::Religion::Id type, const ReligionInCity&);
    [[nodiscard]] bool HasBeenInitiated(Simulation::Religion::Id type) const;
    void SetInitiated(Simulation::Religion::Id type, bool initiated);
    [[nodiscard]] bool CanConvert(const GameCore::Game::Religion&) const;
    [[nodiscard]] Simulation::Religion::Id ComputeReligiousMajority(const GameCore::Game::Religion&, const ReligionInCityList* list = nullptr) const;
    // The population on parent->city must already include the change.
    void DoPopulationChange(std::int32_t delta, const GameCore::Game::Religion&);
    void RecomputeFollowers(Simulation::Religion::Id previous, Simulation::Religion::Id responsible, const GameCore::Game::Religion&);
    void OnPlayerGaveInfluenceToken(const GameCore::Game::Religion&);
    static void AddReligiousPressureToList(Simulation::Religion::Id type, Simulation::Religion::Q8 amount, ReligionInCityList&);
    static void RemoveOtherReligionsFromList(Simulation::Religion::Id keep, std::int32_t percent, ReligionInCityList&);
    void AddReligiousPressure(Simulation::Religion::Id type, Simulation::Religion::Q8 amount, Simulation::Religion::Id responsible, const GameCore::Game::Religion&);
    void RemoveOtherReligions(Simulation::Religion::Id keep, std::int32_t percent);
    void RemovePressureOneReligion(Simulation::Religion::Id type, Simulation::Religion::Q8 amount, Simulation::Religion::Id responsible, const GameCore::Game::Religion&);
    [[nodiscard]] Simulation::Religion::Q8 PressureNeededForMajority(Simulation::Religion::Id type) const;
    void DoReligionFounded(Simulation::Religion::Id type, const GameCore::Game::Religion&);
    void AddOneFollower(Simulation::Religion::Id type, const GameCore::Game::Religion&);
    void SetAllCityToReligion(Simulation::Religion::Id type, const GameCore::Game::Religion&);
    void RecomputeFollowersForList(ReligionInCityList&) const;
    void SimulateSpreadReligion(Simulation::Religion::Id type, std::int32_t remove_percent, Simulation::Religion::Q8 amount,
        Simulation::Religion::Id& projected_majority, std::int32_t& followers, const GameCore::Game::Religion&) const;

    void ChangePressureModifier(std::int32_t delta);
    void SetReligionIgnorePressure(bool value);
    [[nodiscard]] bool IsReligionIgnorePressure() const;
    [[nodiscard]] bool HasHolySite() const;
    [[nodiscard]] Simulation::Religion::Q8 GetPressureFromCity(const GameCore::Game::Religion&) const;
    [[nodiscard]] Simulation::Religion::Q8 GetTotalPressureOnCity(Simulation::Religion::Id type, const GameCore::Game::Religion&) const;
    void SetNextReligionDirty();
    void RecomputeNextReligion(const GameCore::Game::Religion&);

public:
    GameCore::ReligionTypes GetNextReligion() const;
    int GetTurnsToNextReligion() const;
    // Linux XP2 RVA 0x28af250
    Religion& operator=(const Religion&) = default;
    // Linux XP2 RVA 0x28c2c50
    ~Religion() = default;
    void DoFoundCity();

    Simulation::Religion::Q8 GetAdjacentCityReligiousPressure(Simulation::Religion::Id type, const Religion& source, const GameCore::Game::Religion& game,
        std::span<const GameCore::Player::Diplomacy> players, const Simulation::Deals::Treaties* treaties) const;

    void GetReligiousPressureBreakdown(eastl::vector<GameCore::City::CityReligiousPressure>& sources, const GameCore::Game::Religion& game,
        std::span<const GameCore::Player::Diplomacy> players, const Simulation::Deals::Treaties* treaties) const;
    // XP2 declaration 0x28c4dc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City
