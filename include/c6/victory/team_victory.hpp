#pragma once

#include "xp2/types.hpp"

#include "c6/score/score.hpp"
#include "c6/victory/victory.hpp"

namespace c6::found_city { struct Record; }
namespace c6::city_transfer { struct World; }

namespace c6::victory {

struct TieBreaker : score::LineItem {
    Id priority;
    [[nodiscard]] Id GetTieBreakerPriority() const;

public:
    // XP2 declaration 0x22172a0
    void SetCategory(const char * category);
    // XP2 declaration 0x22172c0
    void SetLineItemType(const char * lineItemType);
    // XP2 declaration 0x2217300
    void SetName(const char * name);
    // XP2 declaration 0x226de60
    static void Construct();
    // XP2 declaration 0x226dee0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226def0
    void SetIsBuildings(bool buildings);
    // XP2 declaration 0x226df00
    void SetIsCities(bool cities);
    // XP2 declaration 0x226df10
    void SetIsCivics(bool civics);
    // XP2 declaration 0x226df20
    void SetIsConverted(bool converted);
    // XP2 declaration 0x226df30
    void SetIsDistricts(bool districts);
    // XP2 declaration 0x226df40
    void SetIsEraScore(bool eraScore);
    // XP2 declaration 0x226df50
    void SetIsGoldPerTurn(bool goldPerTurn);
    // XP2 declaration 0x226df60
    void SetIsGreatPeople(bool greatPeople);
    // XP2 declaration 0x226df80
    void SetMultiplier(float multiplier);
    // XP2 declaration 0x226df90
    void SetIsPillage(bool pillage);
    // XP2 declaration 0x226dfb0
    void SetIsPopulation(bool population);
    // XP2 declaration 0x226dfd0
    void SetIsReligion(bool religion);
    // XP2 declaration 0x226dff0
    void SetIsScaleByCost(bool scaleByCost);
    // XP2 declaration 0x226e010
    void SetIsScoringScenario1(bool scoringScenario1);
    // XP2 declaration 0x226e030
    void SetIsScoringScenario2(bool scoringScenario2);
    // XP2 declaration 0x226e050
    void SetIsScoringScenario3(bool scoringScenario3);
    // XP2 declaration 0x226e070
    void SetIsTechs(bool techs);
    // XP2 declaration 0x226e090
    void SetTieBreakerPriority(int32_t tieBreakerPriority);
    // XP2 declaration 0x226e0a0
    void SetIsTrade(bool trade);
    // XP2 declaration 0x226e0c0
    void SetIsWonders(bool wonders);
    // XP2 declaration 0x22802c0
    // XP2 declaration 0x2280300
    void Destruct();
    // XP2 declaration 0x2303420
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2303950
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231e2b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e2e0
    const char * GetTypeName() const;
    // XP2 declaration 0x2320be0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2320f30
    void SetCategoryReference(const GameCore::Definition::ScoringCategory * categoryReference);
};

struct TeamWorld {
    initialization::Initializer& game;
    const city_transfer::World& transfers;
    std::span<const TieBreaker> tie_breakers{};
    requirements::Signal<Id> player_destroyed{};
    requirements::Signal<const found_city::Record*, bool> built{};
    requirements::Signal<const found_city::Record*> destroyed{};
    requirements::Signal<Id, const found_city::Record*> razed{};

    const score::Scoring& GetScoring(Id player) const;
    Id GetScore(Id player) const;
    const std::vector<Id>& GetWasEverAliveMajorIDs() const;
    bool HasEverBuiltACity(Id player) const;
    bool CountsForDomination(const found_city::Record&) const;
};

struct TeamScore {
    Id team;
    Id score_q8;
    bool operator==(const TeamScore&) const = default;
};

class TeamHasHighestScore final : public requirements::SimpleRequirement {
public:
    // Linux XP2 RVA 0x2551950
    TeamHasHighestScore(TeamWorld& world, Id team, bool game_interface = true)
        : world_(world), team_(team), game_interface_(game_interface) {}
    ~TeamHasHighestScore() override;
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    static void FilterByHighestScore(std::vector<TeamScore>& scores);
    static bool ContainsTeam(std::span<const TeamScore> scores, Id team);
    void OnGameTurnIncremented();
private:
    TeamWorld& world_;
    Id team_;
    bool game_interface_;
    std::array<Unsubscribe, 3> handles_{};

public:
    // XP2 declaration 0x23932b0
    static const char * GetTypeName();
    // XP2 declaration 0x23932c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2393520
    void Destruct();
};

class TeamDominationVictory final : public requirements::SimpleRequirement {
public:
    // Linux XP2 RVA 0x25dba50
    TeamDominationVictory(TeamWorld& world, Id team) : world_(world), team_(team) {}
    ~TeamDominationVictory() override;
    bool GetProgress(Id& current, Id& total) const override;
    bool OnInitialize(const requirements::Parameters&) override;
    requirements::State Test() override;
    void OnCityBuiltOrDestroyed(const found_city::Record*);
    void OnCityRazed(Id player, const found_city::Record*);
    void OnPlayerRemoved(Id player);
private:
    TeamWorld& world_;
    Id team_;
    std::array<Unsubscribe, 4> handles_{};

public:
    // XP2 declaration 0x23c9040
    static const char * GetTypeName();
    // XP2 declaration 0x23c9050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c95d0
    void Destruct();
};

} // namespace c6::victory
