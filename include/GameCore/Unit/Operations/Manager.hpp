#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Game/Component/IInstance.hpp"

#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include <string>

namespace GameCore::Definition { class District; }
namespace Simulation::DisasterDamage { struct Operations; }
namespace Simulation::ApostleOperations { struct Rules; }
namespace GameCore::Game { struct Archaeology; }
namespace Simulation::CleanupOrders { struct World; }
namespace Simulation::CoastalRaid { struct World; }
namespace Simulation::DeployOperations { struct World; }
namespace GameCore::Unit::Upgrade { struct Manager; }
namespace Simulation::MovementOperations { struct Exploration; struct World; }
namespace GameCore::City { struct Placement; }
namespace GameCore::Map::Improvement { struct Builder; }
namespace Simulation::Builder { struct Planting; }
namespace GameCore::Map::Route { struct Builder; }
namespace Simulation::Harvest { struct World; }
namespace Simulation::UnitPillage { struct World; }
namespace Simulation::RestRepair { struct Rules; }
namespace Simulation::ReligiousUnits { struct FoundingRules; struct SpreadRules; }
namespace GameCore::Combat { struct Manager; }
namespace Simulation::TeleportOperations { struct World; }
namespace Simulation::TradeOperations { struct World; }
namespace Simulation::CultureOperations { struct Tourism; }
namespace GameCore::Rules::Espionage::Shared { struct Instance; }
namespace Simulation::ReligiousActions { struct Rules; }

namespace Simulation::UnitOperations {

namespace ops = SkipTurn;
using Hash = std::uint32_t;
using Id = std::int32_t;

// The supplied scalar values preserve the 32 bits returned by the typed map.
namespace Key {
inline constexpr Hash flags = 0xc65a8ea6, directive = 0x7d835547, modifiers = 0x97b20a17,
                      x = 0x53777b05, y = 0x4a6c4a44, improvement = 0xcbcb6fb5;
}

[[nodiscard]] bool IsIndex(Hash value);

}

namespace GameCore::Definition {

struct UnitOperation {
    Simulation::UnitOperations::Hash hash;
    bool hold_cycling = false;
    Simulation::UnitOperations::Hash index = 0;
    bool offensive = false;
    std::string operation_type{};
    const GameCore::Definition::District* target_district{};
    Simulation::UnitOperations::Id base_probability{}, level_change{}, enemy_change{}, enemy_level_change{};

    // Linux XP2 RVA 0x20b3dd0
    [[nodiscard]] const GameCore::Definition::District* GetTargetDistrictReference() const { return target_district; }
    // Linux XP2 RVA 0x20b4050
    [[nodiscard]] const char* GetTypeName() const { return operation_type.c_str(); }
    // Linux XP2 RVA 0x2704a30
    [[nodiscard]] const char* GetOperationType() const { return operation_type.c_str(); }
    // Linux XP2 RVA 0x2bea350
    [[nodiscard]] Simulation::UnitOperations::Id GetBaseProbability() const { return base_probability; }
    // Linux XP2 RVA 0x2bea360
    [[nodiscard]] Simulation::UnitOperations::Id GetLevelProbChange() const { return level_change; }
    // Linux XP2 RVA 0x2bea3a0
    [[nodiscard]] Simulation::UnitOperations::Id GetEnemyProbChange() const { return enemy_change; }
    // Linux XP2 RVA 0x2bea3b0
    [[nodiscard]] Simulation::UnitOperations::Id GetEnemyLevelProbChange() const { return enemy_level_change; }
    // Linux XP2 RVA 0x2c60f70
    [[nodiscard]] Simulation::UnitOperations::Hash GetOperationTypeHash() const { return hash; }
    [[nodiscard]] bool IsOffensive() const;
    [[nodiscard]] Simulation::UnitOperations::Hash GetCollectionIndex() const;
    [[nodiscard]] Simulation::UnitOperations::Hash GetTypeHash() const;
    [[nodiscard]] bool IsHoldCycling() const;

public:
    void SetCategoryInUI(const char* value);
    void SetDescription(const char* value);
    void SetDisabledHelp(const char* value);
    void SetHelp(const char* value);
    void SetHotkeyId(const char* value);
    void SetIcon(const char* value);
    void SetInterfaceMode(const char* value);
    void SetOperationType(const char* value);
    void SetPrereqCivic(const char* value);
    void SetPrereqTech(const char* value);
    void SetSound(const char* value);
    void SetTargetDistrict(const char* value);
    // XP2 declaration 0x2275be0
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetBaseProbability(std::int32_t value);
    void SetEnemyLevelProbChange(std::int32_t value);
    void SetEnemyProbChange(std::int32_t value);
    void SetIsHoldCycling(bool value);
    void SetLevelProbChange(std::int32_t value);
    void SetIsOffensive(bool value);
    void SetTurns(std::int32_t value);
    void SetIsVisibleInUI(bool value);
    // XP2 declaration 0x22816d0
    // XP2 declaration 0x2281770
    void Destruct();
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    std::int32_t GetDatabaseRowId() const;
    const GameCore::Definition::Civic* prereq_civic_reference{};
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    const GameCore::Definition::Technology* prereq_tech_reference{};
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    void SetTargetDistrictReference(const GameCore::Definition::District * targetDistrictReference);
    const char* GetDescription() const;

