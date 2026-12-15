#pragma once

#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/River/IRiverDataModel.hpp"
#include "FixedPointT.hpp"
#include "Simulation/Components/Map.hpp"
#include "GameCore/Game/WorldTurn.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace GameCore { class Random; }
namespace Simulation::World { struct RandomEvents; }
namespace Simulation::RandomEvents { struct Manager; }
namespace GameCore::Map::Terrain { struct Builder; }
namespace GameCore::Game { struct RandomEvents; }

namespace Simulation {

namespace MapTurn {
using Id = std::int32_t;
}
}

namespace GameCore::Map::River { struct Manager; }

namespace Simulation {

namespace MapTurn {
enum class RiverDirection : Id { northeast, east, southeast, southwest, west, northwest };

struct FloodSettings {
    const World::RandomEvents& world;
    const Simulation::RandomEvents::Manager& events;
    Id realism;
};

} // namespace MapTurn

namespace PlotYield {
using Index = std::int32_t;
}
}

namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation {

namespace PlotYield {

struct Flood {
    Index start, duration, severity;
    bool prevented = false;
    bool operator==(const Flood&) const = default;
};

}
}

namespace GameCore::Map::River {

struct Instance {
    Instance();
    Instance(Simulation::PlotYield::Index type, std::vector<Simulation::PlotYield::Index> plains = {}, std::vector<Simulation::PlotYield::Flood> floods = {},
          std::vector<Simulation::PlotCoord> edges = {});
    Simulation::PlotYield::Index type = -1;
    std::vector<Simulation::PlotYield::Index> floodplains{};
    std::vector<Simulation::PlotYield::Flood> floods{};
    std::vector<Simulation::PlotCoord> edges{}; // Pair of plot indices for each river edge.

    Simulation::PlotYield::Index id = -1;
    std::vector<Simulation::PlotYield::Index> plots{};
    std::uint32_t discovering_civ = 0;
    std::string custom_name{};
    std::vector<Simulation::PlotYield::Index> periods_q8{}, chances_q8{};

    [[nodiscard]] Simulation::PlotYield::Index GetID() const;
    [[nodiscard]] Simulation::PlotYield::Index GetType() const;
    [[nodiscard]] Simulation::PlotYield::Index GetFloods(Simulation::PlotYield::Index severity) const;
    [[nodiscard]] Simulation::PlotYield::Index GetNumFloods() const;
    [[nodiscard]] bool IsFloodable() const;
    [[nodiscard]] bool IsPlotInFloodplain(Simulation::PlotYield::Index plot) const;
    [[nodiscard]] bool IsFlooded(Simulation::PlotYield::Index turn, Simulation::PlotYield::Flood* out = nullptr) const;
    void SetFlooded(const Simulation::PlotYield::Flood& flood, const Manager& manager);
    void DoTurn(Simulation::PlotYield::Index turn, const Manager& manager);

    [[nodiscard]] std::uint32_t GetDiscoveringCiv() const;
    [[nodiscard]] const std::string& GetCustomName() const;
    void SetType(Simulation::PlotYield::Index);
    void SetDiscoveringCiv(std::uint32_t);
    void SetCustomName(const std::string&);

    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetPlots() const;
    [[nodiscard]] const std::vector<Simulation::PlotCoord>& GetEdges() const;
    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetFloodplains() const;
    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetFloodPeriods() const;
    [[nodiscard]] bool IsPlotFloodable(Simulation::PlotYield::Index) const;
    void StoreRiverFloodingData(const Simulation::MapTurn::FloodSettings&);

