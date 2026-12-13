#pragma once

#include "c6/espionage.hpp"
#include "c6/unit_operations.hpp"

namespace c6 {
struct UnitStart;
namespace contact { struct Manager; }
namespace found_city { struct Record; }
namespace teleport_operations { struct World; }
}

namespace c6::spy_operations {

namespace ops = skip_turn;
using unit_operations::Hash;
using unit_operations::Id;
using unit_operations::Registry;

struct Types {
    const unit_operations::Definitions& definitions;
    // Turns column in the same collection order as the operation registry.
    std::vector<Id> turns;
    [[nodiscard]] Id GetTypeIndex(Hash) const;
    [[nodiscard]] Id GetIndex(Hash) const;
    [[nodiscard]] Id GetTurns(Hash index) const;
};

struct Reduction {
    Id operation, amount;
    bool operator==(const Reduction&) const = default;
};

// The operation index is owned by the starting unit's live operation queue.
struct UnitEspionage {
    SpyUnit& spy;
    const Types& types;
    std::vector<Reduction> reductions{};
    Id end_turn = 0;
    PlotCoord destination{-9999, -9999};
    Id escape_route = -1, stolen_boost = -1, gold = 0, great_work = -1;
    bool escaping = false;

    void SetOperation(Hash);
    void AddEspionageTimeReduction(Hash, Id);
    void RemoveEspionageTimeReduction(Hash, Id);
    [[nodiscard]] Id GetEspionageTimeReduction(Hash) const;
    void SetOperationEndTurn(Id);
    [[nodiscard]] Id GetOperationEndTurn() const;
    void SetOperationEndDestination(PlotCoord);
    [[nodiscard]] PlotCoord GetOperationEndDestination() const;
    void SetIsEscaping(bool);
    [[nodiscard]] bool IsEscapingSpy() const;
    void SetEscapeRoute(Id);
    [[nodiscard]] Id GetEscapeRoute() const;
    void ChangeSiphonedGold(Id);
    [[nodiscard]] Id GetSiphonedGold() const;
    void SetStolenBoost(Id);
    [[nodiscard]] Id GetStolenBoost() const;
    void SetStolenGreatWork(Id);
    [[nodiscard]] Id GetStolenGreatWork() const;
};

struct World {
    const teleport_operations::World& placement;
    contact::Manager& contacts;
    const Types& types;
    const Registry& registry;
    Id dominance_reduction, duration_multiplier;
    std::map<Id, PlayerEspionage&> players{};
    std::map<Id, std::map<Hash, UnitEspionage>> units{};
    // Called only when a deployed spy's plot has lost its owning city.
    std::function<void(Hash operation, ops::Manager&)> kill{};

    void BindVisibility() const;
    [[nodiscard]] UnitEspionage& unit(const ops::Manager&);
    [[nodiscard]] Id GetSpyingOnLevel(Id player, Id target) const;
    [[nodiscard]] Id GetSpyNameIndex(Id player, Id target) const;
    [[nodiscard]] bool DoesPlayerHaveMissionUnderwayAt(Id player, Id operation, PlotCoord) const;
    [[nodiscard]] bool IsCityCenterContaminated(const found_city::Record*) const;
    [[nodiscard]] Id GetTimeToComplete(Hash, const ops::Manager&) const;
    void JumpToCityCenter(ops::Manager&, Hash operation) const;
    void ResetSpyData(ops::Manager&);
    void AbortMission(Hash operation, ops::Manager&);
};

// Connect the two active handlers to UnitStart, preserving the previous fallback.
void BindTurnStart(UnitStart&);
void PopFront(std::vector<ops::Node>&);

struct SpyBaseHandler : ops::BaseHandler {
    World& world;
    SpyBaseHandler(World&, Hash);
    using ops::BaseHandler::CanStart;
    // The native handler also accepts a null actor in a query.
    bool CanStart(const ops::Manager*, const ops::Operation&, std::optional<PlotCoord>, bool) const;
    virtual bool TurnStartCheck(ops::Manager*) const = 0;
    virtual void ResolveOperation(ops::Manager&) const = 0;
};

struct SpyGainSources : SpyBaseHandler {
    explicit SpyGainSources(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyGainSources> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    void ResolveOperation(ops::Manager&) const override;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;
};

struct SpyListeningPost : SpyBaseHandler {
    explicit SpyListeningPost(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyListeningPost> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;
    bool Update(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool CheckComplete(ops::Manager&, const ops::Node&, ops::ProcessingData&) const override;
    bool TurnStartCheck(ops::Manager*) const override;
    Id GetTimeToComplete(const ops::Manager&) const override;
    void ResolveOperation(ops::Manager&) const override;
    bool Deactivate(ops::Manager&, const ops::Node&) const override;
};

namespace xp1 {
struct SpyGainSources final : spy_operations::SpyGainSources {
    explicit SpyGainSources(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyGainSources> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
};

struct SpyListeningPost final : spy_operations::SpyListeningPost {
    explicit SpyListeningPost(World&);
    static Hash GetOperationHash();
    static Id GetOperationType(const Registry&);
    static std::unique_ptr<SpyListeningPost> Create(World&);
    static bool Register(Registry&, World&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
};
} // namespace xp1
} // namespace c6::spy_operations
