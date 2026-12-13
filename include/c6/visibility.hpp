#pragma once

#include "c6/blocking.hpp"
#include "c6/initialization.hpp"
#include "c6/requirements.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <vector>

namespace c6::diplomacy { struct PlayerDiplomacy; struct DiplomaticRelations; }

namespace c6::resource_reveal { struct Builder; }

namespace c6::visibility {

using Id = std::int32_t;
using Index = std::uint32_t;
using Count = std::int16_t;
enum Group : Index { own, combined };
enum class State : Id { unknown, revealed, visible };
inline constexpr Index sight = 0x11351026;
inline constexpr NotificationTarget no_source{-1, 0, UINT32_MAX};

struct PlayerCount {
    Id player;
    Index count;
};

struct Manager;
struct Discovery;

struct Instance {
    struct Layer {
        Index id, index;
        Index width = 0;
        std::vector<Count> counts{};

        Layer(Index id, Index index);
        Layer(const Layer&) = default;
        Layer& operator=(const Layer&) = default;
        Layer(Layer&&) noexcept;
        Layer& operator=(Layer&&) noexcept = default;
        void MoveCopy(Layer&&) noexcept;
        void Destroy();
        void Initialize(Index size, Index row_width);
        bool IsInitialized() const;
        void Clear(Count value);
        Index GetIndex() const;
        Index GetSize() const;
        Count GetCount(Index plot) const;
        Count* GetEntry(Index plot);
        void SetCount(Index plot, Id value);
        Count ChangeCount(Index plot, Id delta);

#if 0 // XP2 scaffold
// GameCore::Map::Player::Visibility::Instance::Layer
public:
    // XP2 declaration 0x2bbfb90
    Layer();
    // XP2 declaration 0x2bbaa40
    ~Layer();
    // No separate body
    GameCore::Map::Player::Visibility::Instance::Layer & operator=(GameCore::Map::Player::Visibility::Instance::Layer &&);
    // No separate body
    c6::visibility::Instance::Layer::EntryType GetCount(const GameCore::PlotCoord &) const;
    // XP2 declaration 0x2bba9e0
    bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bba5f0
    bool ReadCountData(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bba970
    bool Write(Serialization::OStream & writeTo) const;
    // XP2 declaration 0x2bba830
    AutoVariableString toString() const;
private:
    // No separate body
    Layer(const GameCore::Map::Player::Visibility::Instance::Layer &);
    // No separate body
    GameCore::Map::Player::Visibility::Instance::Layer & operator=(const GameCore::Map::Player::Visibility::Instance::Layer &);
    // XP2 declaration 0x2bbab20
    bool WriteCountData(Serialization::OStream & writeTo) const;
    // No separate body
    const c6::visibility::Instance::Layer::EntryType * GetEntry(uint) const;
#endif // XP2 scaffold
    };

    bool Initialize(Manager* manager, Id player, Index width, Index height, bool wrap_x, bool wrap_y);
    void Destroy();
    Id GetPlayerID() const;
    void InitializeVisibilityLayer();
    Layer& AddLayer(Group group, Index id);
    Layer& EditLayer(Group group, Index id);
    Layer* FindLayer(Group group, Index id);
    const Layer* FindLayer(Group group, Index id) const;
    const Layer* GetLayerIndex(Group group, Index index) const;
    Index GetLayerIDIndex(Index id) const;
    Index GetLayerCount() const;
    Index GetLayerIndexID(Index index) const;
    Layer* EditLayerIndex(Group group, Index index);
    Count* EditLayerIndexEntry(Group group, Index plot, Index index);
    Count* EditLayerEntry(Group group, Index plot, Index id);

    Count GetGroupVisibilityCount(Group group, Index plot) const;
    void SetGroupVisibilityCount(Group group, Index plot, Id value);
    Count ChangeGroupVisibilityCount(Group group, Index plot, Id delta);
    Count ChangeGroupVisibilityCount(Group group, Index plot, Id delta, Index layer);
    Count GetVisibilityCount(Index plot) const;
    Count GetVisibilityCount(PlotCoord coord) const;
    Count GetVisibilityCount(Index plot, Index layer) const;
    bool IsGroupLayerVisible(Group group, Index plot, Index layer) const;
    bool IsLayerVisible(Index plot, Index layer) const;
    bool IsLayerVisible(PlotCoord coord, Index layer) const;
    bool IsLayerVisible(Id x, Id y, Index layer) const;

