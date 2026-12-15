#pragma once

#include "GameCore/Game/Component/IInstance.hpp"
#include "AutoVariableString.hpp"
#include "Simulation/Initialization/Types.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace Simulation::UnitPillage { struct Route; }
namespace Simulation::Wonders { struct World; }

namespace Simulation::Archaeology {

using Initialization::Hash;
using Initialization::Id;

using UnitOperations::Registry;
using Unit = GameCore::Unit::Archaeology;
using Plot = GameCore::Map::IInstance::Plot;
namespace ops = SkipTurn;

inline constexpr Hash choose_artifact = 0x6819cf98, archaeology_changed = 0x9d4424f5,
                      dig_promise = 0x1347b09f;

}



namespace Simulation::Archaeology {

struct Site {
    Id plot, priority, moment;
    Site(Id, Id, Id);
    [[nodiscard]] static bool HigherPriority(const Site&, const Site&);

};

}

namespace GameCore::Game {

struct ArchaeologicalRecord {
    Simulation::Archaeology::Id type;
    Simulation::PlotCoord location;
    Simulation::Archaeology::Id first_player, first_era, second_player, second_era;
    ArchaeologicalRecord();
    ArchaeologicalRecord(const ArchaeologicalRecord&);
    ArchaeologicalRecord(ArchaeologicalRecord&&) noexcept;
    ArchaeologicalRecord& operator=(const ArchaeologicalRecord&) = default;
    ArchaeologicalRecord& operator=(ArchaeologicalRecord&&) noexcept = default;
    ArchaeologicalRecord(Simulation::Archaeology::Id, Simulation::PlotCoord, Simulation::Archaeology::Id, Simulation::Archaeology::Id, Simulation::Archaeology::Id, Simulation::Archaeology::Id);

public:
    // XP2 declaration 0x295ec30
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Game

namespace Simulation::Archaeology {

[[nodiscard]] Id ChooseAtRandom(std::span<const Id> candidates, GameCore::Random& gameplay);

using GreatWorks = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>;

}

namespace GameCore::Game {

struct Archaeology final : GameCore::Game::Component::IInstance {
    ~Archaeology() override;
    static const Archaeology* Get(const Simulation::Components::Game&);
    static Archaeology* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Archaeology> CreateComponent(Simulation::Harvest::World&, Simulation::Relics::Culture&,
                                                        Simulation::Archaeology::Id artifact_object);
    Archaeology(Simulation::Harvest::World&, Simulation::Relics::Culture&, Simulation::Archaeology::Id artifact_object);
    const Simulation::Archaeology::GreatWorks* work_definitions = nullptr;
    Simulation::Harvest::World& harvest;
    Simulation::Relics::Culture& culture;
    Simulation::Archaeology::Id artifact_object;
    std::vector<ArchaeologicalRecord> records{};
    std::map<Simulation::Archaeology::Id, Simulation::Archaeology::Hash> plot_override{}; // Plot property 0x311d2410.
    std::map<Simulation::Archaeology::Hash, Simulation::Archaeology::Id> work_indices{}; // Great Work type hash to collection index.
    std::function<std::string(const GameCore::Unit::Instance&)> unit_name{};
    std::function<void(Simulation::Archaeology::Id owner, Simulation::Archaeology::Hash notice)> notify{};
    std::function<bool(Simulation::Archaeology::Id plot_owner, Simulation::Archaeology::Id player)> at_war{};
    std::function<void(Simulation::Archaeology::Id plot_owner, Simulation::Archaeology::Id player, Simulation::Archaeology::Hash promise, Simulation::Archaeology::Id turn)> add_incursion{};
    std::function<void(Simulation::Archaeology::Id plot_owner, Simulation::Archaeology::Id player, Simulation::Archaeology::Hash promise)> update_promise{};
    std::function<void(GameCore::Unit::Instance&, const Simulation::Archaeology::Plot&, Simulation::Archaeology::Id type)> extracted{};
    std::function<Simulation::Relics::Buildings&(Simulation::Archaeology::Id owner, Simulation::Archaeology::Hash city)> buildings{};

    // Borrow the ordered history and live route/landmass data for site generation.
    std::span<const GameCore::Game::History::Moment> history{};
    const GameCore::Game::History::Manager* live_history = nullptr;
    std::span<const Simulation::UnitPillage::Route> routes{};
    const Simulation::Wonders::World* landmasses = nullptr;
    std::vector<Simulation::Archaeology::Id> terrain_priority{}, feature_priority{};
    Simulation::Archaeology::Id land_per_civ = 0, sea_per_civ = 0, max_era = INT32_MAX;
    bool land_generated = false, sea_generated = false;
    std::map<Simulation::Archaeology::Id, Simulation::Archaeology::Site> candidates{};
    std::vector<Simulation::Archaeology::Id> usage{};