    using Direction = Simulation::MapTurn::RiverDirection;
    using Manager = GameCore::Map::River::Manager;
    [[nodiscard]] bool IsPlotInRiver(Simulation::PlotYield::Index plot, const Manager&) const;
    [[nodiscard]] bool ValidatePlotInRiver(Simulation::PlotYield::Index plot) const;
    [[nodiscard]] bool IsEdgeInRiver(Simulation::PlotYield::Index plot, Direction, const Manager&) const;
    [[nodiscard]] bool IsEdgeInRiver(Simulation::PlotYield::Index first, Simulation::PlotYield::Index second, const Manager&) const;
    [[nodiscard]] Simulation::PlotYield::Index GetRiverEdgeIndex(Simulation::PlotYield::Index plot, Direction, const Manager&) const;
    [[nodiscard]] Simulation::PlotYield::Index GetRiverEdgeIndex(Simulation::PlotYield::Index first, Simulation::PlotYield::Index second, const Manager&) const;
    bool InsertEdge(Simulation::PlotYield::Index plot, Direction, Simulation::PlotYield::Index position, const Manager&);
    bool InsertEdge(Simulation::PlotYield::Index first, Simulation::PlotYield::Index second, Simulation::PlotYield::Index position, const Manager&);
    bool RemoveEdge(Simulation::PlotYield::Index first, Simulation::PlotYield::Index second);
    bool RemoveEdge(Simulation::PlotYield::Index plot, Direction, const GameCore::Map::IInstance&);
    bool AddPlot(Simulation::PlotYield::Index);
    bool RemovePlot(Simulation::PlotYield::Index);
    void RebuildPlotList();

public:
    [[nodiscard]] const std::vector<Simulation::PlotYield::Index>& GetRiverFloodplains() const;
    [[nodiscard]] Simulation::PlotYield::Index GetEdgeCount() const;
    [[nodiscard]] std::vector<Simulation::PlotYield::Index>& EditPlots();
    // XP2 declaration 0x2de3ee0
    void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x2de3fa0
    void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2de9b90
    void Destruct();
    // XP2 declaration 0x2dea3e0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::River

namespace Simulation {

namespace MapTurn {

struct Report {
    enum class Type : std::uint32_t { eruption = 0x280f6a6f, flood = 0x1c8fa8d7 };
    Type type;
    PlotCoord location;
    bool active;
    Id revealed_state;
    std::optional<bool> prevented{}; // Only present for the start of a flood.
    bool operator==(const Report&) const = default;
};

struct Reports {
    // A subscriber requires the local observer's visibility lookup.
    std::function<Id(Id player, Id plot)> revealed_state{};
    std::function<void(const Report&)> send{};
};

// Nonempty uniform candidate list in definition order.
Id choose_river_at_random(std::span<const Id> choices, GameCore::Random& gameplay);

struct RiverNames {
    struct Link {
        std::optional<std::uint32_t> civilization;
        std::optional<Id> river;
    };
    struct Definition {
        Id type;
        std::vector<std::optional<std::uint32_t>> civilizations{};
        std::string name{}; // Resolved localization.
    };
    std::vector<Link> links{};
    std::vector<Definition> definitions{};
    std::vector<std::uint32_t> ever_alive_major_civs{};
};

struct Prevention {
    Id type; // Resolved base definition index, -1 for a missing join.
    bool prevents_floods;
};

}
}

namespace GameCore::Map::River {

struct RiverDataModel : IRiverDataModel {
    RiverDataModel();
    explicit RiverDataModel(std::vector<Instance*>, std::vector<std::vector<Simulation::MapTurn::Id>> ids = {});
    // Instances created by AddRiver have stable addresses. Fixtures can also bind borrowed rows.
    std::vector<Instance*> rivers{};
    std::vector<std::vector<Simulation::MapTurn::Id>> plot_river_ids{}, floodplain_river_ids{};
    Simulation::MapTurn::Id next_id = 0; // Reset advances the first generated ID to one.
    std::vector<std::unique_ptr<Instance>> owned{};