    std::int32_t database_row_id{};
    std::optional<std::string> category_in_ui{};
    std::string description{};
    std::optional<std::string> disabled_help{};
    std::optional<std::string> help{};
    std::optional<std::string> hotkey_id{};
    std::string icon{};
    std::optional<std::string> interface_mode{};
    std::optional<std::string> prereq_civic{};
    std::optional<std::string> prereq_tech{};
    std::optional<std::string> sound{};
    std::optional<std::string> target_district_name{};
    std::int32_t turns{};
    bool visible_in_ui{};
};

} // namespace GameCore::Definition

namespace Simulation::UnitOperations {

// Load the rows in collection order. The second index is sorted by hash.
class Definitions {
public:
    explicit Definitions(std::vector<GameCore::Definition::UnitOperation> rows);
    [[nodiscard]] Hash size() const;
    // Linux XP2 RVA 0x20e9bc0
    [[nodiscard]] Hash GetCount() const { return size(); }
    [[nodiscard]] const GameCore::Definition::UnitOperation* At(Hash index) const;
    [[nodiscard]] const GameCore::Definition::UnitOperation* Find(Hash value) const;
    [[nodiscard]] Hash FindIndex(Hash value) const;
private:
    std::vector<GameCore::Definition::UnitOperation> rows;
    std::vector<Hash> by_hash;

};

struct Disabled {
    std::reference_wrapper<const Definitions> definitions;
    std::vector<bool> values;
    [[nodiscard]] bool IsValidIndex(Hash index) const;
    [[nodiscard]] bool IsOperationDisabled(Id value) const;
    void SetOperationDisabled(Id value, bool disabled);

};

}

namespace GameCore::SharedParameters {

struct SingleLocation final : Simulation::SkipTurn::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    [[nodiscard]] Simulation::PlotCoord AsLocation() const;
    void SetAsLocation(Simulation::UnitOperations::Id x, Simulation::UnitOperations::Id y);
    bool Read(const Simulation::UnitOperations::Arguments&) override;
    static bool Read(const Simulation::UnitOperations::Arguments&, Simulation::UnitOperations::Hash key_x, Simulation::UnitOperations::Hash key_y, Simulation::PlotCoord&);

public:
    // XP2 declaration 0x2d51df0
    // DWARF: virtual AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2d52030
    void Destruct();
    // XP2 declaration 0x2d7e580
    static void Construct();
};

} // namespace GameCore::SharedParameters

