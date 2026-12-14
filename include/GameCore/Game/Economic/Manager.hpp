#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Game/Components.hpp"

#include <array>
#include <map>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace Simulation::Monopolies { struct Archive; }
namespace Simulation { struct ProjectProduction; struct ProductionDiagnostics; }
namespace GameCore::City { struct Instance; }
namespace GameCore::Map::Improvement { struct Builder; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace Simulation::CityTransfer { struct World; }
namespace GameCore::Player { struct Instance; }
namespace GameCore::Unit { struct Instance; }
namespace GameCore::Definition { struct Technology; }
namespace GameCore::Trade { struct Manager; }

namespace Simulation::Monopolies {

using Int = std::int32_t;
using Hash = std::uint32_t;

struct Parameters {
    // Fallbacks passed to the global parameter loader.
    Int required = 60, medium = 75, maximum = 100;
    Int base_gold = 5, medium_gold = 10, maximum_gold = 25, foreign_trade_gold = 5;
};

}

namespace GameCore::Game::Economic {

struct ResourceMonopolySummary {
    Simulation::Monopolies::Int player, count;
    ResourceMonopolySummary();

public:
    // XP2 declaration 0x264d060
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct PlayerIndustry {
    Simulation::Monopolies::Int player, resource;
    bool deactivated = false;
    PlayerIndustry();
    PlayerIndustry(Simulation::Monopolies::Int owner, Simulation::Monopolies::Int type, bool inactive = false)
        : player(owner), resource(type), deactivated(inactive) {}

public:
    // XP2 declaration 0x264d0c0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct PlayerCorporation : PlayerIndustry {
    Simulation::PlotCoord location = Simulation::PlotCoord::Default();
    std::string name{};
    using PlayerIndustry::PlayerIndustry;
    PlayerCorporation();
    PlayerCorporation(const PlayerCorporation&);
    PlayerCorporation& operator=(const PlayerCorporation&) = default;

public:
    // XP2 declaration 0x264cc80
    void Destruct();
    // XP2 declaration 0x264d140
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2651ea0
    static void Construct(GameCore::Game::Economic::PlayerCorporation &&);
    // XP2 declaration 0x2652010
    GameCore::Game::Economic::PlayerCorporation & Assign(GameCore::Game::Economic::PlayerCorporation &&);
    // XP2 declaration 0x2654610
    GameCore::Game::Economic::PlayerCorporation & Assign(const GameCore::Game::Economic::PlayerCorporation &);
};

} // namespace GameCore::Game::Economic

namespace Simulation::Monopolies {

[[nodiscard]] bool IsResourceExtractableAt(const GameCore::Map::Improvement::Builder&, Int player, const GameCore::Map::IInstance::Plot*);
[[nodiscard]] bool HasRouteTo(const GameCore::Trade::Manager&, Int player, Int other);

enum class Signal {
    constructed, pillaged, repaired, destroyed, destroyed_by_unit,
    technology_researched, city_transferred, tile_resource_visibility_changed
};

}

namespace GameCore::Game::Economic {

struct Manager final : Simulation::Components::Component {
    Manager();
    ~Manager() override;
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    std::uint64_t archive_id;
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, Simulation::Components::Factory);
    static std::unique_ptr<Manager> CreateComponent();
    // The builder and city transfer managers must share the same founding world.
    GameCore::Map::Improvement::Builder* world = nullptr;
    Simulation::CityTransfer::World* cities = nullptr;
    const GameCore::Trade::Manager* trade = nullptr;
    Simulation::Monopolies::Parameters parameters{};
    std::function<bool(Simulation::Monopolies::Hash)> capability{};
    std::function<Simulation::Monopolies::Int(Simulation::Monopolies::Int, Simulation::Monopolies::Hash)> allowance{};
    // Synchronous. A loss without a successor also uses the gained signal in XP2.
    std::function<void(Simulation::Monopolies::Int, Simulation::Monopolies::Int)> gained{}, lost{};

