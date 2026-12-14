#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

#include "c6/components/game_components.hpp"

#include "c6/skip_turn/skip_turn.hpp"
#include <string>

namespace GameCore::Definition { class District; }

namespace c6::apostle_operations { struct Rules; }
namespace c6::archaeology { struct World; }
namespace c6::cleanup_orders { struct World; }
namespace c6::coastal_raid { struct World; }
namespace c6::deploy_operations { struct World; }
namespace c6::unit_upgrade { struct Manager; }
namespace c6::movement_operations { struct Exploration; struct World; }
namespace c6::found_city { struct World; }
namespace c6::builder { struct World; struct Planting; struct Routes; }
namespace c6::harvest { struct World; }
namespace c6::unit_pillage { struct World; }
namespace c6::rest_repair { struct Rules; }
namespace c6::religious_units { struct FoundingRules; struct SpreadRules; }

namespace c6::ranged_operations { struct World; }
namespace c6::teleport_operations { struct World; }
namespace c6::trade_operations { struct World; }
namespace c6::culture_operations { struct Tourism; }
namespace c6::spy_operations { struct World; }
namespace c6::religious_actions { struct Rules; }

namespace c6::unit_operations {

namespace ops = skip_turn;
using Hash = std::uint32_t;
using Id = std::int32_t;

// The supplied scalar values preserve the 32 bits returned by the typed map.
namespace key {
inline constexpr Hash flags = 0xc65a8ea6, directive = 0x7d835547, modifiers = 0x97b20a17,
                      x = 0x53777b05, y = 0x4a6c4a44, improvement = 0xcbcb6fb5;
}

[[nodiscard]] bool IsIndex(Hash value);

struct Definition {
    Hash hash;
    bool hold_cycling = false;
    Hash index = 0;
    bool offensive = false;
    std::string operation_type{};
    const GameCore::Definition::District* target_district{};
    Id base_probability{}, level_change{}, enemy_change{}, enemy_level_change{};

    // Linux XP2 RVA 0x20b3dd0
    [[nodiscard]] const GameCore::Definition::District* GetTargetDistrictReference() const { return target_district; }
    // Linux XP2 RVA 0x20b4050
    [[nodiscard]] const char* GetTypeName() const { return operation_type.c_str(); }
    // Linux XP2 RVA 0x2704a30
    [[nodiscard]] const char* GetOperationType() const { return operation_type.c_str(); }
    // Linux XP2 RVA 0x2bea350
    [[nodiscard]] Id GetBaseProbability() const { return base_probability; }
    // Linux XP2 RVA 0x2bea360
    [[nodiscard]] Id GetLevelProbChange() const { return level_change; }
    // Linux XP2 RVA 0x2bea3a0
    [[nodiscard]] Id GetEnemyProbChange() const { return enemy_change; }
    // Linux XP2 RVA 0x2bea3b0
    [[nodiscard]] Id GetEnemyLevelProbChange() const { return enemy_level_change; }
    // Linux XP2 RVA 0x2c60f70
    [[nodiscard]] Hash GetOperationTypeHash() const { return hash; }
    [[nodiscard]] bool IsOffensive() const;
    [[nodiscard]] Hash GetCollectionIndex() const;
    [[nodiscard]] Hash GetTypeHash() const;
    [[nodiscard]] bool IsHoldCycling() const;

public:
    // XP2 declaration 0x221cfe0
    void SetCategoryInUI(const char * categoryInUI);
    // XP2 declaration 0x221d040
    void SetDescription(const char * description);
    // XP2 declaration 0x221d060
    void SetDisabledHelp(const char * disabledHelp);
    // XP2 declaration 0x221d0c0
    void SetHelp(const char * help);
    // XP2 declaration 0x221d120
    void SetHotkeyId(const char * hotkeyId);
    // XP2 declaration 0x221d180
    void SetIcon(const char * icon);
    // XP2 declaration 0x221d1a0
    void SetInterfaceMode(const char * interfaceMode);
    // XP2 declaration 0x221d210
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x221d250
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x221d2c0
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x221d330
    void SetSound(const char * sound);
    // XP2 declaration 0x221d3a0
    void SetTargetDistrict(const char * targetDistrict);
    // XP2 declaration 0x2275be0
    static void Construct();
    // XP2 declaration 0x2275d90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2275da0
    void SetBaseProbability(int32_t baseProbability);
    // XP2 declaration 0x2275db0
    void SetEnemyLevelProbChange(int32_t enemyLevelProbChange);
    // XP2 declaration 0x2275dc0
    void SetEnemyProbChange(int32_t enemyProbChange);
    // XP2 declaration 0x2275dd0
    void SetIsHoldCycling(bool holdCycling);
    // XP2 declaration 0x2275df0
    void SetLevelProbChange(int32_t levelProbChange);
    // XP2 declaration 0x2275e00
    void SetIsOffensive(bool offensive);
    // XP2 declaration 0x2275e20
    void SetTurns(int32_t turns);
    // XP2 declaration 0x2275e30
    void SetIsVisibleInUI(bool visibleInUI);
    // XP2 declaration 0x22816d0
    // XP2 declaration 0x2281770
    void Destruct();
    // XP2 declaration 0x2313ed0
    void SetCollectionIndex(uint32_t index);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2324e50
    int32_t GetDatabaseRowId() const;
    const GameCore::Definition::Civic* prereq_civic_reference{};
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    const GameCore::Definition::Technology* prereq_tech_reference{};
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    void SetTargetDistrictReference(const GameCore::Definition::District * targetDistrictReference);
    // XP2 declaration 0x295c910
    const char * GetDescription() const;
};

// Load the rows in collection order. The second index is sorted by hash.
class Definitions {
public:
    explicit Definitions(std::vector<Definition> rows);
    [[nodiscard]] Hash size() const;
    // Linux XP2 RVA 0x20e9bc0
    [[nodiscard]] Hash GetCount() const { return size(); }
    [[nodiscard]] const Definition* At(Hash index) const;
    [[nodiscard]] const Definition* Find(Hash value) const;
    [[nodiscard]] Hash FindIndex(Hash value) const;
private:
    std::vector<Definition> rows;
    std::vector<Hash> by_hash;

};

struct Disabled {
    std::reference_wrapper<const Definitions> definitions;
    std::vector<bool> values;
    [[nodiscard]] bool IsValidIndex(Hash index) const;
    [[nodiscard]] bool IsOperationDisabled(Id value) const;
    void SetOperationDisabled(Id value, bool disabled);

};

struct SingleLocation final : ops::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    [[nodiscard]] PlotCoord AsLocation() const;
    void SetAsLocation(Id x, Id y);
    bool Read(const Arguments&) override;
    static bool Read(const Arguments&, Hash key_x, Hash key_y, PlotCoord&);

public:
    // XP2 declaration 0x2d51df0
    // DWARF: virtual AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2d52030
    void Destruct();
    // XP2 declaration 0x2d7e580
    static void Construct();
};

