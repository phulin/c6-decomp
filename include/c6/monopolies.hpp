#pragma once

#include "c6/attachment_effects.hpp"
#include "c6/geometry.hpp"
#include "c6/game_components.hpp"

#include <array>
#include <map>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace c6 { struct ProjectProduction; struct ProductionDiagnostics; }
namespace c6::found_city { struct Record; }
namespace c6::builder { struct World; struct Parameters; }
namespace c6::city_transfer { struct World; }
namespace c6::initialization { struct Player; struct StartingUnit; }
namespace c6::research { struct Technology; }
namespace c6::trade { struct Manager; }

namespace c6::monopolies {

using Int = std::int32_t;
using Hash = std::uint32_t;

struct Parameters {
    // Fallbacks passed to the global parameter loader.
    Int required = 60, medium = 75, maximum = 100;
    Int base_gold = 5, medium_gold = 10, maximum_gold = 25, foreign_trade_gold = 5;
};

struct ResourceMonopolySummary {
    Int player, count;
    ResourceMonopolySummary();

#if 0 // XP2 scaffold
// GameCore::Game::Economic::ResourceMonopolySummary
public:
    // XP2 declaration 0x264d060
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Business {
    Int player, resource;
    bool deactivated = false;
    Business();
    Business(Int owner, Int type, bool inactive = false)
        : player(owner), resource(type), deactivated(inactive) {}

#if 0 // XP2 scaffold
// GameCore::Game::Economic::PlayerIndustry
public:
    // XP2 declaration 0x264d0c0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct PlayerCorporation : Business {
    PlotCoord location = PlotCoord::Default();
    std::string name{};
    using Business::Business;
    PlayerCorporation();
    PlayerCorporation(const PlayerCorporation&);
    PlayerCorporation& operator=(const PlayerCorporation&) = default;

#if 0 // XP2 scaffold
// GameCore::Game::Economic::PlayerCorporation
public:
    // XP2 declaration 0x264cc80
    ~PlayerCorporation();
    // XP2 declaration 0x2651ea0
    PlayerCorporation(GameCore::Game::Economic::PlayerCorporation &&);
    // XP2 declaration 0x2652010
    GameCore::Game::Economic::PlayerCorporation & operator=(GameCore::Game::Economic::PlayerCorporation &&);
    // XP2 declaration 0x2654610
    GameCore::Game::Economic::PlayerCorporation & operator=(const GameCore::Game::Economic::PlayerCorporation &);
    // XP2 declaration 0x264d140
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

[[nodiscard]] bool IsResourceExtractableAt(const builder::World&, Int player, const Map::Plot*);
[[nodiscard]] bool HasRouteTo(const trade::Manager&, Int player, Int other);

enum class Signal {
    constructed, pillaged, repaired, destroyed, destroyed_by_unit,
    technology_researched, city_transferred, tile_resource_visibility_changed
};

struct Manager final : components::Component {
    Manager();
    ~Manager() override;
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    std::uint64_t archive_id;
    static const Manager* Get(const components::Game&);
    static Manager* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<Manager> CreateComponent();
    // The builder and city transfer managers must share the same founding world.
    builder::World* world = nullptr;
    city_transfer::World* cities = nullptr;
    const trade::Manager* trade = nullptr;
    Parameters parameters{};
    std::function<bool(Hash)> capability{};
    std::function<Int(Int, Hash)> allowance{};
    // Synchronous. A loss without a successor also uses the gained signal in XP2.
    std::function<void(Int, Int)> gained{}, lost{};

    // Populated from the map's cached counts during restoration.
    std::vector<Int> map_resources{};
    std::vector<Business> industries{};
    std::vector<PlayerCorporation> corporations{};
    std::function<void(Hash event, PlotCoord, Int player, Int resource, Int count)> corporation_report{};
    std::function<void(Hash event, PlotCoord, Int player, Int resource)> rename_report{};
    std::function<void(Hash notice, Int player, Int resource, PlotCoord)> business_notice{};

    using Release = std::function<void()>;
    std::function<Release(Signal, Manager&)> subscribe{};
    // GreatWork_ImprovementType resource hashes keyed by Great Work collection index.
    std::map<Int, Hash> product_resources{};
    Int corporation_improvement = -1;
    std::function<void(found_city::Record&, Int type)> work_added{};
    std::function<void(Hash event, Int player, const found_city::Record&, Int building, Int work)> report{};
    std::function<void(Hash notice, const found_city::Record&, Int building, Int type)> notify{};

    void Initialize() override;
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void Uninitialize() override;
    bool InitializeVisualState(Int sequence);
    bool RestoreVisualState(Int sequence);
    void GetPlayerIndustries(std::vector<Business>&) const;
    void GetPlayerCorporations(std::vector<PlayerCorporation>&) const;
    [[nodiscard]] bool CityHasImprovementType(const found_city::Record*, Int type) const;
    static bool IndustryTechMatches(const research::Technology&, Hash);
    static bool CorporationTechMatches(const research::Technology&, Hash);
    void BindBusinessRules(Int industry_required, Int corporation_required);
    [[nodiscard]] std::string GetCorporationName(Int player, Int resource) const;
    void SetCorporationName(Int player, Int resource, std::string name);
    [[nodiscard]] bool CityHasResourceCorporation(const found_city::Record*, Int resource,
                                                  bool final_check, ProductionDiagnostics*) const;
    [[nodiscard]] bool CanCreateNewProduct(Int player, Int resource) const;
    [[nodiscard]] bool HasAvailableBuildingForProduct(Int player) const;
    bool GrantRandomProduct(Int player, found_city::Record*, Int resource);
    void BindProducts(found_city::Record&, ProjectProduction&) const;
    void Reset();
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] bool IsAllowedToUse(Int player) const;
    void RecalculateValues();
    void CalculatePlayerControlledResources();
    void CalculateResourceMonopolies();
    void OnResourceVisibilityChanged(const initialization::Player*, Int resource);
    [[nodiscard]] Int GetNumControlledResources(Int player, Int resource) const;
    [[nodiscard]] Int GetNumResourceType(Int resource) const;
    [[nodiscard]] bool HasResourceMonopoly(Int player) const;
    [[nodiscard]] bool HasResourceMonopolyOf(Int player, Int resource) const;
    [[nodiscard]] bool IsResourceMonopoly(Int resource) const;
    [[nodiscard]] Int GetResourceMonopolyPlayer(Int resource) const;
    void GetMapResources(std::vector<Int>& result) const;
    void GetResourceMonopolies(std::vector<ResourceMonopolySummary>& result) const;
    void GetPlayerControlledResources(std::vector<std::vector<Int>>& result) const;

    void OnImprovementConstructed(const Map::Plot*, const builder::Parameters&);
    void OnTechResearched(const initialization::Player*, Int tech);
    void OnImprovementPillaged(const Map::Plot*, Int type);
    void OnImprovementRepaired(const Map::Plot*, Int type);
    void OnImprovementDestroyed(const Map::Plot*, Int previous_owner, Int type, bool pillaged);
    void OnImprovementDestroyedByUnit(Int type, const initialization::StartingUnit*);
    void OnPlotAnnexed(Int player, const Map::Plot*);
    void OnCityTransferred(const found_city::Record*, Int player);
    void EstablishIndustry(Int player, PlotCoord location);
    void FoundCorporation(Int player, PlotCoord location);
    void DeactivateIndustry(Int player, PlotCoord location);
    void DeactivateCorporation(Int player, PlotCoord location);
    void ReactivateIndustry(Int player, PlotCoord location);
    void ReactivateCorporation(Int player, PlotCoord location);
    void RemoveIndustry(Int player, PlotCoord location);
    void RemoveCorporation(Int player, PlotCoord location);
    [[nodiscard]] bool HasIndustry(Int player) const;
    [[nodiscard]] bool HasIndustryOf(Int player, Int resource) const;
    [[nodiscard]] bool HasCorporation(Int player) const;
    [[nodiscard]] bool HasCorporationOf(Int player, Int resource) const;
    [[nodiscard]] Int GetCorporationPlayer(Int resource) const;
    [[nodiscard]] Int GetNumIndustries(Int player, bool) const;
    [[nodiscard]] Int GetNumCorporations(Int player, bool) const;
    [[nodiscard]] Int GetGoldFromMonopolies(Int player) const;
    [[nodiscard]] Int GetTourismFromMonopolies(Int player) const;

private:
    friend struct Archive;
    std::array<Release, 8> subscriptions_{};
    [[nodiscard]] std::vector<Int> products(Int resource) const;
    std::vector<ResourceMonopolySummary> summaries_{};
    std::vector<std::vector<Int>> controlled_{};

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Game::Economic::Manager
public:
    // No separate body
    const GameCore::Game::Instance & GetParent() const;
    // No separate body
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2646990
    virtual ~Manager();  // virtual slot 0
    // No separate body
    Manager(const GameCore::Game::Economic::Manager &);
    // No separate body
    GameCore::Game::Economic::Manager & operator=(const GameCore::Game::Economic::Manager &);
    // No separate body
    int GetNumResources();
    // XP2 declaration 0x26471e0
    void HandleLogging(String::Basic sEventType, GameCore::ResourceTypes eResource, int iAmount, GameCore::PlayerTypes ePlayer);
    // No separate body
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct CityGrantRandomResourceProduct final : modifiers::BaseEffect {
    explicit CityGrantRandomResourceProduct(Manager& manager) : manager(manager) {}
    Manager& manager;
    Int resource = -1;
    static std::string_view GetTypeName();
    [[nodiscard]] Int GetDefinitionIndex(const modifiers::ArgumentProcessor&, std::string_view, Int fallback) const;
    bool Initialize(const modifiers::Definition&) override;
    bool Apply(const modifiers::Object&) override;
    bool Apply(found_city::Record*);
    bool Remove(const modifiers::Object&) override;
    bool SupportsRemove() const override;

#if 0 // XP2 scaffold
// GameEffects::Effects::CityGrantRandomResourceProduct
public:
    // XP2 declaration 0x2433bc0
    virtual ~CityGrantRandomResourceProduct();  // virtual slot 0
    // XP2 declaration 0x24d2510
    CityGrantRandomResourceProduct();
    // XP2 declaration 0x235edb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::monopolies
