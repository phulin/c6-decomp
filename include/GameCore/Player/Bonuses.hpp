#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"
#include <span>
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Stats.hpp"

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

public:
    // XP2 declaration 0x2a56710
    // XP2 declaration 0x2a56780
    void Destruct();
    // XP2 declaration 0x2a567a0
    GameCore::Player::Bonuses & Assign(const GameCore::Player::Bonuses & rhs);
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

// Linux XP2 RVA 0x2431c50
struct AdjustFlatBonus {
    Id amount = 0;
    Hash bonus = 0;
    bool Initialize(Id amount_q8 = 0, const std::string& bonus_type = {});
    bool Apply(Bonuses&) const;
    bool Remove(Bonuses&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2489fa0
    static void Construct();
};

// Linux XP2 RVA 0x2431fe0
struct AdjustPlayerCityTiles {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24936c0
    static void Construct();
};

// Linux XP2 RVA 0x24365a0 0x24365d0
struct AdjustUnitPillageDistrictModifier {
    std::shared_ptr<const void> context{};
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2595e00
    static void Construct();
};

// Linux XP2 RVA 0x24365f0
struct AdjustUnitPillageImprovementModifier {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2596360
    static void Construct();
};

// Linux XP2 RVA 0x2437e80
struct AdjustPlayerHealingFromDispersal {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2600590
    static void Construct();
};

// Linux XP2 RVA 0x2438b00
struct FoundForeignContinentCityTradeRouteCapacity {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261da60
    static void Construct();
};

// Linux XP2 RVA 0x2438b20
struct GoldenAgeTradeRouteCapacity {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261dfc0
    static void Construct();
};

// Linux XP2 RVA 0x2438b80
struct GrantInfluenceTokenLevyMilitary {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261efc0
    static void Construct();
};

// Linux XP2 RVA 0x2437e60
struct AdjustPlayerGreatPersonFavorModifier {
    Id amount = 0;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2600030
    static void Construct();
};

// Linux XP2 RVA 0x2434430
struct GrantCombatAdjacency {
    bool enable = false;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e4460
    static void Construct();
};

// Linux XP2 RVA 0x2437830
struct AdjustDistrictAddNavalUnit {
    Id district = -1;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f0000
    static void Construct();
};

// Linux XP2 RVA 0x2438300
struct AdjustSettledForeignContinentUnitClass {
    Id promotion = -1;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260c7c0
    static void Construct();
};

// Linux XP2 RVA 0x2437d60
struct AdjustPlayerCapital {
    Id district = -1, project = -1;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fd9d0
    static void Construct();
};

// Linux XP2 RVA 0x24385d0
struct AdjustUnitIgnoreStrategicResourceLevied {
    bool ignore = false;
    bool Initialize(const BonusArguments& args);
    bool Apply(Bonuses& target) const;
    bool Remove(Bonuses& target) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26138a0
    static void Construct();
};

} // namespace c6::player_effects
