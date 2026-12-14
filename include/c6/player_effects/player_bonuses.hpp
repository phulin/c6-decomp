#pragma once

#include "c6/components/game_components.hpp"
#include <span>
#include "c6/player_effects/player_effects.hpp"
#include "c6/score/score.hpp"
#include "c6/stats/stats.hpp"

namespace c6::policies { struct PlayerPolicies; }
namespace c6::found_city { struct Player; }

namespace c6::player_effects {

struct BonusArguments {
    Id amount_q8 = 0, district = -1, project = -1, promotion_class = -1;
    bool enable = false, ignore = false;
    std::shared_ptr<const void> context{};
};

struct CitySite {
    Id owner, city;
    PlotCoord location;
};

struct DistrictSite {
    Id owner, city, district;
    PlotCoord location;
};

struct Bonuses {
    Player& player;
    Id great_person_favor = 0;
    // Government bonus definitions in collection order, with their signed flat amounts.
    struct FlatBonus { Hash hash; Id amount = 0; };
    std::vector<FlatBonus> flat{};
    const policies::PlayerPolicies* policies = nullptr;
    std::uint64_t archive_id = UINT32_MAX;
    void Initialize(std::span<const Hash> definitions);
    void Reset(std::span<const Hash> definitions);
    void Uninitialize();
    Id GetTypeIndex(Hash type) const;
    Id GetIndex(Hash type) const;
    Id GetFlatBonus(Hash type) const;
    Id GetTotalBonus(Hash type) const;
    void ChangeFlatBonus(Hash type, Id delta);
    void ChangeNumberOfModifiedCityTiles(Id amount);
    void ChangePillageDistrictModifiers(Id amount);
    void ChangePillageImprovementModifiers(Id amount);
    void ChangeHealingFromDispersal(Id amount);
    void ChangeFoundForeignContinentCityTradeRoute(Id amount);
    void ChangeGoldenAgeAddTradeRoute(Id amount);
    void ChangeModifiedLevyTokens(Id amount);
    void ChangeIgnoreStrategicResourceLevied(Id amount);
    Id GetNumberOfModifiedCityTiles() const;
    Id GetPillageDistrictModifiers() const;
    Id GetPillageImprovementModifiers() const;
    bool GetIgnoreStrategicResourceLevied() const;
    void SetCombatAdjacency(bool enable);
    void SetMoveCapitalDistrict(Id district);
    void SetMoveCapitalProject(Id project);
    Id GetMoveCapitalProject() const;
    Id GetMoveCapitalDistict() const;
    void ChangGreatPersonFavorModifier(Id amount);
    Id GetGreatPersonFavorModifier() const;
    void SetFoundForeignContinentCityAddUnitClasses(Id type);
    void RemoveFoundForeignContinentCityAddUnitClasses(Id type);
    std::vector<Id> GetFoundForeignContinentCityAddUnitClasses() const;
    void SetDistrictAddNavalUnits(Id type);
    void RemoveDistrictAddNavalUnits(Id type);
    std::vector<Id> GetDistrictAddNavalUnitsArray() const;
    bool GetDistrictAddNavalUnits(Id district) const;
};

// Factories run before XP2 assigns the owning player. Bind its existing
// gameplay state when the player starts, retaining the loaded definition order.
struct BonusComponent final : components::PlayerComponent {
    initialization::Initializer& game;
    std::span<const Hash> definitions;
    std::optional<Bonuses> state{};
    std::vector<Bonuses::FlatBonus> initial_flat{};
    BonusComponent(initialization::Initializer&, std::span<const Hash>);
    static void Register(components::PlayerManager&, const char*, components::Factory);
    static std::unique_ptr<BonusComponent> Create(initialization::Initializer&, std::span<const Hash>);
    void InitializePlayer(Id id) override;
    void ResetPlayer() override;
    void Uninitialize() override;

    static const BonusComponent* Get(const components::PlayerManager&, Id);
    static const BonusComponent* Get(const components::PlayerManager&, const components::PlayerComponents*);
    static const BonusComponent* Get(const components::PlayerManager&, const components::PlayerComponents&);
    static BonusComponent* Edit(components::PlayerManager&, Id);
    static BonusComponent* Edit(components::PlayerManager&, components::PlayerComponents*);
    static BonusComponent* Edit(components::PlayerManager&, components::PlayerComponents&);

};

// The host owns the city creation, influence and reporting services.
struct PlayerEvents {
    Bonuses& bonuses;
    const found_city::Player& cities;
    score::Player& trade;
    stats::Stats& stats;
    const stats::Training& training;
    Economic speed{100};
    std::function<void(Id target)> give_token{};
    std::function<void(Id city, Id type, PlotCoord location, Id formation, bool)> create_unit{};
    std::function<bool()> world_builder_active{};

    Id GetHomeContinent() const;
    Id GetCapitalContinent() const;
    void CityDestroyed(Id listener, const CitySite*) const;
    void OnCityDestroyed(const CitySite*) const;
    void OnPlayerLevyMilitary(Id sender, Id target) const;
    void OnPlayerGoldenAgeChanged(Id owner, bool started) const;
    void OnCityFoundedNewContinent(const CitySite*, Id continent) const;
    void OnDistrictConstructed(const DistrictSite*, bool constructed) const;
    void OnGreatPersonCreated(const Id* owner) const;
};

struct AdjustFlatBonus {
    Id amount = 0;
    Hash bonus = 0;
    bool Initialize(Id amount_q8 = 0, const std::string& bonus_type = {});
    bool Apply(Bonuses&) const;
    bool Remove(Bonuses&) const;

};

struct AdjustPlayerCityTiles {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

};

struct AdjustUnitPillageDistrictModifier {
    std::shared_ptr<const void> context{};
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

};

struct AdjustUnitPillageImprovementModifier {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

};

struct AdjustPlayerHealingFromDispersal {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

};

struct FoundForeignContinentCityTradeRouteCapacity {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;
    bool SupportsRemove() const;

};

struct GoldenAgeTradeRouteCapacity {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;
    bool SupportsRemove() const;

};

struct GrantInfluenceTokenLevyMilitary {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses&) const;
    bool SupportsRemove() const;

};

struct AdjustPlayerGreatPersonFavorModifier {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;
    bool SupportsRemove() const;

};

struct GrantCombatAdjacency {
    bool enable = false;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses&) const;
    bool SupportsRemove() const;

};

struct AdjustDistrictAddNavalUnit {
    Id district = -1;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;
    bool SupportsRemove() const;

};

struct AdjustSettledForeignContinentUnitClass {
    Id promotion = -1;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;
    bool SupportsRemove() const;

};

struct AdjustPlayerCapital {
    Id district = -1, project = -1;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

};

struct AdjustUnitIgnoreStrategicResourceLevied {
    bool ignore = false;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

};

} // namespace c6::player_effects