struct Improvements {
    const builder::World& world;
    [[nodiscard]] Id GetTypeIndex(Hash value) const;
    [[nodiscard]] Id GetIndex(Hash value) const;
};

struct BuildParameters final : ops::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    Improvements definitions;
    explicit BuildParameters(const builder::World& world) : definitions{world} {}
    bool Write(::Data::TypedVariantMap&) const;
    bool Read(const Arguments&) override;

};

struct PillageParameters final : ops::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    Improvements definitions;
    explicit PillageParameters(const builder::World& world) : definitions{world} {}
    bool Read(const Arguments&) override;

};

struct RepairParameters final : ops::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    Improvements definitions;
    explicit RepairParameters(const builder::World& world) : definitions{world} {}
    bool Read(const Arguments&) override;

};

// Optional dependencies of the reconstructed handlers. All are borrowed.
struct Worlds {
    found_city::World* cities = nullptr;
    religious_units::FoundingRules* founding = nullptr;
    religious_units::SpreadRules* spread = nullptr;
    builder::World* build = nullptr;
    harvest::World* harvest = nullptr;
    const rest_repair::Rules* rest = nullptr;
    unit_pillage::World* pillage = nullptr;
    const movement_operations::World* movement = nullptr;
    builder::Planting* planting = nullptr;
    builder::Routes* routes = nullptr;
    apostle_operations::Rules* apostles = nullptr;
    std::function<unit_upgrade::Manager&(Id owner)> upgrades{};
    ranged_operations::World* ranged = nullptr;
    const teleport_operations::World* teleport = nullptr;
    trade_operations::World* trade = nullptr;
    culture_operations::Tourism* culture = nullptr;
    spy_operations::World* spies = nullptr;
    religious_actions::Rules* religious = nullptr;
    archaeology::World* archaeology = nullptr;
    coastal_raid::World* coastal_raid = nullptr;
    cleanup_orders::World* cleanup = nullptr;
    const deploy_operations::World* deploy = nullptr;
    const movement_operations::Exploration* exploration = nullptr;
    // Called for unavailable handlers in registration order. The flag marks
    // the second registration of the same hash in the XP2 startup pass.
    std::function<std::unique_ptr<ops::BaseHandler>(Hash, bool replacement)> factory{};
};

// Shared portion of Unit::Operations::Manager. The existing per-unit Manager
// borrows these registrations through Context.
class Registry : public components::Component {
public:
    static const Registry* Get(const components::Game&);
    static Registry* Edit(components::Game&);

    explicit Registry(const Definitions&);
    Registry(Definitions&&) = delete;
    void Initialize() override;
    void Uninitialize() override;
    void Reset();
    bool Register(std::unique_ptr<ops::BaseHandler>);