    bool IsValid(Index plot) const;
    bool IsValid(PlotCoord coord) const;
    bool IsValid(Id x, Id y) const;
    const std::vector<std::uint8_t>& GetGroupRevealedStateArray(Group group) const;
    bool IsRevealedToGroup(Group group, Index plot) const;
    void SetGroupRevealed(Group group, Index plot, bool value);
    Index GetNumRevealedHexes();
    bool IsRevealed(Index plot) const;
    bool IsRevealed(PlotCoord coord) const;
    bool IsRevealed(Id x, Id y) const;
    bool IsVisible(Index plot) const;
    bool IsVisible(PlotCoord coord) const;
    bool IsVisible(Id x, Id y) const;
    bool IsVisible(const TurnUnit* unit) const;
    State GetRevealedState(Index plot) const;
    State GetRevealedState(PlotCoord coord) const;
    State GetRevealedState(Id x, Id y) const;
    State GetRevealedState(const TurnUnit* unit) const;
    Id GetAdjacentRevealedCount(Id x, Id y) const;
    Id GetAdjacentNonRevealedCount(Id x, Id y) const;
    Id GetAdjacentNonRevealedCount(PlotCoord coord) const;

    const std::vector<PlayerCount>& GetOutgoingVisibility() const;
    const std::vector<PlayerCount>& GetOutgoingVisibilityBlockers() const;
    bool AddOutgoingVisibility(Id player);
    bool RemoveOutgoingVisibility(Id player);
    bool HasOutgoingVisibilityTo(Id player) const;
    bool AddOutgoingVisibilityBlocker(Id player);
    bool RemoveOutgoingVisibilityBlocker(Id player);
    bool HasOutgoingVisibilityBlocker(Id player) const;

private:
    Manager* parent_ = nullptr;
    Id player_ = -1;
    Index width_ = 0, height_ = 0, size_ = 0;
    bool wrap_x_ = false, wrap_y_ = false, initialized_ = false;
    std::array<std::vector<Layer>, 2> layers_;
    std::array<Index, 2> sight_index_{};
    std::vector<std::uint8_t> revealed_;
    Index revealed_count_ = 0;
    bool dirty_ = false;
    std::vector<PlayerCount> outgoing_, blockers_;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Player::Visibility::Instance
public:
    // XP2 declaration 0x2bbab70  stock constructor
    Instance();
    // XP2 declaration 0x2bbb130
    ~Instance();
    // XP2 declaration 0x2bbb6d0
    void Uninitialize();
    // No separate body
    bool IsInitialized() const;
    // XP2 declaration 0x2bba4c0
    void Validate();
    // XP2 declaration 0x28e04c0
    GameCore::Map::Player::Visibility::Manager & GetParent() const;
    // No separate body
    uint GetAdjacentRevealedCount(const GameCore::PlotCoord &) const;
    // No separate body
    bool IsRevealedToGroup(GameCore::Map::Player::Visibility::VisibilityGroup, const GameCore::PlotCoord &) const;
    // No separate body
    bool IsRevealedToGroup(GameCore::Map::Player::Visibility::VisibilityGroup, int, int) const;
    // No separate body
    c6::visibility::Instance::Layer::EntryType GetVisibilityCount(const GameCore::PlotCoord &, uint) const;
    // No separate body
    bool IsLayerIndexVisible(uint, uint) const;
    // No separate body
    bool IsLayerIndexVisible(const GameCore::PlotCoord &, uint) const;
    // No separate body
    bool IsLayerIndexVisible(int, int, uint) const;
    // No separate body
    c6::visibility::Instance::Layer::EntryType GetGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup, const GameCore::PlotCoord &) const;
    // No separate body
    c6::visibility::Instance::Layer::EntryType GetGroupLayerVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup, uint, uint) const;
    // No separate body
    c6::visibility::Instance::Layer::EntryType GetGroupLayerVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup, const GameCore::PlotCoord &, uint) const;
    // XP2 declaration 0x2bbb890
    bool IsGroupLayerIndexVisible(GameCore::Map::Player::Visibility::VisibilityGroup eGroup, uint uiPlotIndex, uint uiLayerIndex) const;
    // XP2 declaration 0x2bba740
    AutoVariableString toString() const;
