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
    void SetCategory(const char* value);
    void SetLineItemType(const char * lineItemType);
    void SetName(const char* value);
    // XP2 declaration 0x226de60
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetIsBuildings(bool value);
    void SetIsCities(bool value);
    void SetIsCivics(bool value);
    void SetIsConverted(bool value);
    void SetIsDistricts(bool value);
    void SetIsEraScore(bool value);
    void SetIsGoldPerTurn(bool value);
    void SetIsGreatPeople(bool value);
    void SetMultiplier(float value);
    void SetIsPillage(bool value);
    void SetIsPopulation(bool value);
    void SetIsReligion(bool value);
    void SetIsScaleByCost(bool value);
    void SetIsScoringScenario1(bool value);
    void SetIsScoringScenario2(bool value);
    void SetIsScoringScenario3(bool value);
    void SetIsTechs(bool value);
    void SetTieBreakerPriority(std::int32_t value);
    void SetIsTrade(bool value);
    void SetIsWonders(bool value);
    // XP2 declaration 0x22802c0
    // XP2 declaration 0x2280300
    void Destruct();
    void SetCollectionIndex(std::uint32_t value);
    std::uint32_t GetTypeHash() const;
    std::string m_LineItemType{};
    std::uint32_t line_item_type_hash{};
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    std::int32_t GetDatabaseRowId() const;
    const GameCore::Definition::ScoringCategory* category_reference{};
    void SetCategoryReference(const GameCore::Definition::ScoringCategory * categoryReference);

    std::int32_t database_row_id{};
    std::string category{};
    std::string name{};
    std::uint32_t collection_index{};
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
    static const char * GetTypeName();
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
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c95d0
    void Destruct();
};

} // namespace c6::victory