    // Populated from the map's cached counts during restoration.
    std::vector<Simulation::Monopolies::Int> map_resources{};
    std::vector<PlayerIndustry> industries{};
    std::vector<PlayerCorporation> corporations{};
    std::function<void(Simulation::Monopolies::Hash event, Simulation::PlotCoord, Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource, Simulation::Monopolies::Int count)> corporation_report{};
    std::function<void(Simulation::Monopolies::Hash event, Simulation::PlotCoord, Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource)> rename_report{};
    std::function<void(Simulation::Monopolies::Hash notice, Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource, Simulation::PlotCoord)> business_notice{};

    using Release = std::function<void()>;
    std::function<Release(Simulation::Monopolies::Signal, Manager&)> subscribe{};
    // GreatWork_ImprovementType resource hashes keyed by Great Work collection index.
    std::map<Simulation::Monopolies::Int, Simulation::Monopolies::Hash> product_resources{};
    Simulation::Monopolies::Int corporation_improvement = -1;
    std::function<void(GameCore::City::Instance&, Simulation::Monopolies::Int type)> work_added{};
    std::function<void(Simulation::Monopolies::Hash event, Simulation::Monopolies::Int player, const GameCore::City::Instance&, Simulation::Monopolies::Int building, Simulation::Monopolies::Int work)> report{};
    std::function<void(Simulation::Monopolies::Hash notice, const GameCore::City::Instance&, Simulation::Monopolies::Int building, Simulation::Monopolies::Int type)> notify{};