protected:
    // No separate body
    void SetGroupRevealed(GameCore::Map::Player::Visibility::VisibilityGroup, const GameCore::PlotCoord &, bool);
    // No separate body
    GameCore::Map::Player::Visibility::RevealedStateArray & EditGroupRevealedStateArray(GameCore::Map::Player::Visibility::VisibilityGroup);
    // No separate body
    void SetGroupVisibilityCount(GameCore::Map::Player::Visibility::VisibilityGroup, uint, int, uint);
    // XP2 declaration 0x2bbb740  stock game-access
    c6::visibility::Instance::LayerArray & EditGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup);
    // XP2 declaration 0x2bbb760
    const c6::visibility::Instance::LayerArray & GetGroupLayerArray(GameCore::Map::Player::Visibility::VisibilityGroup eGroup) const;
    // No separate body
    const c6::visibility::Instance::Layer::EntryType * GetLayerEntry(GameCore::Map::Player::Visibility::VisibilityGroup, uint, uint) const;
    // No separate body
    const c6::visibility::Instance::Layer::EntryType * GetLayerIndexEntry(GameCore::Map::Player::Visibility::VisibilityGroup, uint, uint) const;
    // XP2 declaration 0x2bbb120
    void OnLayerDesync(FAutoVariableBase * desyncedVariableBase);
#endif // XP2 scaffold
};

// The host runs these gameplay callees synchronously. Keep the outgoing list
// stable during a traversal. A missing unit definition returns nullopt.
struct Report {
    Index event;
    Id player;
    PlotCoord location;
    State state;
    Id origin, range;
    NotificationTarget source;
    NotificationTarget target{};
    Id type = -1; // Feature or building definition.
};

struct Effects {
    std::function<std::optional<bool>(const TurnUnit&)> team_visibility;
    std::function<void(const Map::Plot*, Id)> update_revealed_at;
    std::function<void(Id, Id, State, Index, bool, Id, Id, NotificationTarget)> propagate;
    std::function<void(Id, Id, Id, bool, State, NotificationTarget)> view_plot_contents;
    std::function<void(Index event, bool begin)> report_block;
    std::function<void(const Report&)> report{};
    std::function<void(NotificationTarget)> complete_movement{};
};

struct Manager {
    explicit Manager(initialization::Initializer& game) : game_(game) {}
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    Effects effects{};
    Discovery* discovery = nullptr;
    resource_reveal::Builder* resources = nullptr;
    void ViewPlotContents(Id player, Id plot, Id origin, bool first, State, NotificationTarget);

