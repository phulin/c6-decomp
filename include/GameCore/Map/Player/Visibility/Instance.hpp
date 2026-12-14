#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <vector>

namespace GameCore::Player { struct Diplomacy; }
namespace GameCore::Game { struct DiplomaticRelations; }
namespace GameCore::Map::Improvement { struct Builder; }
namespace GameCore::Map::Resource { struct Builder; }

namespace Simulation::Visibility {

using Id = std::int32_t;
using Index = std::uint32_t;
using Count = std::int16_t;
enum Group : Index { own, combined };
enum class State : Id { unknown, revealed, visible };
inline constexpr Index sight = 0x11351026;
inline constexpr GameCore::Player::ComponentID no_source{-1, 0, UINT32_MAX};

struct PlayerCount {
    Id player;
    Index count;
};

}

namespace GameCore::Map::Player::Visibility { struct Manager; }

namespace Simulation::Visibility {
struct Discovery;

}

namespace GameCore::Map::Player::Visibility {

struct Instance {
    struct Layer {
        Simulation::Visibility::Index id, index;
        Simulation::Visibility::Index size = 0, width = 0;
        std::unique_ptr<Simulation::Visibility::Count[]> counts;

        Layer();
        ~Layer();

        Layer(Simulation::Visibility::Index id, Simulation::Visibility::Index index);
        Layer(const Layer&) = delete;
        Layer& operator=(const Layer&) = delete;
        Layer(Layer&&) noexcept;
        Layer& operator=(Layer&&) noexcept = delete;
        void MoveCopy(Layer&&) noexcept;
        void Destroy();
        void Initialize(Simulation::Visibility::Index size, Simulation::Visibility::Index row_width);
        bool IsInitialized() const;
        void Clear(Simulation::Visibility::Count value);
        Simulation::Visibility::Index GetIndex() const;
        Simulation::Visibility::Index GetSize() const;
        Simulation::Visibility::Count GetCount(Simulation::Visibility::Index plot) const;
        Simulation::Visibility::Count* GetEntry(Simulation::Visibility::Index plot);
        void SetCount(Simulation::Visibility::Index plot, Simulation::Visibility::Id value);
        Simulation::Visibility::Count ChangeCount(Simulation::Visibility::Index plot, Simulation::Visibility::Id delta);

    public:
        // XP2 declaration 0x2bba5f0
        bool ReadCountData(Serialization::IStream & loadFrom);
        // XP2 declaration 0x2bba830
        // DWARF: AutoVariableString toString() const;
        AutoVariableString toString() const;
        // XP2 declaration 0x2bba970
        bool Write(Serialization::OStream & writeTo) const;
        // XP2 declaration 0x2bba9e0
        bool Read(Serialization::IStream & loadFrom);
        // XP2 declaration 0x2bbab20
        bool WriteCountData(Serialization::OStream & writeTo) const;
    };

    static_assert(sizeof(Layer) == 24);
    using LayerArray = std::vector<Layer>;

    Instance();
    ~Instance();
    void Uninitialize();
    Manager& GetParent() const;
    void OnLayerDesync(FAutoVariableBase*);
    const LayerArray& GetGroupLayerArray(Simulation::Visibility::Group) const;
    void Validate(const GameCore::Map::Improvement::Builder&);
    LayerArray& EditGroupLayerArray(Simulation::Visibility::Group);
    bool Initialize(Manager* manager, Simulation::Visibility::Id player, Simulation::Visibility::Index width, Simulation::Visibility::Index height, bool wrap_x, bool wrap_y);
    void Destroy();
    Simulation::Visibility::Id GetPlayerID() const;
    void InitializeVisibilityLayer();
    Layer& AddLayer(Simulation::Visibility::Group group, Simulation::Visibility::Index id);
    Layer& EditLayer(Simulation::Visibility::Group group, Simulation::Visibility::Index id);
    Layer* FindLayer(Simulation::Visibility::Group group, Simulation::Visibility::Index id);
    const Layer* FindLayer(Simulation::Visibility::Group group, Simulation::Visibility::Index id) const;
    const Layer* GetLayerIndex(Simulation::Visibility::Group group, Simulation::Visibility::Index index) const;
    Simulation::Visibility::Index GetLayerIDIndex(Simulation::Visibility::Index id) const;
    Simulation::Visibility::Index GetLayerCount() const;
    Simulation::Visibility::Index GetLayerIndexID(Simulation::Visibility::Index index) const;
    Layer* EditLayerIndex(Simulation::Visibility::Group group, Simulation::Visibility::Index index);
    Simulation::Visibility::Count* EditLayerIndexEntry(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Index index);
    Simulation::Visibility::Count* EditLayerEntry(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Index id);