    void Initialize() override;
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void Uninitialize() override;
    bool InitializeVisualState(Simulation::Monopolies::Int sequence);
    bool RestoreVisualState(Simulation::Monopolies::Int sequence);
    void GetPlayerIndustries(std::vector<PlayerIndustry>&) const;
    void GetPlayerCorporations(std::vector<PlayerCorporation>&) const;
    [[nodiscard]] bool CityHasImprovementType(const GameCore::City::Instance*, Simulation::Monopolies::Int type) const;
    static bool IndustryTechMatches(const GameCore::Definition::Technology&, Simulation::Monopolies::Hash);
    static bool CorporationTechMatches(const GameCore::Definition::Technology&, Simulation::Monopolies::Hash);
    void BindBusinessRules(Simulation::Monopolies::Int industry_required, Simulation::Monopolies::Int corporation_required);
    [[nodiscard]] std::string GetCorporationName(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const;
    void SetCorporationName(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource, std::string name);
    [[nodiscard]] bool CityHasResourceCorporation(const GameCore::City::Instance*, Simulation::Monopolies::Int resource,
                                                  bool final_check, Simulation::ProductionDiagnostics*) const;
    [[nodiscard]] bool CanCreateNewProduct(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const;
    [[nodiscard]] bool HasAvailableBuildingForProduct(Simulation::Monopolies::Int player) const;
    bool GrantRandomProduct(Simulation::Monopolies::Int player, GameCore::City::Instance*, Simulation::Monopolies::Int resource);
    void BindProducts(GameCore::City::Instance&, Simulation::ProjectProduction&) const;
    void Reset();
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] bool IsAllowedToUse(Simulation::Monopolies::Int player) const;
    void RecalculateValues();
    void CalculatePlayerControlledResources();
    void CalculateResourceMonopolies();
    void OnResourceVisibilityChanged(const GameCore::Player::Instance*, Simulation::Monopolies::Int resource);
    [[nodiscard]] Simulation::Monopolies::Int GetNumControlledResources(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const;
    [[nodiscard]] Simulation::Monopolies::Int GetNumResourceType(Simulation::Monopolies::Int resource) const;
    [[nodiscard]] bool HasResourceMonopoly(Simulation::Monopolies::Int player) const;
    [[nodiscard]] bool HasResourceMonopolyOf(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const;
    [[nodiscard]] bool IsResourceMonopoly(Simulation::Monopolies::Int resource) const;
    [[nodiscard]] Simulation::Monopolies::Int GetResourceMonopolyPlayer(Simulation::Monopolies::Int resource) const;
    void GetMapResources(std::vector<Simulation::Monopolies::Int>& result) const;
    void GetResourceMonopolies(std::vector<ResourceMonopolySummary>& result) const;
    void GetPlayerControlledResources(std::vector<std::vector<Simulation::Monopolies::Int>>& result) const;

    void OnImprovementConstructed(const GameCore::Map::IInstance::Plot*, const GameCore::ImprovementInitializationParameters&);
    void OnTechResearched(const GameCore::Player::Instance*, Simulation::Monopolies::Int tech);
    void OnImprovementPillaged(const GameCore::Map::IInstance::Plot*, Simulation::Monopolies::Int type);
    void OnImprovementRepaired(const GameCore::Map::IInstance::Plot*, Simulation::Monopolies::Int type);
    void OnImprovementDestroyed(const GameCore::Map::IInstance::Plot*, Simulation::Monopolies::Int previous_owner, Simulation::Monopolies::Int type, bool pillaged);
    void OnImprovementDestroyedByUnit(Simulation::Monopolies::Int type, const GameCore::Unit::Instance*);
    void OnPlotAnnexed(Simulation::Monopolies::Int player, const GameCore::Map::IInstance::Plot*);
    void OnCityTransferred(const GameCore::City::Instance*, Simulation::Monopolies::Int player);
    void EstablishIndustry(Simulation::Monopolies::Int player, Simulation::PlotCoord location);
    void FoundCorporation(Simulation::Monopolies::Int player, Simulation::PlotCoord location);
    void DeactivateIndustry(Simulation::Monopolies::Int player, Simulation::PlotCoord location);
    void DeactivateCorporation(Simulation::Monopolies::Int player, Simulation::PlotCoord location);
    void ReactivateIndustry(Simulation::Monopolies::Int player, Simulation::PlotCoord location);
    void ReactivateCorporation(Simulation::Monopolies::Int player, Simulation::PlotCoord location);
    void RemoveIndustry(Simulation::Monopolies::Int player, Simulation::PlotCoord location);
    void RemoveCorporation(Simulation::Monopolies::Int player, Simulation::PlotCoord location);
    [[nodiscard]] bool HasIndustry(Simulation::Monopolies::Int player) const;
    [[nodiscard]] bool HasIndustryOf(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const;
    [[nodiscard]] bool HasCorporation(Simulation::Monopolies::Int player) const;
    [[nodiscard]] bool HasCorporationOf(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const;
    [[nodiscard]] Simulation::Monopolies::Int GetCorporationPlayer(Simulation::Monopolies::Int resource) const;
    [[nodiscard]] Simulation::Monopolies::Int GetNumIndustries(Simulation::Monopolies::Int player, bool) const;
    [[nodiscard]] Simulation::Monopolies::Int GetNumCorporations(Simulation::Monopolies::Int player, bool) const;
    [[nodiscard]] Simulation::Monopolies::Int GetGoldFromMonopolies(Simulation::Monopolies::Int player) const;
    [[nodiscard]] Simulation::Monopolies::Int GetTourismFromMonopolies(Simulation::Monopolies::Int player) const;

private:
    friend Simulation::Monopolies::Archive;
    std::array<Release, 8> subscriptions_{};
    [[nodiscard]] std::vector<Simulation::Monopolies::Int> products(Simulation::Monopolies::Int resource) const;
    std::vector<ResourceMonopolySummary> summaries_{};
    std::vector<std::vector<Simulation::Monopolies::Int>> controlled_{};

public:
    // XP2 declaration 0x2646990
    void Destruct();
    // XP2 declaration 0x26471e0
    void HandleLogging(String::Basic sEventType, GameCore::ResourceTypes eResource, int iAmount, GameCore::PlayerTypes ePlayer);
};

} // namespace GameCore::Game::Economic

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433bc0
struct CityGrantRandomResourceProduct final : Simulation::Modifiers::ObjectEffectAdapter {
    explicit CityGrantRandomResourceProduct(GameCore::Game::Economic::Manager& manager) : manager(manager) {}
    GameCore::Game::Economic::Manager& manager;
    Simulation::Monopolies::Int resource = -1;
    static std::string_view GetTypeName();
    [[nodiscard]] Simulation::Monopolies::Int GetDefinitionIndex(const GameEffects::ArgumentProcessor&, std::string_view, Simulation::Monopolies::Int fallback) const;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Apply(GameCore::City::Instance*);
    bool Remove(const Simulation::Modifiers::Object&) override;
    bool SupportsRemove() const override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24d2510
    static void Construct();
};

} // namespace GameEffects::Effects