    [[nodiscard]] ops::BaseHandler* GetHandler(Id value);
    [[nodiscard]] const ops::BaseHandler* GetHandler(Id value) const;
    [[nodiscard]] ops::BaseHandler* GetHandlerFromHash(Hash);
    [[nodiscard]] const ops::BaseHandler* GetHandlerFromHash(Hash) const;
    [[nodiscard]] Id GetHandlerIDFromHash(Hash) const;
    [[nodiscard]] Hash GetHandlerHash(Id value) const;
    [[nodiscard]] bool MakeRequest(Hash, const Arguments&, ops::Request&) const;
    [[nodiscard]] std::shared_ptr<ops::Parameters> MakeParameters(Id value) const;
    [[nodiscard]] bool HoldCycling(const ops::Manager&) const;
    [[nodiscard]] Id GetTimeToComplete(Id index, const ops::Manager&) const;

    // Local integration. Bind after the final registration and keep the
    // registry and handler set stable while contexts borrow them.
    // XP2 startup retains IDs for unbound operations. The standalone helper
    // only installs handlers with a world or a supplied implementation.
    void RegisterXP2(const Worlds& = {});
    void RegisterAvailable(const Worlds& = {});
    void Bind(ops::Context&) const;
    [[nodiscard]] std::size_t SlotCount() const { return handlers.size(); }
private:
    const Definitions& definitions;
    std::vector<std::unique_ptr<ops::BaseHandler>> handlers;
    std::map<Hash, Id> ids;
};

struct Codec {
    const Registry& registry;
    static void WriteType(std::ostream&, Id);
    static Id ReadType(std::istream&);
    static void WriteDirective(std::ostream&, Id);
    static Id ReadDirective(std::istream&);
    static void WriteMode(std::ostream&, ops::InsertMode);
    static ops::InsertMode ReadMode(std::istream&);
    static void WriteRequest(std::ostream&, const ops::Request&);
    void ReadRequest(std::istream&, ops::Request&) const;
    void PutInBufferBody(std::ostream&, const ops::UnitOperation&) const;
    void SetFromBufferBody(std::istream&, ops::UnitOperation&) const;
    void WriteQueue(std::ostream&, const std::vector<ops::Node>&) const;
    void ReadQueue(std::istream&, std::vector<ops::Node>&) const;
};

// The result map stays with the caller. Reports preserve the reason and
// substitution argument for a localization layer outside the simulation.
struct Results {
    struct Report {
        enum class Reason { goody_hut, formation, danger, promotion };
        Reason reason;
        Id improvement = -1;
        bool operator==(const Report&) const = default;
    };
    std::map<Hash, Id> scalars{};
    std::map<Hash, std::vector<Hash>> arrays{};
    std::map<Hash, std::vector<Report>> reports{};
    bool operator==(const Results&) const = default;
};

// Keep calls through the four-argument handler interface equivalent to
// passing null, including direct calls through a base pointer.
struct PreviewHandler : ops::BaseHandler {
    using BaseHandler::BaseHandler;
    bool CanStart(const ops::Manager& actor, const ops::Operation& order,
                  std::optional<PlotCoord> plot, bool visible_only) const final {
        return CanStart(actor, order, plot, visible_only, nullptr);
    }
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>,
                  bool, Results*) const override = 0;
};

struct Cache {
    const Registry& registry;
    std::function<bool(Id)> turn_active;
    std::function<void(const ops::UnitOperation&)> broadcast;
    std::function<ops::Manager*(Id, movement::Id)> find;
    std::function<void(bool acquire)> game_core_lock{};

    [[nodiscard]] bool CanStartOperation(Id owner, movement::Id unit, Hash, std::optional<PlotCoord>,
                                         const Arguments&, bool visible_only, Results* = nullptr) const;
    void RequestOperation(Id owner, movement::Id unit, Hash, const Arguments&) const;
};

struct UnitOperations {
    const Cache& cache;
    [[nodiscard]] bool CanStart(Id owner, movement::Id unit, Hash, const Arguments&, bool visible_only,
                                Results* = nullptr) const;
    void Request(Id owner, movement::Id unit, Hash, const Arguments&) const;

public:
    // XP2 declaration 0x2c94280
    static void Deallocate(void * p);
    // XP2 declaration 0x2c94290
    static void* Allocate(size_t bytes);
    // XP2 declaration 0x2c942a0
    static void Construct();
    // XP2 declaration 0x2c942c0
    void Destruct();
    // XP2 declaration 0x2c942d0
    void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c94330
    void Destroy();
    // XP2 declaration 0x2c943a0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c943b0
    unsigned int DecrementReference();
};

void RequestUnitOperation(const Cache&, Id owner, movement::Id unit, Hash, const Arguments&);

} // namespace c6::unit_operations