    void Initialize(Index width, Index height, bool wrap_x, bool wrap_y);
    void Destroy();
    void InitializePlayer(Id player);
    void InitializeCachedValues();
    Index GetPlayerCount() const;
    bool IsValid(Id player) const;
    const Instance& GetVisibility(Id player) const;
    Instance& EditVisibility(Id player);
    Index GetHiddenVisibilityLayerID(Id type) const;
    const std::vector<PlayerCount>& GetOutgoingVisibility(Id player) const;
    const std::vector<PlayerCount>& GetOutgoingVisibilityBlockers(Id player) const;
    // All four native mutators return false even when they change sight.
    bool AddOutgoingVisibility(Id source, Id recipient);
    bool RemoveOutgoingVisibility(Id source, Id recipient);
    bool AddOutgoingVisibilityBlocker(Id source, Id recipient);
    bool RemoveOutgoingVisibilityBlocker(Id source, Id recipient);
    void RecalculateOutgoingVisibility();
    Index GetLayerCount() const;
    Index GetLayerIndexID(Index index) const;
    Id GetRevealedImprovementType(Id player, Id plot) const;
    bool SetRevealedImprovementType(Id player, Id plot, Id value);
    Id GetRevealedResourceType(Id player, Id plot) const;
    bool SetRevealedResourceType(Id player, Id plot, Id value);
    Id GetRevealedRouteType(Id player, Id plot) const;
    bool SetRevealedRouteType(Id player, Id plot, Id value);
    bool SetGroupRevealed(Group group, Id player, Id plot, bool value);
    bool ChangeGroupHiddenVisibilityCount(Group group, Id player, Id plot, Id type, Id delta);
    bool AreVisibilityUpdateMessagesDisabled() const;
    void PropagateVisibilityChanges(Id player, Id plot, State state, Index mask, bool first,
                                    Id origin, Id range, NotificationTarget source);
    void RefreshVisibility(Id player, Id plot, State state, Index mask);
    State ChangeVisibilityCount(Id player, Id plot, Id delta, Id hidden = -1, bool unused = false,
                                bool all_hidden = false, Id origin = -1, Id range = 1,
                                NotificationTarget source = no_source);
    void ChangeRadiusVisibilityCount(Id player, Id plot, Id radius, Id delta);
    void ChangeRadiusPlot(Id player, Id delta, const Map::Plot* plot);
    void RevealAllPlots(Id player);
    bool IsVisibleToAnyHuman(Id plot) const;
    bool IsVisibleToAnyHuman(Id x, Id y) const;
    bool IsVisibleToAnyHuman(PlotCoord coord) const;
    bool IsVisibleToPlayerOfCivLevel(Id plot, Index level) const;
    bool IsVisibleToNonOwner(const TurnUnit* unit) const;
    bool IsVisibleToAnyPlayer(Id plot) const;
    bool IsVisibleToAnyPlayer(Id x, Id y) const;

private:
    friend struct Instance;
    initialization::Initializer& game_;
    Index width_ = 0, height_ = 0, player_count_ = 0;
    bool wrap_x_ = false, wrap_y_ = false, initialized_ = false;
    bool mapping_bound_ = false;
    std::array<Index, 1> hidden_layers_{};
    std::array<Index, 3> content_indices_{};
    std::vector<std::unique_ptr<Instance>> players_;
    Instance none_, all_;
    Index slot(Id player) const;
    enum class Change { grant, blocker };
    void install_sight(Instance& from, Instance& to, Change change);
    void withdraw_sight(Instance& from, Instance& to, Change change);
    void propagate_shared(Id player, Id plot, State state, Index mask, bool first);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Player::Visibility::Manager
public:
    // XP2 declaration 0x2bc14d0
    Manager();
    // XP2 declaration 0x2bc1510
    ~Manager();
    // No separate body
    bool IsInitialized() const;
    // XP2 declaration 0x2bc0fd0
    const GameCore::Map::Player::Visibility::Instance & GetVisibilityByIndex(uint uiIndex) const;
    // XP2 declaration 0x2bc5210
    const GameCore::Map::Player::Visibility::Instance & GetNoVisibilityInstance() const;
    // XP2 declaration 0x2bc5230
    const GameCore::Map::Player::Visibility::Instance & GetAllVisibilityInstance() const;
    // XP2 declaration 0x2c91ea0
    bool IsValid(int iX, int iY) const;
    // XP2 declaration 0x2c91ec0
    bool IsValid(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2c91f00
    bool IsValid(uint uiPlotIndex) const;
    // No separate body
    bool IsVisibleToAnyPlayer(const GameCore::PlotCoord &) const;
    // No separate body
    bool IsVisibleToPlayerOfCivLevel(const GameCore::PlotCoord &, GameCore::CivilizationLevelTypes) const;
    // No separate body
    bool IsVisibleToPlayerOfCivLevel(int, int, GameCore::CivilizationLevelTypes) const;
    // XP2 declaration 0x2bc1430
    AutoVariableString toString() const;
    // XP2 declaration 0x2bc5250
    static GameCore::Map::Player::Visibility::Manager & GetInstance();
protected:
    // XP2 declaration 0x2bc1060
    bool InitializeIndex(int iPlayerIndex, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2bc13d0
    void Validate();
    // XP2 declaration 0x2bc1170
    GameCore::Map::Player::Visibility::Instance & EditVisibilityByIndex(uint uiIndex);
    // XP2 declaration 0x2bc5220
    GameCore::Map::Player::Visibility::Instance & EditNoVisibilityInstance();
    // XP2 declaration 0x2bc5240
    GameCore::Map::Player::Visibility::Instance & EditAllVisibilityInstance();
#endif // XP2 scaffold
};

struct AllianceGrantSharedVis {
    Manager& manager;
    requirements::Object owner{};

    bool Initialize(const requirements::Object& modifier_owner);
    bool Apply(Id first, Id second, const diplomacy::DiplomaticRelations&);
    bool Remove(Id first, Id second, const diplomacy::DiplomaticRelations&);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::Effects::AllianceGrantSharedVis
public:
    // XP2 declaration 0x24366b0
    // XP2 declaration 0x24366e0
    virtual ~AllianceGrantSharedVis();  // virtual slot 0
    // XP2 declaration 0x2597910
    AllianceGrantSharedVis();
    // XP2 declaration 0x23aa050
    static const char * GetTypeName();
    // XP2 declaration 0x23aa060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerAllAlliancesProvideSharedVis {
    bool share = false;

    bool Initialize(std::optional<bool> share_vis);
    bool Apply(diplomacy::PlayerDiplomacy& player);
    bool Remove(diplomacy::PlayerDiplomacy& player);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis
public:
    // XP2 declaration 0x2435f70
    virtual ~AdjustPlayerAllAlliancesProvideSharedVis();  // virtual slot 0
    // XP2 declaration 0x2585ab0
    AdjustPlayerAllAlliancesProvideSharedVis();
    // XP2 declaration 0x23a59a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a59b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Builder {
    Manager& manager;
    void SetRevealed(Id player, Id plot, bool value);
    Id ChangeVisibilityCount(Id player, Id plot, Id delta);
};

} // namespace c6::visibility