    void Initialize();
    void ClearRivers();
    [[nodiscard]] std::uint32_t GetNumRivers() const;
    [[nodiscard]] Simulation::MapTurn::Id GetNumFloodableRivers() const;
    [[nodiscard]] Simulation::MapTurn::Id GetRiverTypeAtIndex(std::uint32_t) const;
    [[nodiscard]] Simulation::MapTurn::Id GetRiverIDAtIndex(std::uint32_t) const;
    [[nodiscard]] Simulation::MapTurn::Id GetRiverIndexByID(Simulation::MapTurn::Id) const;
    [[nodiscard]] const Instance* GetRiverByIndex(std::uint32_t) const;
    [[nodiscard]] Instance* EditRiverByIndex(std::uint32_t);
    [[nodiscard]] Instance* EditRiverByID(Simulation::MapTurn::Id);
    [[nodiscard]] const std::vector<Simulation::MapTurn::Id>& GetRiverIDs(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] Simulation::MapTurn::Id GetRiverIDAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection, const Manager&) const;
    [[nodiscard]] const Instance* GetRiverAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection, const Manager&) const;
    [[nodiscard]] Instance* EditRiverAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection, const Manager&);
    [[nodiscard]] const std::vector<Simulation::PlotCoord>* GetRiverEdges(Simulation::MapTurn::Id type) const;
    [[nodiscard]] const std::vector<Simulation::PlotCoord>* GetRiverEdgesAtIndex(std::uint32_t) const;
    [[nodiscard]] const std::vector<Simulation::MapTurn::Id>* GetRiverPlotsAtIndex(std::uint32_t) const;
    [[nodiscard]] const std::vector<Simulation::MapTurn::Id>* GetFloodplainPlots(Simulation::MapTurn::Id type) const;
    [[nodiscard]] const std::vector<Simulation::MapTurn::Id>* GetFloodplainPlotsAtIndex(std::uint32_t) const;
    [[nodiscard]] bool IsRiverInGame(Simulation::MapTurn::Id type) const;
    [[nodiscard]] std::string GetRiverName(Simulation::MapTurn::Id type, const Simulation::MapTurn::RiverNames&) const;
    [[nodiscard]] std::string GetRiverNameString(Simulation::MapTurn::Id plot, const Simulation::MapTurn::RiverNames&,
        const std::function<std::string(const std::string&, const std::string&)>& combine) const;
    [[nodiscard]] bool IsPlotFloodable(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] Simulation::MapTurn::Id GetFloodPeriod(Simulation::MapTurn::Id plot, Simulation::MapTurn::Id minimum_severity) const; // Q8
    [[nodiscard]] bool HasWonderOnFloodplain(const GameCore::Map::Improvement::Yields&, Simulation::MapTurn::Id building, Simulation::MapTurn::Id river,
        bool operational, Simulation::MapTurn::Id player, Simulation::MapTurn::Id& owner) const;
    [[nodiscard]] const Instance* GetRiverByID(Simulation::MapTurn::Id id) const;
    [[nodiscard]] std::vector<Simulation::MapTurn::Id> GetRiverTypes(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] const Instance* GetRiver(Simulation::MapTurn::Id type) const;
    [[nodiscard]] Simulation::PlotCoord GetFloodplainLocation(Simulation::MapTurn::Id type, const GameCore::Map::IInstance& map) const;
    [[nodiscard]] Simulation::MapTurn::Id GetNumFloods() const;
    [[nodiscard]] const Instance* GetRiverInstanceForFloodplain(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] Simulation::MapTurn::Id GetRiverForFloodplain(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] bool CanBeFlooded(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] Simulation::MapTurn::Id GetRiverEdgesAtPlot(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] bool HasDistrictOnFloodplain(const GameCore::Map::Improvement::Yields&, Simulation::MapTurn::Id district, Simulation::MapTurn::Id river,
        bool operational, Simulation::MapTurn::Id player, Simulation::MapTurn::Id& owner) const;
    [[nodiscard]] bool IsFlooded(Simulation::MapTurn::Id plot, Simulation::MapTurn::Id turn, Simulation::PlotYield::Flood* out = nullptr) const;

    ~RiverDataModel() override;
};

struct Manager : GameCore::Map::Component::IInstance, RiverDataModel {
    FAutoArchiveClassContainer<Manager> m_syncArchive;
    static void RegisterComponent(Simulation::Components::Map&, const char*, Simulation::Components::MapFactory);
    [[nodiscard]] static const Manager* Get(const Simulation::Components::Game&);
    [[nodiscard]] static Manager* Edit(Simulation::Components::Game&);
    explicit Manager(const GameCore::Map::Improvement::Yields&, std::vector<Instance*> initial = {});

