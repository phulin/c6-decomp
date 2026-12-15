#pragma once

#include "Serialization/GameLinkedStream.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Map/IInstance.hpp"

#include <functional>
#include <map>
#include <span>
#include <vector>

namespace Simulation::Components { struct Game; }
namespace GameCore::Player { struct Improvements; }
namespace GameCore::Unit { struct Manager; }

namespace Simulation {
struct DistrictWork;
struct TurnUnit;
}

namespace GameCore::ObjectPairing {

// The same player component key is also used for notification targets.
struct Manager : public GameCore::Game::Component::IInstance {
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Manager> CreateComponent();
    Manager();
    ~Manager() override;
    const std::uint64_t archive_id = Key{GameCore::PlayerTypes(-1), 0, Key::OBJECTPAIRING_MANAGER}.GetBits();

    using Key = GameCore::Player::ComponentID;
    inline static const Key invalid{};
    enum Event : std::uint32_t { added = 0x9442ce92, removed = 0x67872549 };
    std::function<void(Event subtype, Key parent, Key child)> report{};
    void Initialize(GameCore::Game::IInstance*) override;
    void Uninitialize() override;
    virtual void Reset();
    void DoTurn() noexcept;
    bool AddChild(Key parent, Key child);
    bool RemoveChild(Key parent, Key child);
    bool MoveChild(Key parent, Key child);
    [[nodiscard]] Key GetParent(Key child) const;
    [[nodiscard]] const std::vector<Key>& GetChildren(Key parent) const;
    [[nodiscard]] std::int32_t GetNumChildren(Key parent) const;

private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Manager&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Manager&);
    std::map<Key, std::vector<Key>> children;
    std::map<Key, Key> parents;

public:
    static Manager& GetInstance(Simulation::Components::Game&);
    // XP2 declaration 0x2696df0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::ObjectPairing

namespace Simulation {

struct CaptureDistrict {
    GameCore::Player::ComponentID key;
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
    [[nodiscard]] GameCore::Player::ComponentID GetImprovementID(std::int32_t index) const noexcept;
    std::vector<TurnUnit*> layer_zero{};
};

struct ImprovementCapture {
    using Id = std::int32_t;
    Id player;
    bool major;
    const GameCore::Map::IInstance& map;
    GameCore::ObjectPairing::Manager& pairing;
    std::vector<CaptureDistrict> districts{};
    std::vector<Id> improvement_plots{};
    std::map<Id, CaptureDefinition> definitions{};
    std::map<Id, CapturePlot> plots{};
    std::function<bool(Id other)> at_war{};
    std::function<TurnUnit*(GameCore::Player::ComponentID)> find_unit{};
    std::function<bool(TurnUnit&, const GameCore::Map::IInstance::Plot&, bool)> try_rebase{};
    std::function<void(Id owner, std::uint32_t type, PlotCoord)> notify{};
    std::function<void(TurnUnit&, bool delayed, Id killer)> kill{};
    // Subscribes to both builder writes. Keep the plot view live across them.
    std::function<void(PlotCoord, Id type, Id owner, Id city, bool)> set_improvement{};

    // Bound captures read layered occupancy and dispatch loss through the same manager.
    GameCore::Unit::Manager* units = nullptr;
    void BindUnits(GameCore::Unit::Manager&);
    // Optional live builder list. Without it the host supplies improvement_plots.
    GameCore::Player::Improvements* improvements = nullptr;

    [[nodiscard]] std::span<const Id> GetImprovementPlots() const noexcept;
    [[nodiscard]] bool IsOccupiedByEnemy(Id index, bool major_only) const;
    [[nodiscard]] bool IsOccupiedByEnemy(Id index) const;
    [[nodiscard]] Id GetOccupyingPlayer(Id index) const;
    static void HandleImprovementVisResets(Id player) noexcept;
    void ExecuteForcedUnitRebase(std::span<const GameCore::Player::ComponentID> children, PlotCoord location);
    void ExecuteForcedUnitRebase(GameCore::Player::ComponentID parent, PlotCoord location);
    void ExecuteForcedUnitRebase();
    void ExecuteImprovementCaptures();
};

} // namespace Simulation
