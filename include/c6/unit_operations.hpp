#pragma once

#include "c6/game_components.hpp"

#include "c6/skip_turn.hpp"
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

#if 0 // XP2 scaffold
// GameCore::Definition::UnitOperation
public:
    // XP2 declaration 0x2275be0
    Definition();
    // XP2 declaration 0x22816d0
    // XP2 declaration 0x2281770
    virtual ~Definition();  // virtual slot 0
    // No separate body
    Definition(const GameCore::Definition::UnitOperation &);
    // No separate body
    Definition(GameCore::Definition::UnitOperation &&);
    // No separate body
    GameCore::Definition::UnitOperation & operator=(const GameCore::Definition::UnitOperation &);
    // No separate body
    GameCore::Definition::UnitOperation & operator=(GameCore::Definition::UnitOperation &&);
    // XP2 declaration 0x2324e50
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2275d90
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2313ed0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2275da0
    void SetBaseProbability(int32 baseProbability);
    // No separate body
    const char * GetCategoryInUI() const;
    // XP2 declaration 0x221cfe0
    void SetCategoryInUI(const char * categoryInUI);
    // XP2 declaration 0x295c910
    const char * GetDescription() const;
    // XP2 declaration 0x221d040
    void SetDescription(const char * description);
    // No separate body
    const char * GetDisabledHelp() const;
    // XP2 declaration 0x221d060
    void SetDisabledHelp(const char * disabledHelp);
    // XP2 declaration 0x2275db0
    void SetEnemyLevelProbChange(int32 enemyLevelProbChange);
    // XP2 declaration 0x2275dc0
    void SetEnemyProbChange(int32 enemyProbChange);
    // No separate body
    const char * GetHelp() const;
    // XP2 declaration 0x221d0c0
    void SetHelp(const char * help);
    // XP2 declaration 0x2275dd0
    void SetIsHoldCycling(bool holdCycling);
    // No separate body
    const char * GetHotkeyId() const;
    // XP2 declaration 0x221d120
    void SetHotkeyId(const char * hotkeyId);
    // No separate body
    const char * GetIcon() const;
    // XP2 declaration 0x221d180
    void SetIcon(const char * icon);
    // No separate body
    const char * GetInterfaceMode() const;
    // XP2 declaration 0x221d1a0
    void SetInterfaceMode(const char * interfaceMode);
    // XP2 declaration 0x2275df0
    void SetLevelProbChange(int32 levelProbChange);
    // XP2 declaration 0x2275e00
    void SetIsOffensive(bool offensive);
    // XP2 declaration 0x221d210
    void SetOperationType(const char * operationType);
    // No separate body
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x221d250
    void SetPrereqCivic(const char * prereqCivic);
    // No separate body
    const char * GetPrereqTech() const;
    // XP2 declaration 0x221d2c0
    void SetPrereqTech(const char * prereqTech);
    // No separate body
    const char * GetSound() const;
    // XP2 declaration 0x221d330
    void SetSound(const char * sound);
    // No separate body
    const char * GetTargetDistrict() const;
    // XP2 declaration 0x221d3a0
    void SetTargetDistrict(const char * targetDistrict);
    // XP2 declaration 0x2275e20
    void SetTurns(int32 turns);
    // No separate body
    bool IsVisibleInUI() const;
    // XP2 declaration 0x2275e30
    void SetIsVisibleInUI(bool visibleInUI);
    // No separate body
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2324e70
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // No separate body
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2324ea0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2324ed0
    void SetTargetDistrictReference(const GameCore::Definition::District * targetDistrictReference);
    // XP2 declaration 0x231f010
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>
public:
    // XP2 declaration 0x2247720
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation> &&);
    // XP2 declaration 0x22479d0
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a6170
    void clear();
    // XP2 declaration 0x2313ea0
    void reserve(uint32_t count);
    // XP2 declaration 0x2313ee0
    void push_back(GameCore::Definition::UnitOperation * value);
    // XP2 declaration 0x231eff0
    c6::unit_operations::Definitions::iterator begin();
    // XP2 declaration 0x20e3640
    c6::unit_operations::Definitions::const_iterator begin() const;
    // No separate body
    c6::unit_operations::Definitions::const_iterator cbegin() const;
    // XP2 declaration 0x231f000
    c6::unit_operations::Definitions::iterator end();
    // XP2 declaration 0x20e3650
    c6::unit_operations::Definitions::const_iterator end() const;
    // No separate body
    c6::unit_operations::Definitions::const_iterator cend() const;
    // No separate body
    const GameCore::Definition::UnitOperation * AtRow(int32_t) const;
    // No separate body
    const GameCore::Definition::UnitOperation * Find(const char *) const;
    // No separate body
    int32_t FindIndex(const char *) const;
