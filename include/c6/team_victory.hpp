#pragma once

#include "c6/score.hpp"
#include "c6/victory.hpp"

namespace c6::found_city { struct Record; }
namespace c6::city_transfer { struct World; }

namespace c6::victory {

struct TieBreaker {
    score::LineItem item;
    Id priority;
    [[nodiscard]] Id GetTieBreakerPriority() const;

#if 0 // XP2 scaffold
// GameCore::Definition::ScoringLineItem
public:
    // XP2 declaration 0x226de60
    TieBreaker();
    // XP2 declaration 0x22802c0
    // XP2 declaration 0x2280300
    virtual ~TieBreaker();  // virtual slot 0
    // No separate body
    TieBreaker(const GameCore::Definition::ScoringLineItem &);
    // No separate body
    TieBreaker(GameCore::Definition::ScoringLineItem &&);
    // No separate body
    GameCore::Definition::ScoringLineItem & operator=(const GameCore::Definition::ScoringLineItem &);
    // No separate body
    GameCore::Definition::ScoringLineItem & operator=(GameCore::Definition::ScoringLineItem &&);
    // XP2 declaration 0x2320be0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226dee0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2303420
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2303950
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e2e0
    const char * GetTypeName() const;
    // XP2 declaration 0x2b7c6f0  stock definition
    bool IsBuildings() const;
    // XP2 declaration 0x226def0
    void SetIsBuildings(bool buildings);
    // No separate body
    const char * GetCategory() const;
    // XP2 declaration 0x22172a0
    void SetCategory(const char * category);
    // XP2 declaration 0x2b7c5d0  stock definition
    bool IsCities() const;
    // XP2 declaration 0x226df00
    void SetIsCities(bool cities);
    // XP2 declaration 0x2b7c5e0  stock definition
    bool IsCivics() const;
    // XP2 declaration 0x226df10
    void SetIsCivics(bool civics);
    // XP2 declaration 0x2b7c700  stock definition
    bool IsConverted() const;
    // XP2 declaration 0x226df20
    void SetIsConverted(bool converted);
    // XP2 declaration 0x2b7c5f0  stock definition
    bool IsDistricts() const;
    // XP2 declaration 0x226df30
    void SetIsDistricts(bool districts);
    // XP2 declaration 0x2b7c6e0  stock definition
    bool IsEraScore() const;
    // XP2 declaration 0x226df40
    void SetIsEraScore(bool eraScore);
    // XP2 declaration 0x2b7c670  stock definition
    bool IsGoldPerTurn() const;
    // XP2 declaration 0x226df50
    void SetIsGoldPerTurn(bool goldPerTurn);
    // XP2 declaration 0x2b7c600  stock definition
    bool IsGreatPeople() const;
    // XP2 declaration 0x226df60
    void SetIsGreatPeople(bool greatPeople);
    // No separate body
    const char * GetLineItemType() const;
    // No separate body
    uint32 GetLineItemTypeHash() const;
    // XP2 declaration 0x22172c0
    void SetLineItemType(const char * lineItemType);
    // XP2 declaration 0x2b7c5c0  stock definition
    float GetMultiplier() const;
    // XP2 declaration 0x226df80
    void SetMultiplier(float multiplier);
    // No separate body
    const char * GetName() const;
    // XP2 declaration 0x2217300
    void SetName(const char * name);
    // XP2 declaration 0x2b7c660  stock definition
    bool IsPillage() const;
    // XP2 declaration 0x226df90
    void SetIsPillage(bool pillage);
    // XP2 declaration 0x2b7c610  stock definition
    bool IsPopulation() const;
    // XP2 declaration 0x226dfb0
    void SetIsPopulation(bool population);
    // XP2 declaration 0x2b7c620  stock definition
    bool IsReligion() const;
    // XP2 declaration 0x226dfd0
    void SetIsReligion(bool religion);
    // No separate body
    bool IsScaleByCost() const;
    // XP2 declaration 0x226dff0
    void SetIsScaleByCost(bool scaleByCost);
    // XP2 declaration 0x2b7c680  stock definition
    bool IsScoringScenario1() const;
    // XP2 declaration 0x226e010
    void SetIsScoringScenario1(bool scoringScenario1);
    // XP2 declaration 0x2b7c6a0  stock definition
    bool IsScoringScenario2() const;
    // XP2 declaration 0x226e030
    void SetIsScoringScenario2(bool scoringScenario2);
    // XP2 declaration 0x2b7c6c0  stock definition
    bool IsScoringScenario3() const;
    // XP2 declaration 0x226e050
    void SetIsScoringScenario3(bool scoringScenario3);
    // XP2 declaration 0x2b7c630  stock definition
    bool IsTechs() const;
    // XP2 declaration 0x226e070
    void SetIsTechs(bool techs);
    // XP2 declaration 0x226e090
    void SetTieBreakerPriority(int32 tieBreakerPriority);
    // XP2 declaration 0x2b7c650  stock definition
    bool IsTrade() const;
    // XP2 declaration 0x226e0a0
    void SetIsTrade(bool trade);
    // XP2 declaration 0x2b7c640  stock definition
    bool IsWonders() const;
    // XP2 declaration 0x226e0c0
    void SetIsWonders(bool wonders);
    // No separate body
    const GameCore::Definition::ScoringCategory * GetCategoryReference() const;
    // XP2 declaration 0x2320f30
    void SetCategoryReference(const GameCore::Definition::ScoringCategory * categoryReference);
    // XP2 declaration 0x231e2b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasHighestScore
public:
    // XP2 declaration 0x2551950
    TeamHasHighestScore();
    // XP2 declaration 0x2393520
    virtual ~TeamHasHighestScore();  // virtual slot 0
    // XP2 declaration 0x23932b0
    static const char * GetTypeName();
    // XP2 declaration 0x23932c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class TeamDominationVictory final : public requirements::SimpleRequirement {
public:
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamDominationVictory
public:
    // XP2 declaration 0x25dba50
    TeamDominationVictory();
    // XP2 declaration 0x23c95d0
    virtual ~TeamDominationVictory();  // virtual slot 0
    // XP2 declaration 0x23c9040
    static const char * GetTypeName();
    // XP2 declaration 0x23c9050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::victory