    void Initialize(GameCore::Game::IInstance* owner = nullptr) override;
    void Uninitialize() override;
    void Reset();
    void DoTurn() override;
    void GenerateLandSites();
    void GenerateNavalSites();
    void GenerateAntiquitySites(bool sea, Simulation::Archaeology::Id count);
    [[nodiscard]] bool CanHaveAntiquitySite(Simulation::Archaeology::Id plot, bool land, bool sea) const;
    [[nodiscard]] Simulation::Archaeology::Id GetAntiquitySitePriority(Simulation::Archaeology::Id plot) const;
    [[nodiscard]] bool HavePlot(Simulation::Archaeology::Id plot) const;
    [[nodiscard]] bool HaveAdjacentPlot(Simulation::Archaeology::Id plot) const;
    [[nodiscard]] bool ClearWithinOneHex(Simulation::Archaeology::Id plot) const;
    void TrackPlayerUsage(std::span<const Simulation::Archaeology::Site>, Simulation::Archaeology::Id count);
    [[nodiscard]] Simulation::Archaeology::Id GetPlayerCount(Simulation::Archaeology::Id player) const;
    [[nodiscard]] Simulation::Archaeology::Id GetBestFakePlayer(Simulation::Archaeology::Id plot, Simulation::Archaeology::Id except) const;
    [[nodiscard]] Simulation::Archaeology::Id GetRandomEra(Simulation::Archaeology::Id era) const;
    void RecordSite(const Simulation::Archaeology::Site&, Simulation::Archaeology::Id land_resource, Simulation::Archaeology::Id sea_resource);
    bool CreateCustomAntiquitySite(Simulation::Archaeology::Id type, Simulation::Archaeology::Id player, Simulation::PlotCoord);
    void WriteRecord(Simulation::Archaeology::Id type, Simulation::PlotCoord, Simulation::Archaeology::Id player, Simulation::Archaeology::Id era);
    void WriteRecord(Simulation::Archaeology::Id type, Simulation::PlotCoord, Simulation::Archaeology::Id first_player, Simulation::Archaeology::Id first_era, Simulation::Archaeology::Id second_player, Simulation::Archaeology::Id second_era);
    [[nodiscard]] const std::vector<ArchaeologicalRecord>& GetArchaeologyList() const;
    [[nodiscard]] Simulation::Archaeology::Id GetObjectAtPlot(Simulation::Archaeology::Id index) const;
    [[nodiscard]] const std::vector<GreatWork>& GetGreatWorks() const;
    [[nodiscard]] Simulation::Archaeology::Id FindGreatWork(Simulation::Archaeology::Hash) const;
    [[nodiscard]] Simulation::Archaeology::Id AssignArtifactType(const Simulation::Archaeology::Plot&) const;
    Simulation::Archaeology::Id AddArtifactToArchaeologist(const GameCore::Unit::Instance&, bool first, Simulation::Archaeology::Id type);
    [[nodiscard]] Simulation::Archaeology::Hash GetNextExtractingArchaeologistID(Simulation::Archaeology::Id owner) const;
    void SetGreatWorkPlayer(Simulation::Archaeology::Id work, Simulation::Archaeology::Id player);
    void AddArtifactToBuilding(GameCore::Unit::Instance&);
    [[nodiscard]] Simulation::PlayerOperations::Artifacts Choices(Simulation::Archaeology::Id owner, Simulation::SkipTurn::Effects&);

};

} // namespace GameCore::Game

namespace GameCore::Unit::Operations {

struct ExtractArtifact final : BaseHandler {
    GameCore::Game::Archaeology& world;
    explicit ExtractArtifact(GameCore::Game::Archaeology&);
    static std::unique_ptr<ExtractArtifact> Create(GameCore::Game::Archaeology&);
    static Simulation::Archaeology::Hash GetOperationHash();
    static Simulation::Archaeology::Id GetOperationType(const Simulation::UnitOperations::Registry&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~ExtractArtifact() override;
};

} // namespace GameCore::Unit::Operations

namespace Simulation::Archaeology {

bool Register(Registry&, GameCore::Game::Archaeology&);

} // namespace Simulation::Archaeology
