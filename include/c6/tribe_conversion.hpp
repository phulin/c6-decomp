#pragma once

#include "c6/tribe_lifecycle.hpp"

namespace c6 {

namespace contact { struct Manager; }
namespace elimination { struct World; }
namespace eras { struct GameEras; }
namespace found_city { struct Record; }
namespace stats { struct Stats; }

// Loaded joins retain definition order, including duplicate matches.
struct ClanUnitCondition {
    std::int32_t tribe_type, unit, max_per_tribe, replaces = -1;
};

struct TribeConversion {
    using Id = std::int32_t;
    using Hash = std::uint32_t;
    using Unit = initialization::StartingUnit;

    TribeLifecycle& lifecycle;
    elimination::World& players;
    eras::GameEras& eras;
    contact::Manager& contacts;
    Id standard_points, standard_claim_interval, strength_range;
    Id threshold = 0, turns_since_claim = 0;
    std::vector<std::pair<Hash, Hash>> civilization_traits{}; // Civilization and trait hashes.
    std::vector<ClanUnitCondition> conditions{};
    std::function<stats::Stats&(Id)> stats_for{};
    std::function<void(Unit*, Id, bool, bool, Unit**)> change_owner{};
    std::function<void(Hash, PlotCoord, Id)> validity_report{};
    std::function<void(Id)> slot_changed{}, created_log{};
    std::function<void(BarbarianTribe&, Id)> converted{}, claimed{};
    std::function<void()> log_stats{};

    // Bind once after configuring the clan and lifecycle managers.
    void Bind();
    void Reset();
    [[nodiscard]] Id GetConversionPointThreshold() const;
    [[nodiscard]] Id CountConversionCandidatesAvailable() const;
    [[nodiscard]] bool IsTribeValidCityLocation(const BarbarianTribe*) const;
    [[nodiscard]] bool CanTribeConvertToMinorCivNow(const BarbarianTribe*) const;
    void RefreshAllTribeConversionValidity();
    void InitializePostLoad();
    void OnTribeCreated(const BarbarianTribe*);
    void OnCityBuilt(const found_city::Record&);
    [[nodiscard]] Id GetCurrentEra() const;
    void PopulatePlayerStatsFromTribe(Id, const BarbarianTribe*);
    void ConvertTribeToMinorCiv(BarbarianTribe*);

    void RebuildUniqueUnitClaimList();
    void OnGameStarted();
    [[nodiscard]] bool IsUnitAllowedByTribeData(const BarbarianTribe*, Id unit) const;
    [[nodiscard]] bool CanTribeTrainUnit(const BarbarianTribe*, Id unit) const;
    [[nodiscard]] Id GetUnitEraAvailable(Id unit) const;
    [[nodiscard]] bool CanTribeClaimUniqueUnit(const BarbarianTribe*, Id unit) const;
    [[nodiscard]] Id CountTribeUniqueUnitClaims(Id tribe) const;
    void ClearTribeUniqueUnitClaim(Id unit);
    void TribeClaimUniqueUnit(Id tribe, Id claim);
    Id SelectNextTribeToClaimUniqueUnit();
    bool AttemptTribeClaimUniqueUnit(const BarbarianTribe&);
    void DoTurnActivate(bool first);
};

} // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Barbarian::ClansManager
namespace GameCore::Barbarian {
class ClansManager {
public:
    // XP2 declaration 0x283b040
    ~ClansManager();
    // XP2 declaration 0x283b160
    GameCore::Barbarian::ClansManager & operator=(GameCore::Barbarian::ClansManager &&);
    // XP2 declaration 0x2636e20
    ClansManager();
    // XP2 declaration 0x263c5c0
    void LogEvent(int iTribeIndex, String::Basic sEvent);
    // XP2 declaration 0x2638c40
    GameCore::BarbarianTribeTypes SelectTribeTypeForPlot(GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2638d60
    int GetTribePriorityForPlot(GameCore::BarbarianTribeTypes eTribeType, GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2638ec0
    static bool TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet * pkSetInfo, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x263a260
    GameCore::TechTypes GetBestTechStealForTribe(GameCore::Barbarian::Instance * pkTribe) const;
    static const int BARBARIAN_CLANSMANAGER_LOGGING_CLANSTATS = -1115437972;
    static const int BARBARIAN_CLANSMANAGER_LOGGING_PLAYERSTATS = -280271758;
    static const int BARBARIAN_CLANSMANAGER_LOGGING_EVENTS = -847619471;
    // No separate body
    void LogClanSpawned(GameCore::Barbarian::Instance &);
    // No separate body
    void LogClanDestroyed(GameCore::Barbarian::Instance &);
    // XP2 declaration 0x263c7a0
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x263b250
    void OnTribeClaimedUniqueUnit(GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnit);
    // XP2 declaration 0x263b140
    void OnTribeStoleTech(GameCore::Barbarian::Instance * pkTribe, GameCore::TechTypes eTech);
    // XP2 declaration 0x263b360
    void OnTribeConvertedToCiv(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x263c460
    void OnGameTurnEnded(uint uiCurrentTurn);
    // XP2 declaration 0x26376a0
    void InitializeLogging();
    // XP2 declaration 0x2638560
    void LogStats();
    GameCore::Message::Handle m_kOnTribeCreated;  // offset 0x8
    GameCore::Message::Handle m_kOnTribeDestroyed;  // offset 0x18
    GameCore::Message::Handle m_kOnTribeStoleTech;  // offset 0x28
    GameCore::Message::Handle m_kOnTribeClaimedUniqueUnit;  // offset 0x38
    GameCore::Message::Handle m_kOnTribeConvertedToCiv;  // offset 0x48
    GameCore::Message::Handle m_kOnTribeRaided;  // offset 0x58
    GameCore::Message::Handle m_kOnTribeHired;  // offset 0x68
    GameCore::Message::Handle m_kOnTribeBribed;  // offset 0x78
    GameCore::Message::Handle m_kOnTribeBribeExpired;  // offset 0x88
    GameCore::Message::Handle m_kOnTribeRansomed;  // offset 0x98
    GameCore::Message::Handle m_kOnTribeIncited;  // offset 0xa8
    GameCore::Message::Handle m_kOnCityBuilt;  // offset 0xb8
    GameCore::Message::Handle m_kOnGameTurnEnded;  // offset 0xc8
    GameCore::ParentPtr<GameCore::Barbarian::Manager> m_pBarbarianManager;  // offset 0xd8
    GameCore::Barbarian::UniqueUnitClaimList m_aUniqueUnitClaims;  // offset 0xe0
    int m_iUniqueUnitClaimCounter;  // offset 0x100
    int m_iConversionPointThreshold;  // offset 0x104
};
}
#endif // XP2 scaffold
