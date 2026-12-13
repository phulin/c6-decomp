#pragma once

#include "c6/harvest.hpp"
#include "c6/history.hpp"
#include "c6/player_operations.hpp"
#include "c6/relics.hpp"
#include "c6/unit_operations.hpp"

namespace c6::unit_pillage { struct Route; }
namespace c6::wonders { struct World; }

namespace c6::archaeology {

using initialization::Hash;
using initialization::Id;
using initialization::StartingUnit;
using unit_operations::Registry;
using Unit = player_operations::Archaeology;
using Plot = Map::Plot;
namespace ops = skip_turn;

inline constexpr Hash choose_artifact = 0x6819cf98, archaeology_changed = 0x9d4424f5,
                      dig_promise = 0x1347b09f;

struct AdjustUnitExtractSeaArtifacts {
    bool extract = false;
    bool Initialize(std::optional<bool> argument);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExtractSeaArtifacts
public:
    // XP2 declaration 0x2432f70
    virtual ~AdjustUnitExtractSeaArtifacts();  // virtual slot 0
    // XP2 declaration 0x24b8d10
    AdjustUnitExtractSeaArtifacts();
    // XP2 declaration 0x2357680
    static const char * GetTypeName();
    // XP2 declaration 0x2357690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

using history::Moment;

struct Site {
    Id plot, priority, moment;
    Site(Id, Id, Id);
    [[nodiscard]] static bool HigherPriority(const Site&, const Site&);

#if 0 // XP2 scaffold
// GameCore::Game::TempVectorRecord
public:
    // No separate body
    Site();
#endif // XP2 scaffold
};

struct Record {
    Id type;
    PlotCoord location;
    Id first_player, first_era, second_player, second_era;
    Record(Id, PlotCoord, Id, Id, Id, Id);

#if 0 // XP2 scaffold
// GameCore::Game::ArchaeologicalRecord
public:
    // XP2 declaration 0x2961040
    Record(const GameCore::Game::ArchaeologicalRecord &);
    // XP2 declaration 0x2962670
    Record(GameCore::Game::ArchaeologicalRecord &&);
    // XP2 declaration 0x295ebd0
    Record();
    // XP2 declaration 0x295ec30
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

[[nodiscard]] Id ChooseAtRandom(std::span<const Id> candidates, Random& gameplay);

struct World {
    harvest::World& harvest;
    relics::Culture& culture;
    Id artifact_object;
    std::vector<Record> records{};
    std::map<Id, Hash> plot_override{}; // Plot property 0x311d2410.
    std::map<Hash, Id> work_indices{}; // Great Work type hash to collection index.
    std::function<std::string(const StartingUnit&)> unit_name{};
    std::function<void(Id owner, Hash notice)> notify{};
    std::function<bool(Id plot_owner, Id player)> at_war{};
    std::function<void(Id plot_owner, Id player, Hash promise, Id turn)> add_incursion{};
    std::function<void(Id plot_owner, Id player, Hash promise)> update_promise{};
    std::function<void(StartingUnit&, const Plot&, Id type)> extracted{};
    std::function<relics::Buildings&(Id owner, Hash city)> buildings{};
    std::function<bool(StartingUnit&)> try_hero_artifact{};

    // Borrow the ordered history and live route/landmass data for site generation.
    std::span<const Moment> history{};
    const c6::history::Manager* live_history = nullptr;
    std::span<const unit_pillage::Route> routes{};
    const wonders::World* landmasses = nullptr;
    std::vector<Id> terrain_priority{}, feature_priority{};
    Id land_per_civ = 0, sea_per_civ = 0, max_era = INT32_MAX;
    bool land_generated = false, sea_generated = false;
    std::map<Id, Site> candidates{};
    std::array<Id, 64> usage{};

