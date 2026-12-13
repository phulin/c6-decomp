#pragma once

#include "c6/game_components.hpp"

#include "c6/turn.hpp"

#include <functional>
#include <map>
#include <span>
#include <vector>

namespace c6::components { struct Game; }
namespace c6::builder { struct Player; }

namespace c6 {
struct DistrictWork;

// The same player component key is also used for notification targets.
struct ObjectPairing : public components::Component {
    static const ObjectPairing* Get(const components::Game&);
    static ObjectPairing* Edit(components::Game&);
    ObjectPairing();
    const std::uint64_t archive_id = Key{-1, 17, 0}.GetBits();

    using Key = NotificationTarget;
    static constexpr Key invalid{-1, 0, UINT32_MAX};
    enum Event : std::uint32_t { added = 0x9442ce92, removed = 0x67872549 };
    std::function<void(Event subtype, Key parent, Key child)> report{};
    components::Game* game = nullptr;
    using components::Component::Initialize;
    void Initialize(components::Game*);
    void Reset();
    void DoTurn() noexcept;
    bool AddChild(Key parent, Key child);
    bool RemoveChild(Key parent, Key child);
    bool MoveChild(Key parent, Key child);
    [[nodiscard]] Key GetParent(Key child) const;
    [[nodiscard]] const std::vector<Key>& GetChildren(Key parent) const;
    [[nodiscard]] std::int32_t GetNumChildren(Key parent) const;

private:
    std::map<std::uint64_t, std::vector<Key>> children;
    std::map<std::uint64_t, Key> parents;

#if 0 // XP2 scaffold
// GameCore::ObjectPairing::Manager
public:
    // XP2 declaration 0x2696480
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2696500
    static GameCore::ObjectPairing::Manager * CreateComponent();
    // No separate body
    const GameCore::Game::Instance & GetParent() const;
    // No separate body
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x26966e0
    // XP2 declaration 0x2696720
    virtual ~ObjectPairing();  // virtual slot 0
    // XP2 declaration 0x2696750
    virtual void Uninitialize();  // virtual slot 3
    // XP2 declaration 0x26967a0
    static GameCore::ObjectPairing::Manager & GetInstance();
    // XP2 declaration 0x2696df0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct CaptureDistrict {
    NotificationTarget key;
    std::int32_t plot, air_slots;
    bool complete = true, has_city = true, pillaged = false;
    bool marked_for_delete = false, city_delayed_death = false;
    std::int32_t extra_air_slots = 0;
    const DistrictWork* district = nullptr; // Bound placements own their slot modifier.

    [[nodiscard]] bool IsMarkedForDelete() const noexcept;
    [[nodiscard]] std::int32_t GetAirSlots() const noexcept;
};

struct CaptureDefinition {
    bool outside_territory = false;
    bool capturable = false;
    std::int32_t air_slots = 0;

    [[nodiscard]] std::int32_t GetAirSlots() const noexcept;
};

struct CapturePlot {
    std::int32_t type = -1, improvement_owner = -1;
    // The caller resolves the owning city independently of improvement ownership.
    bool has_owning_city = false, pillaged = false;
    [[nodiscard]] NotificationTarget GetImprovementID(std::int32_t index) const noexcept;
    std::vector<TurnUnit*> layer_zero{};
};

struct ImprovementCapture {
    using Id = std::int32_t;
    Id player;
    bool major;
    const Map& map;
    ObjectPairing& pairing;
    std::vector<CaptureDistrict> districts{};
    std::vector<Id> improvement_plots{};
    std::map<Id, CaptureDefinition> definitions{};
    std::map<Id, CapturePlot> plots{};
    std::function<bool(Id other)> at_war{};
    std::function<TurnUnit*(NotificationTarget)> find_unit{};
    std::function<bool(TurnUnit&, const Map::Plot&, bool)> try_rebase{};
    std::function<void(Id owner, std::uint32_t type, PlotCoord)> notify{};
    std::function<void(TurnUnit&, bool delayed, Id killer)> kill{};
    // Subscribes to both builder writes. Keep the plot view live across them.
    std::function<void(PlotCoord, Id type, Id owner, Id city, bool)> set_improvement{};

    // Bound captures read layered occupancy and dispatch loss through the same manager.
    unit_lifetime::Manager* units = nullptr;
    void BindUnits(unit_lifetime::Manager&);
    // Optional live builder list. Without it the host supplies improvement_plots.
    builder::Player* improvements = nullptr;

    [[nodiscard]] std::span<const Id> GetImprovementPlots() const noexcept;
    [[nodiscard]] bool IsOccupiedByEnemy(Id index, bool major_only) const;
    [[nodiscard]] bool IsOccupiedByEnemy(Id index) const;
    [[nodiscard]] Id GetOccupyingPlayer(Id index) const;
    static void HandleImprovementVisResets(Id player) noexcept;
    void ExecuteForcedUnitRebase(std::span<const NotificationTarget> children, PlotCoord location);
    void ExecuteForcedUnitRebase(NotificationTarget parent, PlotCoord location);
    void ExecuteForcedUnitRebase();
    void ExecuteImprovementCaptures();
};

} // namespace c6
