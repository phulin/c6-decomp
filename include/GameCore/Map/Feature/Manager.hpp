#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
#include "GameCore/Map/Feature/IManager.hpp"
#include "GameCore/Map/Feature/Ice.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/SparsePlotData.hpp"
#include "Localization/String.hpp"
#include "Simulation/Components/MapFactory.hpp"
#include "Simulation/MapTurn/Reports.hpp"
#include "XP2/Types.hpp"

#include <EASTL/map.h>

#include <cstdint>
#include <vector>

namespace GameCore::Map::Feature {

struct Manager : GameCore::Map::Component::IInstance, IManager {
    FAutoArchiveClassContainer<Manager> m_syncArchive;
private:
    // Extra yields live on Improvement::Yields. The ordered slot list
    // preserves allocation order independently of the gameplay map keys.
    std::vector<int> yield_order;
    eastl::vector<Ice> m_aIcePlots;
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
    struct VolcanoPlots : SparsePlotData<eastl::vector<int>> {
        bool empty() const { return IsEmpty(); }
        eastl::vector<int>& at(int plot) {
            if (unsigned(plot) >= Size()) throw std::out_of_range("volcano plot");
            return (*this)[plot];
        }
    } plot_data;
    std::vector<Simulation::MapTurn::Id> susceptible{};
    Simulation::MapTurn::Reports reports{};
    bool generating = false;

    void Initialize() override;
    void Initialize(GameCore::Map::IInstance*);
    void Uninitialize() override;
    virtual void Reset();

    void DoTurn(Simulation::MapTurn::Id turn, Simulation::World::Volcanoes& volcanoes);
    void UpdateVolcanoes(Simulation::MapTurn::Id turn, Simulation::World::Volcanoes& volcanoes) const;
    static void RebuildVolcanoMap(GameCore::Map::Terrain::Builder&, const Simulation::World::Volcanoes&);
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
    bool Read(Serialization::IStream&, unsigned) override;
    bool Write(Serialization::OStream&) const override;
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
