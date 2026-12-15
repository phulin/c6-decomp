#pragma once

#include "Localization/String.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "Simulation/Components/Map.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Feature/IManager.hpp"
#include "GameCore/Map/Feature/Ice.hpp"
#include "GameCore/Map/SparsePlotData.hpp"

#include <EASTL/map.h>

#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace Simulation::World { struct Volcanoes; }

namespace GameCore::Map::Feature {

struct Volcano;
struct NaturalWonderVolcano;

struct Manager : GameCore::Map::Component::IInstance, IManager {
    FAutoArchiveClassContainer<Manager> m_syncArchive;
private:
    FAutoVariable<SparsePlotData<PlotYieldList>, Manager> m_aPlotExtraYields;
    FAutoVariable<eastl::vector<Volcano>, Manager> m_aVolcanoes;
    FAutoVariable<eastl::vector<NaturalWonderVolcano>, Manager> m_aNaturalWonderVolcanoes;
    FAutoVariable<SparsePlotData<eastl::vector<int>>, Manager> m_aVolcanoPlots;
    FAutoVariable<eastl::vector<Ice>, Manager> m_aIcePlots;
    eastl::map<int, unsigned> m_mVolcanoes;
public:
    static void RegisterComponent(Simulation::Components::Map&, const char*, Simulation::Components::MapFactory);
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);

    explicit Manager(const GameCore::Map::Improvement::Yields&);
    static constexpr std::uint32_t natural_wonder_flag = 0x80000000u;
    [[nodiscard]] const GameCore::Map::Improvement::Yields& Rules() const;
private:
    const GameCore::Map::Improvement::Yields* supplied_rules = nullptr;
public:
    std::vector<Simulation::MapTurn::Id> susceptible{};
    Simulation::MapTurn::Reports reports{};
    bool generating = false;

    void Initialize() override;
    void Initialize(GameCore::Map::IInstance*);
    void Uninitialize() override;
    virtual void Reset();

    void DoTurn(Simulation::MapTurn::Id turn, Simulation::World::Volcanoes& volcanoes);
    void UpdateVolcanoes(Simulation::MapTurn::Id turn, Simulation::World::Volcanoes& volcanoes) const;
    void CalculateSusceptibleTiles(const Simulation::World::Volcanoes& volcanoes);
    [[nodiscard]] std::vector<Simulation::MapTurn::Id> GetAffectedNaturalWonderPlots(
        Simulation::MapTurn::Id feature, const Simulation::World::Volcanoes& volcanoes) const;
    void GetEruptionSusceptibleTiles(Simulation::MapTurn::Id player, std::vector<Simulation::MapTurn::Id>& out,
        const std::function<bool(Simulation::MapTurn::Id, Simulation::MapTurn::Id)>& is_revealed) const;

public:
    static const Manager& Get(const Simulation::Components::Map* parent);
    static const Manager& Get(const Simulation::Components::Map& parent);
    static Manager& Edit(Simulation::Components::Map* parent);
    static Manager& Edit(Simulation::Components::Map& parent);
    explicit Manager(GameCore::Map::IInstance*);
    static Manager* CreateComponent(GameCore::Map::IInstance*);
    // XP2 declaration 0x2dd2fd0
    bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2dd35a0
    bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2dd54e0
    void SendNotification(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x2dd6060
    // DWARF: virtual Localization::String GetVolcanoName(int iPlotIndex) const;
    Localization::String GetVolcanoName(int iPlotIndex) const override;
    // XP2 declaration 0x2dd61b0
    // DWARF: virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;
    Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const override;
    const GameCore::XP2::Map::Instance & GetParent() const;
    ~Manager() override;
};

} // namespace GameCore::Map::Feature

namespace Simulation {

namespace World {

using Id = std::int32_t;

struct Effects;

struct Eruption {
    Id start, duration, severity;
    bool operator==(const Eruption&) const = default;
};

}
}

namespace GameCore::Map::Feature {

struct Volcano {
    // Linux XP2 RVA 0x2dd9250
    Volcano() = default;
    // Linux XP2 RVA 0x2de2bf0
    Volcano(const Volcano&) = default;
    // Linux XP2 RVA 0x2ddcd40
    Volcano(Volcano&&) noexcept = default;
    Volcano& operator=(const Volcano&) = default;
    Volcano& operator=(Volcano&&) noexcept = default;

    Simulation::World::Id type = -1;
    Simulation::World::Id plot = -1;
    std::int32_t active_since = -1;
    std::vector<Simulation::World::Id> affected_plots{};
    std::vector<Simulation::World::Eruption> eruptions{};
    std::uint32_t discovering_civ = 0;
    std::vector<Simulation::World::Id> periods_q8{}, chances_q8{};
    std::string custom_name{};

    Volcano(Simulation::World::Id kind, Simulation::World::Id center, Simulation::World::Id active = -1, std::vector<Simulation::World::Id> plots = {},
            std::vector<Simulation::World::Eruption> history = {}, std::uint32_t civ = 0,
            std::vector<Simulation::World::Id> periods = {}, std::vector<Simulation::World::Id> chances = {});

    [[nodiscard]] bool IsNaturalWonder() const;
    void StoreVolcanoData(const GameCore::Map::IInstance&, const Simulation::World::RandomEvents&, const Simulation::RandomEvents::Manager&);
    [[nodiscard]] const std::vector<Simulation::World::Id>& GetEruptionPeriods() const;

