#pragma once

#include "c6/geometry.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace c6 {
class Random;
namespace world { struct RandomEvents; }
namespace random_events { struct Manager; }
namespace terrain { struct Builder; }
namespace disaster_damage { struct Manager; }

namespace map_turn {
using Id = std::int32_t;
struct RiverManager;
enum class RiverDirection : Id { northeast, east, southeast, southwest, west, northwest };

struct FloodSettings {
    const world::RandomEvents& world;
    const random_events::Manager& events;
    Id realism;
};

} // namespace map_turn

namespace plot_yield {
using Index = std::int32_t;
struct Rules;

struct Flood {
    Index start, duration, severity;
    bool prevented = false;
    bool operator==(const Flood&) const = default;
};

struct River {
    Index type = -1;
    std::vector<Index> floodplains{};
    std::vector<Flood> floods{};
    std::vector<PlotCoord> edges{}; // Pair of plot indices for each river edge.

    Index id = -1;
    std::vector<Index> plots{};
    std::uint32_t discovering_civ = 0;
    std::string custom_name{};
    std::vector<Index> periods_q8{}, chances_q8{};

    [[nodiscard]] Index GetID() const;
    [[nodiscard]] Index GetType() const;
    [[nodiscard]] Index GetFloods(Index severity) const;
    [[nodiscard]] Index GetNumFloods() const;
    [[nodiscard]] bool IsFloodable() const;
    [[nodiscard]] bool IsPlotInFloodplain(Index plot) const;
    [[nodiscard]] bool IsFlooded(Index turn, Flood* out = nullptr) const;
    void SetFlooded(const Flood& flood, const map_turn::RiverManager& manager);
    void DoTurn(Index turn, const map_turn::RiverManager& manager);

    [[nodiscard]] std::uint32_t GetDiscoveringCiv() const;
    [[nodiscard]] const std::string& GetCustomName() const;
    void SetType(Index);
    void SetDiscoveringCiv(std::uint32_t);
    void SetCustomName(const std::string&);

    [[nodiscard]] const std::vector<Index>& GetPlots() const;
    [[nodiscard]] const std::vector<PlotCoord>& GetEdges() const;
    [[nodiscard]] const std::vector<Index>& GetFloodplains() const;
    [[nodiscard]] const std::vector<Index>& GetFloodPeriods() const;
    [[nodiscard]] bool IsPlotFloodable(Index) const;
    void StoreRiverFloodingData(const map_turn::FloodSettings&);

