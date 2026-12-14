#pragma once

#include "xp2/types.hpp"

#include "c6/found_city/found_city.hpp"
#include "c6/modifiers/events/effect_owners.hpp"

namespace c6::harvest { struct World; }

namespace c6::found_city {

struct AdjustBorderExpansion {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x2344dc0
    static const char * GetTypeName();
    // XP2 declaration 0x2344dd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431010
    void Destruct();
    // XP2 declaration 0x246db30
    static void Construct();
};

struct NoCultureBorderExpansion {
    bool Initialize();
    bool Apply(Record&) const;
    bool Remove(Record&) const;

public:
    // XP2 declaration 0x23dd460
    static const char * GetTypeName();
    // XP2 declaration 0x23dd470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438be0
    void Destruct();
    // XP2 declaration 0x2620160
    static void Construct();
};

struct AdjustDisableSettling {
    bool disabled = false;
    bool Initialize(bool value = false);
    bool Apply(initialization::GrantPlayer&) const;
    bool Remove(initialization::GrantPlayer&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x23a4930
    static const char * GetTypeName();
    // XP2 declaration 0x23a4940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435dc0
    void Destruct();
    // XP2 declaration 0x2581930
    static void Construct();
};

struct AdjustCityReligionOnCapture {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(StartingUnit&) const;
    bool Remove(StartingUnit&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x2347a60
    static const char * GetTypeName();
    // XP2 declaration 0x2347a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431480
    void Destruct();
    // XP2 declaration 0x2478490
    static void Construct();
};

struct GrantPlot {
    bool Apply(harvest::World&, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    // XP2 declaration 0x236c540
    static const char * GetTypeName();
    // XP2 declaration 0x236c550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434750
    void Destruct();
    // XP2 declaration 0x24ec210
    static void Construct();
};

// Run while the city's borrowed production and placement managers are still live.
void ReleaseBuildQueue(CityBuildQueue&);

struct PlotYieldBindings {
    explicit PlotYieldBindings(modifiers::ModifierSystem*);
    std::function<void(const modifiers::ModifierObject&, modifiers::ObjectTypeId)> unsupported_interface{};
    const std::vector<PlotYieldEffect>& GetCollection(const World&) const;
    requirements::Signal<const modifiers::Object&>& GetCollectionItemAddedEvent();
    void RemoveAllPlotYields(World&);
    modifiers::ModifierSystem* system = nullptr;
    requirements::Signal<const modifiers::Object&> added{};

public:
    // XP2 declaration 0x23f1810
    void Destruct();
    // XP2 declaration 0x23f1b40
    // DWARF: GameEffects::ModifierReferenceList GetModifiers(GameEffects::PlotYields::Handle handle);
    GameEffects::ModifierReferenceList GetModifiers(::xp2::Type<"GameEffects::PlotYields::Handle"> handle);
};

struct PlotYieldInterface : modifiers::events::ObjectInterface {
    virtual plot_yield::PlotYieldData& EditPlotYields() = 0;
    virtual const plot_yield::PlotYieldData& GetPlotYields() const = 0;
};

// The original city argument and the current owning city can differ.
struct PlotYieldObject final : modifiers::ModifierObject, modifiers::events::GameInterface,
        modifiers::events::PlayerInterface, modifiers::events::PlotInterface,
        modifiers::events::CityInterface, PlotYieldInterface {
    PlotYieldObject(World&, Id plot, WorkerCityID city, Id improvement);
    [[nodiscard]] bool IsTemporary() const;
    [[nodiscard]] bool IsFixedLocation() const;
    bool Equal(const modifiers::ModifierObject&) const override;
    modifiers::events::ObjectInterface* QueryInterface(const modifiers::ObjectTypeId&, bool report);
    initialization::Initializer* EditGame() override;
    const initialization::Initializer* GetGame() const override;
    initialization::Player* EditPlayer() override;
    const initialization::Player* GetPlayer() const override;
    [[nodiscard]] Id GetPlayerId() const override;
    [[nodiscard]] Id GetTeam() const;
    [[nodiscard]] const std::vector<Id>* GetTeamPlayers() const;
    plot_yield::PlotYieldData& EditPlotYields() override;
    const plot_yield::PlotYieldData& GetPlotYields() const override;
    const Map::Plot* GetPlot() const override;
    Id GetPlotIndex() const override;
    PlotCoord GetPlotLocation() const override;
    Record* EditCity() override;
    Record* GetCity() const override;
    // Linux XP2 RVA 0x238e3a0
    [[nodiscard]] Id GetImprovementOverride() const { return improvement; }
    [[nodiscard]] NotificationTarget GetCityComponentId() const override;
    void ChangePlotYield(Id type, Id amount);
    World& world;
    Id plot;
    WorkerCityID city;
    Id improvement;
    plot_yield::PlotYieldData data{};

public:
    using modifiers::ModifierObject::GetTypeId;
    // XP2 declaration 0x23ede20
    c6::modifiers::ObjectTypeId GetTypeId(::xp2::NativeCall) const;
    // XP2 declaration 0x23ede40
    // DWARF: virtual std::__1::string GetTypeName() const;
    ::xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23ede80
    // DWARF: virtual std::__1::string GetName() const;
    ::xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23ee010
    // DWARF: virtual std::__1::string ToString() const;
    ::xp2::Type<"std::__1::string"> ToString() const;
    // XP2 declaration 0x23ee150
    bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x2438c80
    // XP2 declaration 0x2438d00
    void Destruct();
};

struct AdjustPlotYield {
    static Id WholeAmount(Id amount_q8);
    static Id YieldIndex(Hash index);
    std::vector<Id> amounts{}, yields{};
    bool Initialize(std::span<const Id> amounts_q8, std::span<const Id> types);
    bool Apply(const modifiers::Object&, Id modifier) const;
    bool Remove(const modifiers::Object&, Id modifier) const;
    [[nodiscard]] modifiers::Effect Bind() const;

public:
    // XP2 declaration 0x2352ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2352ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24327a0
    // XP2 declaration 0x24327d0
    void Destruct();
    // XP2 declaration 0x24a7110
    static void Construct();
};

// Resolve the owner's interface at initialization. A disengaged result
// represents an object lacking the requested interface.
struct PlotYieldCollection : modifiers::SimpleCollection {
    explicit PlotYieldCollection(World& world) : world(world) {}
    ~PlotYieldCollection() override;
    PlotYieldCollection(const PlotYieldCollection&) = delete;
    World& world;
    virtual bool ObjectRelevant(const modifiers::Object&) const = 0;
    virtual void ItemAdded(const modifiers::Object&) = 0;
protected:
    bool AppendItems(modifiers::Objects&);
    bool Listen(bool valid);
    modifiers::Unsubscribe disconnect{};
};

struct CityPlotYields final : PlotYieldCollection {
    using PlotYieldCollection::PlotYieldCollection;
    std::function<std::optional<WorkerCityID>(const modifiers::Object&)> city{};
    bool GetItems(modifiers::Objects&) override;
    bool OnInitialize() override;
    bool ObjectRelevant(const modifiers::Object&) const override;
    void ItemAdded(const modifiers::Object&) override;
private:
    std::optional<WorkerCityID> key{};

public:
    // XP2 declaration 0x233f7b0
    // XP2 declaration 0x233f810
    void Destruct();
    // XP2 declaration 0x233f830
    static const char * GetTypeName();
    // XP2 declaration 0x233f840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x245c440
    static void Construct();
};

struct PlayerPlotYields final : PlotYieldCollection {
    using PlotYieldCollection::PlotYieldCollection;
    std::function<Id(const modifiers::Object&)> player{};
    bool GetItems(modifiers::Objects&) override;
    bool OnInitialize() override;
    bool ObjectRelevant(const modifiers::Object&) const override;
    void ItemAdded(const modifiers::Object&) override;
private:
    Id owner = -1;

public:
    // XP2 declaration 0x2341d50
    // XP2 declaration 0x2341db0
    void Destruct();
    // XP2 declaration 0x2341dd0
    static const char * GetTypeName();
    // XP2 declaration 0x2341de0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24640b0
    static void Construct();
};

struct SinglePlotYields final : PlotYieldCollection {
    using PlotYieldCollection::PlotYieldCollection;
    std::function<std::optional<Id>(const modifiers::Object&)> plot{};
    bool GetItems(modifiers::Objects&) override;
    bool OnInitialize() override;
    bool ObjectRelevant(const modifiers::Object&) const override;
    void ItemAdded(const modifiers::Object&) override;
private:
    Id index = 0;

public:
    // XP2 declaration 0x2342310
    // XP2 declaration 0x2342370
    void Destruct();
    // XP2 declaration 0x2342390
    static const char * GetTypeName();
    // XP2 declaration 0x23423a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2465240
    static void Construct();
};

} // namespace c6::found_city