    Simulation::Visibility::Count GetGroupVisibilityCount(Simulation::Visibility::Group group, Simulation::Visibility::Index plot) const;
    void SetGroupVisibilityCount(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Id value);
    Simulation::Visibility::Count ChangeGroupVisibilityCount(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Id delta);
    Simulation::Visibility::Count ChangeGroupVisibilityCount(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Id delta, Simulation::Visibility::Index layer);
    Simulation::Visibility::Count GetVisibilityCount(Simulation::Visibility::Index plot) const;
    Simulation::Visibility::Count GetVisibilityCount(Simulation::PlotCoord coord) const;
    Simulation::Visibility::Count GetVisibilityCount(Simulation::Visibility::Index plot, Simulation::Visibility::Index layer) const;
    bool IsGroupLayerIndexVisible(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Index index) const;
    bool IsGroupLayerVisible(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, Simulation::Visibility::Index layer) const;
    bool IsLayerVisible(Simulation::Visibility::Index plot, Simulation::Visibility::Index layer) const;
    bool IsLayerVisible(Simulation::PlotCoord coord, Simulation::Visibility::Index layer) const;
    bool IsLayerVisible(Simulation::Visibility::Id x, Simulation::Visibility::Id y, Simulation::Visibility::Index layer) const;

    bool IsValid(Simulation::Visibility::Index plot) const;
    bool IsValid(Simulation::PlotCoord coord) const;
    bool IsValid(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const;
    const std::vector<std::uint8_t>& GetGroupRevealedStateArray(Simulation::Visibility::Group group) const;
    bool IsRevealedToGroup(Simulation::Visibility::Group group, Simulation::Visibility::Index plot) const;
    void SetGroupRevealed(Simulation::Visibility::Group group, Simulation::Visibility::Index plot, bool value);
    Simulation::Visibility::Index GetNumRevealedHexes();
    bool IsRevealed(Simulation::Visibility::Index plot) const;
    bool IsRevealed(Simulation::PlotCoord coord) const;
    bool IsRevealed(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const;
    bool IsVisible(Simulation::Visibility::Index plot) const;
    bool IsVisible(Simulation::PlotCoord coord) const;
    bool IsVisible(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const;
    bool IsVisible(const Simulation::TurnUnit* unit) const;
    Simulation::Visibility::State GetRevealedState(Simulation::Visibility::Index plot) const;
    Simulation::Visibility::State GetRevealedState(Simulation::PlotCoord coord) const;
    Simulation::Visibility::State GetRevealedState(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const;
    Simulation::Visibility::State GetRevealedState(const Simulation::TurnUnit* unit) const;
    Simulation::Visibility::Id GetAdjacentRevealedCount(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const;
    Simulation::Visibility::Id GetAdjacentNonRevealedCount(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const;
    Simulation::Visibility::Id GetAdjacentNonRevealedCount(Simulation::PlotCoord coord) const;

    const std::vector<Simulation::Visibility::PlayerCount>& GetOutgoingVisibility() const;
    const std::vector<Simulation::Visibility::PlayerCount>& GetOutgoingVisibilityBlockers() const;
    bool AddOutgoingVisibility(Simulation::Visibility::Id player);
    bool RemoveOutgoingVisibility(Simulation::Visibility::Id player);
    bool HasOutgoingVisibilityTo(Simulation::Visibility::Id player) const;
    bool AddOutgoingVisibilityBlocker(Simulation::Visibility::Id player);
    bool RemoveOutgoingVisibilityBlocker(Simulation::Visibility::Id player);
    bool HasOutgoingVisibilityBlocker(Simulation::Visibility::Id player) const;

private:
    FAutoArchiveClassContainer<Instance> archive_;
    Manager* parent_ = nullptr;
    Simulation::Visibility::Id player_ = -1;
    Simulation::Visibility::Index width_ = 0, height_ = 0, size_ = 0;
    bool wrap_x_ = false, wrap_y_ = false, initialized_ = false;
    std::array<Layer*, 2> sight_layers_{};
    std::vector<std::uint8_t> revealed_;
    Simulation::Visibility::Index revealed_count_ = 0;
    bool dirty_ = false;
    std::array<LayerArray, 2> layers_;
    std::vector<Simulation::Visibility::PlayerCount> blockers_, outgoing_;

public:
    // XP2 declaration 0x2bba740
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Player::Visibility

namespace Simulation::Visibility {

// The host runs these gameplay callees synchronously. Keep the outgoing list
// stable during a traversal. A missing unit definition returns nullopt.
struct Report {
    Index event;
    Id player;
    PlotCoord location;
    State state;
    Id origin, range;
    GameCore::Player::ComponentID source;
    GameCore::Player::ComponentID target{};
    Id type = -1; // Feature or building definition.
};

struct Effects {
    std::function<std::optional<bool>(const TurnUnit&)> team_visibility;
    std::function<void(const GameCore::Map::IInstance::Plot*, Id)> update_revealed_at;
    std::function<void(Id, Id, State, Index, bool, Id, Id, GameCore::Player::ComponentID)> propagate;
    std::function<void(Id, Id, Id, bool, State, GameCore::Player::ComponentID)> view_plot_contents;
    std::function<void(Index event, bool begin)> report_block;
    std::function<void(const Report&)> report{};
    std::function<void(GameCore::Player::ComponentID)> complete_movement{};
};

}

namespace GameCore::Map::Player::Visibility {

struct Manager {
    using PlayerVisibilityPtr = std::unique_ptr<Instance>;
    using PlayerVisibilityInstanceVector = std::vector<PlayerVisibilityPtr>;

    explicit Manager(Simulation::Initialization::Initializer& game);
    ~Manager();
    static Manager& GetInstance();
    void Validate();
    const Instance& GetNoVisibilityInstance() const;
    Instance& EditNoVisibilityInstance();
    const Instance& GetAllVisibilityInstance() const;
    Instance& EditAllVisibilityInstance();
    bool IsValid(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const;
    bool IsValid(Simulation::PlotCoord coord) const;
    bool IsValid(Simulation::Visibility::Index plot) const;
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    Simulation::Visibility::Effects effects{};
    Simulation::Visibility::Discovery* discovery = nullptr;
    GameCore::Map::Resource::Builder* resources = nullptr;
    void ViewPlotContents(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id origin, bool first, Simulation::Visibility::State, GameCore::Player::ComponentID);

    void Initialize(Simulation::Visibility::Index width, Simulation::Visibility::Index height, bool wrap_x, bool wrap_y);
    void Destroy();
    void InitializePlayer(Simulation::Visibility::Id player);
    bool InitializeIndex(Simulation::Visibility::Id index, Simulation::Visibility::Id player);
    const Instance& GetVisibilityByIndex(Simulation::Visibility::Index index) const;
    Instance& EditVisibilityByIndex(Simulation::Visibility::Index index);
    void InitializeCachedValues();
    Simulation::Visibility::Index GetPlayerCount() const;
    bool IsValid(Simulation::Visibility::Id player) const;
    const Instance& GetVisibility(Simulation::Visibility::Id player) const;
    Instance& EditVisibility(Simulation::Visibility::Id player);
    Simulation::Visibility::Index GetHiddenVisibilityLayerID(Simulation::Visibility::Id type) const;
    const std::vector<Simulation::Visibility::PlayerCount>& GetOutgoingVisibility(Simulation::Visibility::Id player) const;
    const std::vector<Simulation::Visibility::PlayerCount>& GetOutgoingVisibilityBlockers(Simulation::Visibility::Id player) const;
    // All four native mutators return false even when they change sight.
    bool AddOutgoingVisibility(Simulation::Visibility::Id source, Simulation::Visibility::Id recipient);
    bool RemoveOutgoingVisibility(Simulation::Visibility::Id source, Simulation::Visibility::Id recipient);
    bool AddOutgoingVisibilityBlocker(Simulation::Visibility::Id source, Simulation::Visibility::Id recipient);
    bool RemoveOutgoingVisibilityBlocker(Simulation::Visibility::Id source, Simulation::Visibility::Id recipient);
    void RecalculateOutgoingVisibility();
    Simulation::Visibility::Index GetLayerCount() const;
    Simulation::Visibility::Index GetLayerIndexID(Simulation::Visibility::Index index) const;
    Simulation::Visibility::Id GetRevealedImprovementType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot) const;
    bool SetRevealedImprovementType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id value);
    Simulation::Visibility::Id GetRevealedResourceType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot) const;
    bool SetRevealedResourceType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id value);
    Simulation::Visibility::Id GetRevealedRouteType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot) const;
    bool SetRevealedRouteType(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id value);
    bool SetGroupRevealed(Simulation::Visibility::Group group, Simulation::Visibility::Id player, Simulation::Visibility::Id plot, bool value);
    bool ChangeGroupHiddenVisibilityCount(Simulation::Visibility::Group group, Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id type, Simulation::Visibility::Id delta);
    bool AreVisibilityUpdateMessagesDisabled() const;
    void PropagateVisibilityChanges(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::State state, Simulation::Visibility::Index mask, bool first,
                                    Simulation::Visibility::Id origin, Simulation::Visibility::Id range, GameCore::Player::ComponentID source);
    void RefreshVisibility(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::State state, Simulation::Visibility::Index mask);
    Simulation::Visibility::State ChangeVisibilityCount(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id delta, Simulation::Visibility::Id hidden = -1, bool unused = false,
                                bool all_hidden = false, Simulation::Visibility::Id origin = -1, Simulation::Visibility::Id range = 1,
                                GameCore::Player::ComponentID source = Simulation::Visibility::no_source);
    void ChangeRadiusVisibilityCount(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::Id radius, Simulation::Visibility::Id delta);
    void ChangeRadiusPlot(Simulation::Visibility::Id player, Simulation::Visibility::Id delta, const GameCore::Map::IInstance::Plot* plot);
    void RevealAllPlots(Simulation::Visibility::Id player);
    bool IsVisibleToAnyHuman(Simulation::Visibility::Id plot) const;
    bool IsVisibleToAnyHuman(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const;
    bool IsVisibleToAnyHuman(Simulation::PlotCoord coord) const;
    bool IsVisibleToPlayerOfCivLevel(Simulation::Visibility::Id plot, Simulation::Visibility::Index level) const;
    bool IsVisibleToNonOwner(const Simulation::TurnUnit* unit) const;
    bool IsVisibleToAnyPlayer(Simulation::Visibility::Id plot) const;
    bool IsVisibleToAnyPlayer(Simulation::Visibility::Id x, Simulation::Visibility::Id y) const;

private:
    friend struct Instance;
    Simulation::Initialization::Initializer& game_;
    Simulation::Visibility::Index width_ = 0, height_ = 0, player_count_ = 0;
    bool wrap_x_ = false, wrap_y_ = false, initialized_ = false;
    bool mapping_bound_ = false;
    std::array<Simulation::Visibility::Index, 1> hidden_layers_{};
    std::array<Simulation::Visibility::Index, 3> content_indices_{UINT32_MAX, UINT32_MAX, UINT32_MAX};
    PlayerVisibilityInstanceVector players_;
    PlayerVisibilityPtr none_, all_;
    friend class GameCore::Cache::Map::Player::Visibility::Manager;
    Simulation::Visibility::Index slot(Simulation::Visibility::Id player) const;
    enum class Change { grant, blocker };
    void install_sight(Instance& from, Instance& to, Change change);
    void withdraw_sight(Instance& from, Instance& to, Change change);
    void propagate_shared(Simulation::Visibility::Id player, Simulation::Visibility::Id plot, Simulation::Visibility::State state, Simulation::Visibility::Index mask, bool first);

public:
    // XP2 declaration 0x2bc1430
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Player::Visibility

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24366b0 0x24366e0
struct AllianceGrantSharedVis {
    GameCore::Map::Player::Visibility::Manager& manager;
    Simulation::Requirements::Object owner{};

    bool Initialize(const Simulation::Requirements::Object& modifier_owner);
    bool Apply(Simulation::Visibility::Id first, Simulation::Visibility::Id second, const GameCore::Game::DiplomaticRelations&);
    bool Remove(Simulation::Visibility::Id first, Simulation::Visibility::Id second, const GameCore::Game::DiplomaticRelations&);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2597910
    static void Construct();
};

// Linux XP2 RVA 0x2435f70
struct AdjustPlayerAllAlliancesProvideSharedVis {
    bool share = false;

    bool Initialize(std::optional<bool> share_vis);
    bool Apply(GameCore::Player::Diplomacy& player);
    bool Remove(GameCore::Player::Diplomacy& player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2585ab0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Visibility {

struct Builder {
    GameCore::Map::Player::Visibility::Manager& manager;
    void SetRevealed(Id player, Id plot, bool value);
    Id ChangeVisibilityCount(Id player, Id plot, Id delta);
};

} // namespace Simulation::Visibility