    void Initialize();
    void Uninitialize();
    void Reset();
    void DoTurn();
    void GenerateLandSites();
    void GenerateNavalSites();
    void GenerateAntiquitySites(bool sea, Id count);
    [[nodiscard]] bool CanHaveAntiquitySite(Id plot, bool land, bool sea) const;
    [[nodiscard]] Id GetAntiquitySitePriority(Id plot) const;
    [[nodiscard]] bool HavePlot(Id plot) const;
    [[nodiscard]] bool HaveAdjacentPlot(Id plot) const;
    [[nodiscard]] bool ClearWithinOneHex(Id plot) const;
    void TrackPlayerUsage(std::span<const Site>, Id count);
    [[nodiscard]] Id GetPlayerCount(Id player) const;
    [[nodiscard]] Id GetBestFakePlayer(Id plot, Id except) const;
    [[nodiscard]] Id GetRandomEra(Id era) const;
    void RecordSite(const Site&, Id land_resource, Id sea_resource);
    bool CreateCustomAntiquitySite(Id type, Id player, PlotCoord);
    void WriteRecord(Id type, PlotCoord, Id player, Id era);
    void WriteRecord(Id type, PlotCoord, Id first_player, Id first_era, Id second_player, Id second_era);
    [[nodiscard]] const std::vector<Record>& GetArchaeologyList() const;
    [[nodiscard]] Id GetObjectAtPlot(Id index) const;
    [[nodiscard]] const std::vector<relics::GreatWork>& GetGreatWorks() const;
    [[nodiscard]] Id FindGreatWork(Hash) const;
    [[nodiscard]] Id AssignArtifactType(const Plot&) const;
    Id AddArtifactToArchaeologist(const StartingUnit&, bool first, Id type);
    [[nodiscard]] Hash GetNextExtractingArchaeologistID(Id owner) const;
    void SetGreatWorkPlayer(Id work, Id player);
    void AddArtifactToBuilding(StartingUnit&);
    [[nodiscard]] player_operations::Artifacts Choices(Id owner, ops::Effects&);

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>
public:
    // XP2 declaration 0x2246c90
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork> &&);
    // XP2 declaration 0x2248ef0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1780
    void clear();
    // XP2 declaration 0x22d8810
    void reserve(uint32_t count);
    // XP2 declaration 0x22d8860
    void push_back(GameCore::Definition::GreatWork * value);
    // XP2 declaration 0x2296430
    c6::archaeology::World::iterator begin();
    // XP2 declaration 0x264cce0
    c6::archaeology::World::const_iterator begin() const;
    // No separate body
    c6::archaeology::World::const_iterator cbegin() const;
    // XP2 declaration 0x2296440
    c6::archaeology::World::iterator end();
    // XP2 declaration 0x264ccf0
    c6::archaeology::World::const_iterator end() const;
    // No separate body
    c6::archaeology::World::const_iterator cend() const;
    // XP2 declaration 0x203b930  stock catalog-lookup
    const GameCore::Definition::GreatWork * At(uint32_t index) const;
    // XP2 declaration 0x22960b0
    const GameCore::Definition::GreatWork * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::GreatWork * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x22d8850  stock catalog-lookup
    uint32_t size() const;
    // XP2 declaration 0x295c690  stock catalog-lookup
    uint32_t GetCount() const;
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Archaeology
public:
    // XP2 declaration 0x29614c0
    // XP2 declaration 0x2961520
    virtual ~World();  // virtual slot 0
    // XP2 declaration 0x295ecb0  stock game-access
    static const GameCore::Game::Archaeology & Get();
    // XP2 declaration 0x295ecd0  stock game-access
    static GameCore::Game::Archaeology & Edit();
    // XP2 declaration 0x295ecf0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x295ed70
    static GameCore::Game::Archaeology * CreateComponent();
    // No separate body
    const GameCore::Game::Instance & GetParent() const;
    // No separate body
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x295ede0  stock constructor
    World();
    // No separate body
    World(const GameCore::Game::Archaeology &);
    // No separate body
    GameCore::Game::Archaeology & operator=(const GameCore::Game::Archaeology &);
    // No separate body
    GameCore::Game::Instance & EditGame();
    // No separate body
    const GameCore::Game::Instance & GetGame() const;
#endif // XP2 scaffold
};

struct ExtractArtifact final : ops::BaseHandler {
    World& world;
    explicit ExtractArtifact(World&);
    static std::unique_ptr<ExtractArtifact> Create(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ExtractArtifact
public:
    // XP2 declaration 0x2d9dd40
    virtual ~ExtractArtifact();  // virtual slot 0
#endif // XP2 scaffold
};

bool Register(Registry&, World&);

} // namespace c6::archaeology
