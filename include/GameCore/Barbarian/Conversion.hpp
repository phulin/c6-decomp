#pragma once

#include "GameCore/Barbarian/Instance.hpp"

namespace Simulation::Contact { struct Manager; }
namespace Simulation::Elimination { struct World; }
namespace GameCore::Game { struct Eras; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Player { struct Stats; }

namespace Simulation {

// Loaded joins retain definition order, including duplicate matches.
struct ClanUnitCondition {
    std::int32_t tribe_type, unit, max_per_tribe, replaces = -1;
};

struct TribeConversion {
    using Id = std::int32_t;
    using Hash = std::uint32_t;
    using Unit = GameCore::Unit::Instance;

    TribeLifecycle& lifecycle;
    Elimination::World& players;
    GameCore::Game::Eras& eras;
    Contact::Manager& contacts;
    Id standard_points, standard_claim_interval, strength_range;
    Id threshold = 0, turns_since_claim = 0;
    std::vector<std::pair<Hash, Hash>> civilization_traits{}; // Civilization and trait hashes.
    std::vector<ClanUnitCondition> conditions{};
    std::function<GameCore::Player::Stats&(Id)> stats_for{};
    std::function<void(Unit*, Id, bool, bool, Unit**)> change_owner{};
    std::function<void(Hash, PlotCoord, Id)> validity_report{};
    std::function<void(Id)> slot_changed{}, created_log{};
    std::function<void()> log_stats{};

    // Bind once after configuring the clan and lifecycle managers.
    void Bind();
    void Reset();
    [[nodiscard]] Id GetConversionPointThreshold() const;
    [[nodiscard]] Id CountConversionCandidatesAvailable() const;
    [[nodiscard]] bool IsTribeValidCityLocation(const GameCore::Barbarian::Instance*) const;
    [[nodiscard]] bool CanTribeConvertToMinorCivNow(const GameCore::Barbarian::Instance*) const;
    void RefreshAllTribeConversionValidity();
    void InitializePostLoad();
    void OnTribeCreated(const GameCore::Barbarian::Instance*);
    void OnCityBuilt(const GameCore::City::Instance&);
    [[nodiscard]] Id GetCurrentEra() const;
    void PopulatePlayerStatsFromTribe(Id, const GameCore::Barbarian::Instance*);
    void ConvertTribeToMinorCiv(GameCore::Barbarian::Instance*);

    void RebuildUniqueUnitClaimList();
    void OnGameStarted();
    [[nodiscard]] bool IsUnitAllowedByTribeData(const GameCore::Barbarian::Instance*, Id unit) const;
    [[nodiscard]] bool CanTribeTrainUnit(const GameCore::Barbarian::Instance*, Id unit) const;
    [[nodiscard]] Id GetUnitEraAvailable(Id unit) const;
    [[nodiscard]] bool CanTribeClaimUniqueUnit(const GameCore::Barbarian::Instance*, Id unit) const;
    [[nodiscard]] Id CountTribeUniqueUnitClaims(Id tribe) const;
    void ClearTribeUniqueUnitClaim(Id unit);
    void TribeClaimUniqueUnit(Id tribe, Id claim);
    Id SelectNextTribeToClaimUniqueUnit();
    bool AttemptTribeClaimUniqueUnit(const GameCore::Barbarian::Instance&);
    void DoTurnActivate(bool first);
};

} // namespace Simulation
