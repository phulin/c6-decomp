#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Game/VictoryManager.hpp"

namespace GameCore::City { struct Instance; }
namespace Simulation::CityTransfer { struct World; }

namespace GameCore::Definition {

struct ScoringLineItem : Simulation::Score::LineItem {
    Simulation::Victory::Id priority;
    [[nodiscard]] Simulation::Victory::Id GetTieBreakerPriority() const;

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

} // namespace GameCore::Definition

namespace Simulation::Victory {

struct TeamWorld {
    Initialization::Initializer& game;
    const CityTransfer::World& transfers;
    std::span<const GameCore::Definition::ScoringLineItem> tie_breakers{};
    Requirements::Signal<Id> player_destroyed{};
    Requirements::Signal<const GameCore::City::Instance*, bool> built{};
    Requirements::Signal<const GameCore::City::Instance*> destroyed{};
    Requirements::Signal<Id, const GameCore::City::Instance*> razed{};

    const GameCore::Player::Scoring& GetScoring(Id player) const;
    Id GetScore(Id player) const;
    const std::vector<Id>& GetWasEverAliveMajorIDs() const;
    bool HasEverBuiltACity(Id player) const;
    bool CountsForDomination(const GameCore::City::Instance&) const;
};

struct TeamScore {
    Id team;
    Id score_q8;
    bool operator==(const TeamScore&) const = default;
};

}

namespace GameEffects::Requirements {

class TeamHasHighestScore final : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2551950
    TeamHasHighestScore(Simulation::Victory::TeamWorld& world, Simulation::Victory::Id team, bool game_interface = true)
        : world_(world), team_(team), game_interface_(game_interface) {}
    ~TeamHasHighestScore() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    static void FilterByHighestScore(std::vector<Simulation::Victory::TeamScore>& scores);
    static bool ContainsTeam(std::span<const Simulation::Victory::TeamScore> scores, Simulation::Victory::Id team);
    void OnGameTurnIncremented();
private:
    Simulation::Victory::TeamWorld& world_;
    Simulation::Victory::Id team_;
    bool game_interface_;
    std::array<Simulation::Victory::Unsubscribe, 3> handles_{};

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

class TeamDominationVictory final : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25dba50
    TeamDominationVictory(Simulation::Victory::TeamWorld& world, Simulation::Victory::Id team) : world_(world), team_(team) {}
    ~TeamDominationVictory() override;
    bool GetProgress(Simulation::Victory::Id& current, Simulation::Victory::Id& total) const override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityBuiltOrDestroyed(const GameCore::City::Instance*);
    void OnCityRazed(Simulation::Victory::Id player, const GameCore::City::Instance*);
    void OnPlayerRemoved(Simulation::Victory::Id player);
private:
    Simulation::Victory::TeamWorld& world_;
    Simulation::Victory::Id team_;
    std::array<Simulation::Victory::Unsubscribe, 4> handles_{};

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