namespace Simulation::UnitOperations {

struct Improvements {
    const GameCore::Map::Improvement::Builder& world;
    [[nodiscard]] Id GetTypeIndex(Hash value) const;
    [[nodiscard]] Id GetIndex(Hash value) const;
};

struct BuildParameters final : ops::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    Improvements definitions;
    explicit BuildParameters(const GameCore::Map::Improvement::Builder&);
    ~BuildParameters() override;
    std::string toString() const;
    bool Write(::Data::TypedVariantMap&) const;
    bool Read(const Arguments&) override;

};

struct PillageParameters final : ops::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    Improvements definitions;
    explicit PillageParameters(const GameCore::Map::Improvement::Builder&);
    ~PillageParameters() override;
    std::string toString() const;
    bool Read(const Arguments&) override;

};

struct RepairParameters final : ops::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    Improvements definitions;
    explicit RepairParameters(const GameCore::Map::Improvement::Builder&);
    ~RepairParameters() override;
    std::string toString() const;
    bool Read(const Arguments&) override;

};

// Optional dependencies of the reconstructed handlers. All are borrowed.
struct Worlds {
    GameCore::City::Placement* cities = nullptr;
    ReligiousUnits::FoundingRules* founding = nullptr;
    ReligiousUnits::SpreadRules* spread = nullptr;
    GameCore::Map::Improvement::Builder* build = nullptr;
    Harvest::World* harvest = nullptr;
    const RestRepair::Rules* rest = nullptr;
    UnitPillage::World* pillage = nullptr;
    const MovementOperations::World* movement = nullptr;
    Builder::Planting* planting = nullptr;
    GameCore::Map::Route::Builder* routes = nullptr;
    ApostleOperations::Rules* apostles = nullptr;
    std::function<GameCore::Unit::Upgrade::Manager&(Id owner)> upgrades{};
    GameCore::Combat::Manager* ranged = nullptr;
    const TeleportOperations::World* teleport = nullptr;
    TradeOperations::World* trade = nullptr;
    CultureOperations::Tourism* culture = nullptr;
    GameCore::Rules::Espionage::Shared::Instance* spies = nullptr;
    ReligiousActions::Rules* religious = nullptr;
    GameCore::Game::Archaeology* archaeology = nullptr;
    CoastalRaid::World* coastal_raid = nullptr;
    CleanupOrders::World* cleanup = nullptr;
    const DeployOperations::World* deploy = nullptr;
    const MovementOperations::Exploration* exploration = nullptr;
    DisasterDamage::Operations* disasters = nullptr;
    // Called for unavailable handlers in registration order. The flag marks
    // the second registration of the same hash in the XP2 startup pass.
    std::function<std::unique_ptr<GameCore::Unit::Operations::BaseHandler>(Hash, bool replacement)> factory{};
};

// Shared portion of Unit::Operations::Manager. The existing per-unit Manager
// borrows these registrations through Context.
class Registry : public GameCore::Game::Component::IInstance {
public:
    static const Registry* Get(const Components::Game&);
    static Registry* Edit(Components::Game&);

    static void RegisterComponent(Components::Game&, const char*, Components::Factory);
    static std::unique_ptr<Registry> CreateComponent(const Definitions&);
    static std::unique_ptr<Registry> CreateComponent(Definitions&&) = delete;
    explicit Registry(const Definitions&);
    ~Registry() override;
    Registry(Definitions&&) = delete;
    void Initialize(GameCore::Game::IInstance* = nullptr) override;
    void Uninitialize() override;
    void Reset();
    bool Register(std::unique_ptr<GameCore::Unit::Operations::BaseHandler>);