#endif // XP2 scaffold
};

struct Disabled {
    std::reference_wrapper<const Definitions> definitions;
    std::vector<bool> values;
    [[nodiscard]] bool IsValidIndex(Hash index) const;
    [[nodiscard]] bool IsOperationDisabled(Id value) const;
    void SetOperationDisabled(Id value, bool disabled);

#if 0 // XP2 scaffold
// GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void>
public:
    // XP2 declaration 0x2c2d520
    GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> & operator=(const GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> &);
    // XP2 declaration 0x2c3fc10
    ~IndexList();
    // XP2 declaration 0x2c3fd30
    GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> & operator=(GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void> &&);
    // XP2 declaration 0x2c3f020
    IndexList();
    // No separate body
    IndexList(const bool &);
    // No separate body
    void Initialize(const bool &);
    // XP2 declaration 0x2c3fb10
    void Reset();
    // XP2 declaration 0x2c2c1c0
    void Reset(const bool & value);
    // XP2 declaration 0x2c3fcf0
    const Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & get() const;
    // XP2 declaration 0x2c3fbc0
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> > & edit();
    // XP2 declaration 0x2c2c740
    const bool & operator[](int i) const;
    // XP2 declaration 0x2c2c280
    bool & operator[](int i);
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator begin();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::iterator end();
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cbegin() const;
    // No separate body
    Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >::const_iterator cend() const;
private:
    // XP2 declaration 0x2c3fbd0
    std::__1::enable_if_t<std::is_arithmetic<bool>::value || std::is_same<bool, FixedPoint>::value, void> DoReset<bool>();
#endif // XP2 scaffold
};

struct SingleLocation final : ops::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    [[nodiscard]] PlotCoord AsLocation() const;
    void SetAsLocation(Id x, Id y);
    bool Read(const Arguments&) override;
    static bool Read(const Arguments&, Hash key_x, Hash key_y, PlotCoord&);

#if 0 // XP2 scaffold
// GameCore::SharedParameters::SingleLocation
// Native base: public GameCore::SharedParameters::Location0
// Native base: public GameCore::SharedParameters::Instance
public:
    // XP2 declaration 0x2d52030
    virtual ~SingleLocation();  // virtual slot 0
    // XP2 declaration 0x2d7e580
    SingleLocation();
    // XP2 declaration 0x2d51df0
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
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
    bool Read(const Arguments&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildImprovement::ClassParameters
public:
    // XP2 declaration 0x2dc3960
    BuildParameters();
    // XP2 declaration 0x2dc39f0
    virtual ~BuildParameters();  // virtual slot 0
    // XP2 declaration 0x2dc2180
    virtual bool Write(Data::TypedVariantMap & kParameters) const;  // virtual slot 5
    // XP2 declaration 0x2dc21a0
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

struct PillageParameters final : ops::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    Improvements definitions;
    explicit PillageParameters(const builder::World& world) : definitions{world} {}
    bool Read(const Arguments&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Pillage::ClassParameters
public:
    // XP2 declaration 0x2da5ce0
    PillageParameters();
    // XP2 declaration 0x2da5d70
    virtual ~PillageParameters();  // virtual slot 0
    // XP2 declaration 0x2da5360
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

struct RepairParameters final : ops::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    Improvements definitions;
    explicit RepairParameters(const builder::World& world) : definitions{world} {}
    bool Read(const Arguments&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Repair::ClassParameters
public:
    // XP2 declaration 0x2daa7a0
    virtual ~RepairParameters();  // virtual slot 0
    // XP2 declaration 0x2daa710
    RepairParameters();
    // No separate body
    void SetImprovement(GameCore::ImprovementTypes);
    // No separate body
    GameCore::ImprovementTypes GetImprovement() const;
    // XP2 declaration 0x2daa220
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Exports::UnitOperations
public:
    // XP2 declaration 0x2c942a0
    UnitOperations();
    // XP2 declaration 0x2c942c0
    ~UnitOperations();
    // XP2 declaration 0x2c942d0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
protected:
    // XP2 declaration 0x2c94330
    virtual void Destroy();  // virtual slot 1
    // XP2 declaration 0x2c943a0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c943b0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c94280
    static void operator delete(void * p);
    // XP2 declaration 0x2c94290
    static void * operator new(size_t bytes);
#endif // XP2 scaffold
};

void RequestUnitOperation(const Cache&, Id owner, movement::Id unit, Hash, const Arguments&);

} // namespace c6::unit_operations