    [[nodiscard]] bool IsActive() const noexcept;
    [[nodiscard]] const std::vector<Simulation::World::Id>& GetAffectedPlots() const;
    [[nodiscard]] Simulation::World::Id GetEruptions(Simulation::World::Id severity) const;
    [[nodiscard]] bool IsErupting(Simulation::World::Id turn, Simulation::World::Id* severity = nullptr, Simulation::World::Id* remaining = nullptr) const;
    void SetErupting(const Simulation::World::Eruption& eruption, const Manager& manager);
    void DoTurn(Simulation::World::Id turn, const Manager& manager);

public:
    // XP2 declaration 0x2dd9430
    // XP2 declaration 0x2dd9a20
    void Destruct();
    // XP2 declaration 0x2dd9940
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2ddd1c0
    GameCore::Map::Feature::Volcano & Assign(GameCore::Map::Feature::Volcano &&);
    // XP2 declaration 0x2de2e00
    GameCore::Map::Feature::Volcano & Assign(const GameCore::Map::Feature::Volcano &);
};

struct NaturalWonderVolcano {
    // Linux XP2 RVA 0x2dd9760
    NaturalWonderVolcano() = default;
    // Linux XP2 RVA 0x2de2640
    NaturalWonderVolcano(const NaturalWonderVolcano&) = default;
    // Linux XP2 RVA 0x2dde5f0
    NaturalWonderVolcano(NaturalWonderVolcano&&) noexcept = default;
    NaturalWonderVolcano& operator=(const NaturalWonderVolcano&) = default;
    NaturalWonderVolcano& operator=(NaturalWonderVolcano&&) noexcept = default;

    Simulation::World::Id feature = -1;
    std::vector<Simulation::World::Id> plots{};
    std::vector<Simulation::World::Eruption> eruptions{};

    NaturalWonderVolcano(Simulation::World::Id kind, std::vector<Simulation::World::Id> tiles = {}, std::vector<Simulation::World::Eruption> history = {});

    [[nodiscard]] bool IsNaturalWonder() const;

    [[nodiscard]] bool IsActive() const noexcept;
    [[nodiscard]] Simulation::World::Id GetEruptions(Simulation::World::Id severity) const;
    [[nodiscard]] bool IsErupting(Simulation::World::Id turn, Simulation::World::Id* severity = nullptr, Simulation::World::Id* remaining = nullptr) const;
    void SetErupting(const Simulation::World::Eruption& eruption, const Manager& manager);
    void DoTurn(Simulation::World::Id turn, const Manager& manager);

public:
    // XP2 declaration 0x2dd9810
    // XP2 declaration 0x2dd9a60
    void Destruct();
    // XP2 declaration 0x2dd99d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2dde7a0
    GameCore::Map::Feature::NaturalWonderVolcano & Assign(GameCore::Map::Feature::NaturalWonderVolcano &&);
    // XP2 declaration 0x2de22d0
    GameCore::Map::Feature::NaturalWonderVolcano & Assign(const GameCore::Map::Feature::NaturalWonderVolcano &);
};

} // namespace GameCore::Map::Feature

namespace Simulation {

namespace World {

struct Volcanoes {
    std::vector<GameCore::Map::Feature::Volcano> normal;
    std::vector<GameCore::Map::Feature::NaturalWonderVolcano> wonders;

    [[nodiscard]] const GameCore::Map::Feature::Volcano* GetVolcano(Id type) const;
    [[nodiscard]] Id GetVolcanoTypeAtIndex(std::uint32_t index) const;
    [[nodiscard]] std::vector<Id> GetVolcanosEffecting(Id plot) const;
    [[nodiscard]] Id GetVolcanicPeriod(Id plot, Id minimum_severity) const; // Q8
    [[nodiscard]] std::uint32_t GetNumVolcanoes() const;
    [[nodiscard]] std::uint32_t GetNumNaturalWonderVolcanoes() const;
    [[nodiscard]] std::uint32_t GetTotalVolcanoes() const;
    [[nodiscard]] std::int32_t GetNumNormalVolcanoes(bool named_only) const noexcept;
    [[nodiscard]] std::int32_t GetNumActiveVolcanoes() const noexcept;
    [[nodiscard]] std::int32_t GetPercentVolcanoesActive() const noexcept;
    void SetVolcanoActive(bool named_only, std::int32_t turn, GameCore::Random& gameplay, Effects& effects);
    void SetVolcanoInactive(bool named_only, GameCore::Random& gameplay, Effects& effects);

    [[nodiscard]] PlotCoord GetVolcanoLocation(Id type, const GameCore::Map::IInstance& map) const;
    [[nodiscard]] const std::vector<Id>& GetNaturalWonderVolcanoLocation(Id feature) const;
    [[nodiscard]] Id GetNumEruptions() const;
    [[nodiscard]] Id GetNumNaturalWondersEruptions() const;
    [[nodiscard]] static Id GetDefaultEruptionDuration(Id severity);
    void MarkErupted(Id type, Id severity, Id turn, const GameCore::Map::Feature::Manager& manager);
    void MarkEruptedNaturalWonder(Id feature, Id severity, Id turn,
        const GameCore::Map::Feature::Manager& manager);
};

} // namespace World
} // namespace Simulation