    [[nodiscard]] GameCore::Unit::Operations::BaseHandler* GetHandler(Id value);
    [[nodiscard]] const GameCore::Unit::Operations::BaseHandler* GetHandler(Id value) const;
    [[nodiscard]] GameCore::Unit::Operations::BaseHandler* GetHandlerFromHash(Hash);
    [[nodiscard]] const GameCore::Unit::Operations::BaseHandler* GetHandlerFromHash(Hash) const;
    [[nodiscard]] Id GetHandlerIDFromHash(Hash) const;
    [[nodiscard]] Hash GetHandlerHash(Id value) const;
    [[nodiscard]] bool MakeRequest(Hash, const Arguments&, ops::Request&) const;
    [[nodiscard]] std::shared_ptr<ops::Parameters> MakeParameters(Id value) const;
    [[nodiscard]] bool HoldCycling(const GameCore::Unit::Operations::Manager&) const;
    [[nodiscard]] Id GetTimeToComplete(Id index, const GameCore::Unit::Operations::Manager&) const;

    // Local integration. Bind after the final registration and keep the
    // registry and handler set stable while contexts borrow them.
    // XP2 startup retains IDs for unbound operations. The standalone helper
    // only installs handlers with a world or a supplied implementation.
    void RegisterXP2(const Worlds& = {}, GameCore::Unit::Upgrade::Manager* upgrades = nullptr);
    void RegisterAvailable(const Worlds& = {});
    void Bind(ops::Context&) const;
    [[nodiscard]] std::size_t SlotCount() const { return handlers.size(); }
private:
    const Definitions& definitions;
    std::vector<std::unique_ptr<GameCore::Unit::Operations::BaseHandler>> handlers;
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
    void PutInBufferBody(std::ostream&, const GameCore::Messages::UnitOperation&) const;
    void SetFromBufferBody(std::istream&, GameCore::Messages::UnitOperation&) const;
    void WriteQueue(std::ostream&, const std::vector<GameCore::Unit::Operations::Node>&) const;
    void ReadQueue(std::istream&, std::vector<GameCore::Unit::Operations::Node>&) const;
};

// The result map stays with the caller. Reports preserve the reason and
// substitution argument for a localization layer outside the simulation.
struct Results {
    struct Report {
        enum class Reason { goody_hut, formation, danger, promotion, foreign_disaster, no_disaster, no_sacrifice };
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
struct PreviewHandler : GameCore::Unit::Operations::BaseHandler {
    using GameCore::Unit::Operations::BaseHandler::BaseHandler;
    bool CanStart(const GameCore::Unit::Operations::Manager& actor, const ops::Operation& order,
                  std::optional<PlotCoord> plot, bool visible_only) const final {
        return CanStart(actor, order, plot, visible_only, nullptr);
    }
    bool CanStart(const GameCore::Unit::Operations::Manager&, const ops::Operation&, std::optional<PlotCoord>,
                  bool, Results*) const override = 0;
};

struct Cache {
    const Registry& registry;
    std::function<bool(Id)> turn_active;
    std::function<void(const GameCore::Messages::UnitOperation&)> broadcast;
    std::function<GameCore::Unit::Operations::Manager*(Id, Simulation::Movement::Id)> find;
    std::function<void(bool acquire)> game_core_lock{};

    [[nodiscard]] bool CanStartOperation(Id owner, Simulation::Movement::Id unit, Hash, std::optional<PlotCoord>,
                                         const Arguments&, bool visible_only, Results* = nullptr) const;
    void RequestOperation(Id owner, Simulation::Movement::Id unit, Hash, const Arguments&) const;
};

}

namespace GameCore::Exports {

struct UnitOperations {
    const Simulation::UnitOperations::Cache& cache;
    [[nodiscard]] bool CanStart(Simulation::UnitOperations::Id owner, Simulation::Movement::Id unit, Simulation::UnitOperations::Hash, const Simulation::UnitOperations::Arguments&, bool visible_only,
                                Simulation::UnitOperations::Results* = nullptr) const;
    void Request(Simulation::UnitOperations::Id owner, Simulation::Movement::Id unit, Simulation::UnitOperations::Hash, const Simulation::UnitOperations::Arguments&) const;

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

} // namespace GameCore::Exports

namespace Simulation::UnitOperations {

void RequestUnitOperation(const Cache&, Id owner, Simulation::Movement::Id unit, Hash, const Arguments&);

} // namespace Simulation::UnitOperations