    [[nodiscard]] const GameCore::Map::Improvement::Yields& Rules() const;
private:
    const GameCore::Map::Improvement::Yields* supplied_rules = nullptr;
public:
    Simulation::MapTurn::Reports reports{};
    bool generating = false;
    Simulation::MapTurn::RiverNames names{};
    std::vector<std::uint32_t> floodplain_features{}; // Feature hashes in Feature_Floodplain.
    std::vector<Simulation::MapTurn::Prevention> districts{}, buildings{};

    void Initialize() override;
    void Initialize(GameCore::Map::IInstance*);
    void Uninitialize() override;
    void Reset();
    [[nodiscard]] const GameCore::Map::IInstance* GetParent() const;
    [[nodiscard]] const GameCore::Map::IInstance& Geometry() const;
    [[nodiscard]] const RiverDataModel& GetRiverModel() const;
    [[nodiscard]] const Instance* GetRiverInstanceForFloodplain(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] RiverDataModel& EditRiverModel();
    [[nodiscard]] std::uint32_t GetNumRivers() const;
    [[nodiscard]] Simulation::MapTurn::Id GetNumFloodableRivers() const;
    [[nodiscard]] const Instance* GetRiverByIndex(std::uint32_t) const;
    [[nodiscard]] Instance* EditRiverByID(Simulation::MapTurn::Id);
    [[nodiscard]] const std::vector<Simulation::MapTurn::Id>& GetRiverIDs(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] bool IsPlotInRiverID(Simulation::MapTurn::Id id, Simulation::MapTurn::Id plot) const;
    [[nodiscard]] Simulation::MapTurn::Id GetRiverIDAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection) const;
    [[nodiscard]] const Instance* GetRiverAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection) const;
    void InitializeModel();
    Instance* AddRiver(Simulation::MapTurn::Id id);
    Instance* AppendRiver();
    bool RemoveRiver(Simulation::MapTurn::Id id);
    void InsertRiverEdge(Simulation::MapTurn::Id first, Simulation::MapTurn::Id second, Simulation::MapTurn::Id id, Simulation::MapTurn::Id position);
    void InsertRiverEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection, Simulation::MapTurn::Id id, Simulation::MapTurn::Id position);
    void InsertRiverEdge(Simulation::PlotCoord first, Simulation::PlotCoord second, Simulation::MapTurn::Id id, Simulation::MapTurn::Id position);
    void AddRiverEdge(Simulation::MapTurn::Id first, Simulation::MapTurn::Id second, Simulation::MapTurn::Id id);
    void AddRiverEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection, Simulation::MapTurn::Id id);
    void AddRiverEdge(Simulation::PlotCoord first, Simulation::PlotCoord second, Simulation::MapTurn::Id id);
    void AddRiverEdge(Simulation::PlotCoord plot, Simulation::MapTurn::RiverDirection, Simulation::MapTurn::Id id);
    void RemoveRiverEdge(Simulation::MapTurn::Id first, Simulation::MapTurn::Id second, Simulation::MapTurn::Id id);
    void RemoveRiverEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection, Simulation::MapTurn::Id id);
    void RemoveRiverEdge(Simulation::PlotCoord first, Simulation::PlotCoord second, Simulation::MapTurn::Id id);

    [[nodiscard]] bool IsRiverInGame(Simulation::MapTurn::Id type) const;
    [[nodiscard]] std::string GetRiverName(Simulation::MapTurn::Id type) const;
    Simulation::MapTurn::Id ChooseRiverName(std::uint32_t civilization, GameCore::Random& gameplay) const;
    void DiscoverRiver(Simulation::MapTurn::Id plot, std::uint32_t civilization, GameCore::Random& gameplay);

    [[nodiscard]] Simulation::MapTurn::Id GetValidFloodplain(Simulation::MapTurn::Id plot, const GameCore::Map::Terrain::Builder&) const;
    [[nodiscard]] std::vector<Simulation::MapTurn::Id> GenerateOneFloodplain(const Instance&, bool reverse,
        Simulation::MapTurn::Id minimum, Simulation::MapTurn::Id maximum, const GameCore::Map::Terrain::Builder&) const;
    void GenerateFloodplains(bool reverse, Simulation::MapTurn::Id minimum, Simulation::MapTurn::Id maximum, std::vector<Simulation::MapTurn::Id>* output,
        GameCore::Map::Terrain::Builder&, const Simulation::MapTurn::FloodSettings&);
    [[nodiscard]] Simulation::MapTurn::Id HasFloodplainFeature(Simulation::MapTurn::Id plot) const;
    bool FindFloodplain(const Instance&, std::vector<Simulation::MapTurn::Id>& output) const;
    void RestoreFloodplains(const Simulation::MapTurn::FloodSettings&);
    void OnPostWorldBuilderMapLoad(const Simulation::MapTurn::FloodSettings&);
    [[nodiscard]] Simulation::MapTurn::Id GetFloodPreventionDistrict() const;
    [[nodiscard]] Simulation::MapTurn::Id GetFloodPreventionBuilding() const;
    [[nodiscard]] bool HasWonderOnFloodplain(Simulation::MapTurn::Id building, Simulation::MapTurn::Id river, bool operational, Simulation::MapTurn::Id player, Simulation::MapTurn::Id& owner) const;
    [[nodiscard]] bool IsFloodplainRevealed(Simulation::MapTurn::Id type, Simulation::MapTurn::Id player,
        const std::function<bool(Simulation::MapTurn::Id, Simulation::MapTurn::Id)>& is_revealed) const;
    [[nodiscard]] bool AvoidsRandomEvent(Simulation::MapTurn::Id plot, Simulation::MapTurn::Id event,
        const std::function<bool(Simulation::MapTurn::Id, Simulation::MapTurn::Id)>& model_avoids) const;

    void DoTurn(Simulation::MapTurn::Id turn);
    void UpdateFloods(Simulation::MapTurn::Id turn);
    [[nodiscard]] std::vector<Simulation::MapTurn::Id> GetRiverTypes(Simulation::MapTurn::Id plot) const;
    void DamageAllStructures(Simulation::MapTurn::Id type, GameCore::Game::RandomEvents&) const;
    [[nodiscard]] const Instance* GetRiver(Simulation::MapTurn::Id type) const;
    [[nodiscard]] Simulation::MapTurn::Id GetRiverForFloodplain(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] Simulation::MapTurn::Id GetRiverEdgesAtPlot(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] bool HasDistrictOnFloodplain(Simulation::MapTurn::Id district, Simulation::MapTurn::Id river, bool operational, Simulation::MapTurn::Id player, Simulation::MapTurn::Id& owner) const;
    [[nodiscard]] Simulation::PlotCoord GetFloodplainLocation(Simulation::MapTurn::Id type) const;
    [[nodiscard]] Simulation::MapTurn::Id GetNumFloods() const;
    [[nodiscard]] static Simulation::MapTurn::Id GetDefaultFloodDuration(Simulation::MapTurn::Id severity);
    void MarkFlooded(Simulation::MapTurn::Id type, Simulation::MapTurn::Id severity, Simulation::MapTurn::Id turn, bool prevented);

public:
    [[nodiscard]] bool IsPlotFloodable(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] FixedPointT<8> GetFloodPeriod(Simulation::MapTurn::Id plot, Simulation::MapTurn::Id minimum_severity) const;
    [[nodiscard]] bool CanBeFlooded(Simulation::MapTurn::Id plot) const;
    [[nodiscard]] Instance* EditRiverAtEdge(Simulation::MapTurn::Id plot, Simulation::MapTurn::RiverDirection direction);
    static const Manager& Get(const Simulation::Components::Map* parent);
    static const Manager& Get(const Simulation::Components::Map& parent);
    static Manager& Edit(Simulation::Components::Map* parent);
    static Manager& Edit(Simulation::Components::Map& parent);
    explicit Manager(GameCore::Map::IInstance*);
    static Manager* CreateComponent(GameCore::Map::IInstance*);
    // XP2 declaration 0x2de6450
    bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2de66e0
    bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2de8600
    void SendNotification(GameCore::NamedRiverTypes eRiver, GameCore::RandomEventTypes eEvent, bool bMitigated, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    ~Manager() override;
};

} // namespace GameCore::Map::River