    using Direction = map_turn::RiverDirection;
    using Manager = map_turn::RiverManager;
    [[nodiscard]] bool IsPlotInRiver(Index plot, const Manager&) const;
    [[nodiscard]] bool ValidatePlotInRiver(Index plot) const;
    [[nodiscard]] bool IsEdgeInRiver(Index plot, Direction, const Manager&) const;
    [[nodiscard]] bool IsEdgeInRiver(Index first, Index second, const Manager&) const;
    [[nodiscard]] Index GetRiverEdgeIndex(Index plot, Direction, const Manager&) const;
    [[nodiscard]] Index GetRiverEdgeIndex(Index first, Index second, const Manager&) const;
    bool InsertEdge(Index plot, Direction, Index position, const Manager&);
    bool InsertEdge(Index first, Index second, Index position, const Manager&);
    bool RemoveEdge(Index first, Index second);
    bool RemoveEdge(Index plot, Direction, const Map&);
    bool AddPlot(Index);
    bool RemovePlot(Index);
    void RebuildPlotList();

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::River::Instance
public:
    // XP2 declaration 0x2de9b90
    ~River();
    // XP2 declaration 0x2de9de0  stock constructor
    River();
    // No separate body
    const GameCore::Map::River::PlotIndexVector & GetRiverPlots() const;
    // No separate body
    int GetPlotCount() const;
    // XP2 declaration 0x2d72510
    GameCore::Map::River::PlotIndexVector & EditPlots();
    // XP2 declaration 0x21d5a00
    const GameCore::Map::River::PlotIndexVector & GetRiverFloodplains() const;
    // XP2 declaration 0x2d61460
    int GetEdgeCount() const;
    // XP2 declaration 0x2de3fa0
    void Read(Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2de3ee0
    void Write(Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x2dea3e0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

} // namespace plot_yield

namespace map_turn {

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
Id choose_river_at_random(std::span<const Id> choices, Random& gameplay);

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

struct RiverDataModel {
    // Instances created by AddRiver have stable addresses. Fixtures can also bind borrowed rows.
    std::vector<plot_yield::River*> rivers{};
    std::vector<std::vector<Id>> plot_river_ids{}, floodplain_river_ids{};
    Id next_id = 0; // Reset advances the first generated ID to one.
    std::vector<std::unique_ptr<plot_yield::River>> owned{};

    void Initialize();
    void ClearRivers();
    [[nodiscard]] std::uint32_t GetNumRivers() const;
    [[nodiscard]] Id GetNumFloodableRivers() const;
    [[nodiscard]] Id GetRiverTypeAtIndex(std::uint32_t) const;
    [[nodiscard]] Id GetRiverIDAtIndex(std::uint32_t) const;
    [[nodiscard]] Id GetRiverIndexByID(Id) const;
    [[nodiscard]] const plot_yield::River* GetRiverByIndex(std::uint32_t) const;
    [[nodiscard]] plot_yield::River* EditRiverByIndex(std::uint32_t);
    [[nodiscard]] plot_yield::River* EditRiverByID(Id);
    [[nodiscard]] const std::vector<Id>& GetRiverIDs(Id plot) const;
    [[nodiscard]] Id GetRiverIDAtEdge(Id plot, RiverDirection, const RiverManager&) const;
    [[nodiscard]] const plot_yield::River* GetRiverAtEdge(Id plot, RiverDirection, const RiverManager&) const;
    [[nodiscard]] plot_yield::River* EditRiverAtEdge(Id plot, RiverDirection, const RiverManager&);
    [[nodiscard]] const std::vector<PlotCoord>* GetRiverEdges(Id type) const;
    [[nodiscard]] const std::vector<PlotCoord>* GetRiverEdgesAtIndex(std::uint32_t) const;
    [[nodiscard]] const std::vector<Id>* GetRiverPlotsAtIndex(std::uint32_t) const;
    [[nodiscard]] const std::vector<Id>* GetFloodplainPlots(Id type) const;
    [[nodiscard]] const std::vector<Id>* GetFloodplainPlotsAtIndex(std::uint32_t) const;
    [[nodiscard]] bool IsRiverInGame(Id type) const;
    [[nodiscard]] std::string GetRiverName(Id type, const RiverNames&) const;
    [[nodiscard]] std::string GetRiverNameString(Id plot, const RiverNames&,
        const std::function<std::string(const std::string&, const std::string&)>& combine) const;
    [[nodiscard]] bool IsPlotFloodable(Id plot) const;
    [[nodiscard]] Id GetFloodPeriod(Id plot, Id minimum_severity) const; // Q8
    [[nodiscard]] bool HasWonderOnFloodplain(const plot_yield::Rules&, Id building, Id river,
        bool operational, Id player, Id& owner) const;
    [[nodiscard]] const plot_yield::River* GetRiverByID(Id id) const;
    [[nodiscard]] std::vector<Id> GetRiverTypes(Id plot) const;
    [[nodiscard]] const plot_yield::River* GetRiver(Id type) const;
    [[nodiscard]] PlotCoord GetFloodplainLocation(Id type, const Map& map) const;
    [[nodiscard]] Id GetNumFloods() const;
    [[nodiscard]] const plot_yield::River* GetRiverInstanceForFloodplain(Id plot) const;
    [[nodiscard]] Id GetRiverForFloodplain(Id plot) const;
    [[nodiscard]] bool CanBeFlooded(Id plot) const;
    [[nodiscard]] Id GetRiverEdgesAtPlot(Id plot) const;
    [[nodiscard]] bool HasDistrictOnFloodplain(const plot_yield::Rules&, Id district, Id river,
        bool operational, Id player, Id& owner) const;
    [[nodiscard]] bool IsFlooded(Id plot, Id turn, plot_yield::Flood* out = nullptr) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::River::RiverDataModel
public:
    // XP2 declaration 0x2de4c00
    RiverDataModel(FAutoArchive & kParentArchive);
    // XP2 declaration 0x2de4d20
    // XP2 declaration 0x2de4dd0
    virtual ~RiverDataModel();  // virtual slot 0
#endif // XP2 scaffold
};

struct RiverManager : RiverDataModel {
    explicit RiverManager(const plot_yield::Rules&, std::vector<plot_yield::River*> initial = {});

    const plot_yield::Rules& rules;
    Reports reports{};
    bool generating = false;
    const Map* parent;
    RiverNames names{};
    std::vector<std::uint32_t> floodplain_features{}; // Feature hashes in Feature_Floodplain.
    std::vector<Prevention> districts{}, buildings{};

    void Initialize(const Map*);
    void Uninitialize();
    void Reset();
    [[nodiscard]] const Map* GetParent() const;
    [[nodiscard]] const RiverDataModel& GetRiverModel() const;
    // Linux XP2 RVA 0x2a13640
    [[nodiscard]] const plot_yield::River* GetRiverInstanceForFloodplain(Id plot) const {
        return GetRiverModel().GetRiverInstanceForFloodplain(plot);
    }
    [[nodiscard]] RiverDataModel& EditRiverModel();
    [[nodiscard]] std::uint32_t GetNumRivers() const;
    [[nodiscard]] Id GetNumFloodableRivers() const;
    [[nodiscard]] const plot_yield::River* GetRiverByIndex(std::uint32_t) const;
    [[nodiscard]] plot_yield::River* EditRiverByID(Id);
    [[nodiscard]] const std::vector<Id>& GetRiverIDs(Id plot) const;
    [[nodiscard]] bool IsPlotInRiverID(Id id, Id plot) const;
    [[nodiscard]] Id GetRiverIDAtEdge(Id plot, RiverDirection) const;
    [[nodiscard]] const plot_yield::River* GetRiverAtEdge(Id plot, RiverDirection) const;
    void InitializeModel();
    plot_yield::River* AddRiver(Id id);
    plot_yield::River* AppendRiver();
    bool RemoveRiver(Id id);
    void InsertRiverEdge(Id first, Id second, Id id, Id position);
    void InsertRiverEdge(Id plot, RiverDirection, Id id, Id position);
    void InsertRiverEdge(PlotCoord first, PlotCoord second, Id id, Id position);
    void AddRiverEdge(Id first, Id second, Id id);
    void AddRiverEdge(Id plot, RiverDirection, Id id);
    void AddRiverEdge(PlotCoord first, PlotCoord second, Id id);
    void AddRiverEdge(PlotCoord plot, RiverDirection, Id id);
    void RemoveRiverEdge(Id first, Id second, Id id);
    void RemoveRiverEdge(Id plot, RiverDirection, Id id);
    void RemoveRiverEdge(PlotCoord first, PlotCoord second, Id id);

    [[nodiscard]] bool IsRiverInGame(Id type) const;
    [[nodiscard]] std::string GetRiverName(Id type) const;
    Id ChooseRiverName(std::uint32_t civilization, Random& gameplay) const;
    void DiscoverRiver(Id plot, std::uint32_t civilization, Random& gameplay);

    [[nodiscard]] Id GetValidFloodplain(Id plot, const terrain::Builder&) const;
    [[nodiscard]] std::vector<Id> GenerateOneFloodplain(const plot_yield::River&, bool reverse,
        Id minimum, Id maximum, const terrain::Builder&) const;
    void GenerateFloodplains(bool reverse, Id minimum, Id maximum, std::vector<Id>* output,
        terrain::Builder&, const FloodSettings&);
    [[nodiscard]] Id HasFloodplainFeature(Id plot) const;
    bool FindFloodplain(const plot_yield::River&, std::vector<Id>& output) const;
    void RestoreFloodplains(const FloodSettings&);
    void OnPostWorldBuilderMapLoad(const FloodSettings&);
    [[nodiscard]] Id GetFloodPreventionDistrict() const;
    [[nodiscard]] Id GetFloodPreventionBuilding() const;
    [[nodiscard]] bool HasWonderOnFloodplain(Id building, Id river, bool operational, Id player, Id& owner) const;
    [[nodiscard]] bool IsFloodplainRevealed(Id type, Id player,
        const std::function<bool(Id, Id)>& is_revealed) const;
    [[nodiscard]] bool AvoidsRandomEvent(Id plot, Id event,
        const std::function<bool(Id, Id)>& model_avoids) const;

    void DoTurn(Id turn);
    void UpdateFloods(Id turn);
    [[nodiscard]] std::vector<Id> GetRiverTypes(Id plot) const;
    void DamageAllStructures(Id type, disaster_damage::Manager&) const;
    [[nodiscard]] const plot_yield::River* GetRiver(Id type) const;
    [[nodiscard]] Id GetRiverForFloodplain(Id plot) const;
    [[nodiscard]] Id GetRiverEdgesAtPlot(Id plot) const;
    [[nodiscard]] bool HasDistrictOnFloodplain(Id district, Id river, bool operational, Id player, Id& owner) const;
    [[nodiscard]] PlotCoord GetFloodplainLocation(Id type) const;
    [[nodiscard]] Id GetNumFloods() const;
    [[nodiscard]] static Id GetDefaultFloodDuration(Id severity);
    void MarkFlooded(Id type, Id severity, Id turn, bool prevented);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::River::Manager
public:
    // XP2 declaration 0x2dea460
    // XP2 declaration 0x2dea490
    virtual ~RiverManager();  // virtual slot 0
    // XP2 declaration 0x2de46c0  stock game-access
    static const GameCore::Map::River::Manager & Get();
    // XP2 declaration 0x2de61f0
    static const GameCore::Map::River::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de6210
    static const GameCore::Map::River::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2de6230  stock game-access
    static GameCore::Map::River::Manager & Edit();
    // XP2 declaration 0x2de6250
    static GameCore::Map::River::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de6270
    static GameCore::Map::River::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2de6290
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2de6300
    static GameCore::Map::River::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // No separate body
    GameCore::XP2::Map::Instance & EditParent();
    // XP2 declaration 0x2de6380
    RiverManager(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de6450
    virtual bool Read(Serialization::IStream & loadFrom, uint uiBlockSize);  // virtual slot 9
    // XP2 declaration 0x2de66e0
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 10
    // XP2 declaration 0x2de8600
    void SendNotification(GameCore::NamedRiverTypes eRiver, GameCore::RandomEventTypes eEvent, bool bMitigated, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // No separate body
    GameCore::Map::River::Instance * EditiverByIndex(uint);
    // No separate body
    const GameCore::Map::River::Instance * GetRiverByID(GameCore::Map::River::RiverID) const;
    // No separate body
    GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint) const;
    // XP2 declaration 0x2d61440
    GameCore::Map::River::Instance * EditRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection);
    // No separate body
    Localization::String GetRiverNameString(int) const;
    // XP2 declaration 0x29efc10
    bool CanBeFlooded(int iPlotIndex) const;
    // No separate body
    bool IsFlooded(int, GameCore::Map::River::Flood *) const;
    // XP2 declaration 0x21d5730
    bool IsPlotFloodable(int plotIndex) const;
    // XP2 declaration 0x21d5750
    GameCore::FixedPoint GetFloodPeriod(int plotIndex, int minSeverity) const;
#endif // XP2 scaffold
};

} // namespace map_turn
} // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>
namespace GameCore::Utilities {
class WeightedVector<GameCore::NamedRiverTypes, 1> {
private:
    /* template argument T = GameCore::NamedRiverTypes */
    /* template argument Nui = 1 */
    struct WeightedElement;
    using ItemVectorType = Types::InlineVector<GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement, 1>;
    using iterator = GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement *;
    using const_iterator = const GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement *;
public:
    // XP2 declaration 0x2dea210
    WeightedVector();
    // XP2 declaration 0x2dea350
    ~WeightedVector();
    // No separate body
    const GameCore::NamedRiverTypes & GetElement(unsigned int) const;
    // No separate body
    int GetWeight(unsigned int) const;
    // No separate body
    void IncreaseWeight(unsigned int, int);
    // No separate body
    void SetWeight(unsigned int, int);
    // No separate body
    int GetTotalWeight();
    // XP2 declaration 0x2dea280
    unsigned int push_back(const GameCore::NamedRiverTypes & element, int iWeight);
    // No separate body
    void clear();
    // No separate body
    void resize(uint);
    // No separate body
    void reserve(uint);
    // XP2 declaration 0x2dea2c0
    int size() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::iterator begin();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::const_iterator begin() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::iterator end();
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::const_iterator end() const;
    // No separate body
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::iterator erase(GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::iterator);
    // No separate body
    void SortItems();
    // No separate body
    void StableSortItems();
    // No separate body
    GameCore::NamedRiverTypes ChooseAbovePercentThreshold(int, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedRiverTypes RemoveAtRandom(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedRiverTypes ChooseByWeight(GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    GameCore::NamedRiverTypes ChooseFromTopChoices(GameCore::IntRange, GameCore::Random::RandomNumberDelegate *, const char *);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
private:
    GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::ItemVectorType m_pItems;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement
namespace GameCore::Utilities {
struct WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement {
public:
    // XP2 declaration 0x2ded0a0
    WeightedElement();
    // XP2 declaration 0x2ded220
    WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement & source);
    // No separate body
    void Read(Serialization::IStream &);
    // No separate body
    void Write(Serialization::OStream &) const;
    // No separate body
    AutoVariableString toString() const;
    GameCore::NamedRiverTypes m_Element;  // offset 0x0
    int m_iWeight;  // offset 0x4
    // No separate body
    bool operator<(const GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement &) const;
};
}
#endif // XP2 scaffold
