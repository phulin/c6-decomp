#pragma once

#include "c6/found_city.hpp"
#include "c6/modifiers.hpp"

namespace c6::harvest { struct World; }

namespace c6::found_city {

struct AdjustBorderExpansion {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBorderExpansion
public:
    // XP2 declaration 0x2431010
    virtual ~AdjustBorderExpansion();  // virtual slot 0
    // XP2 declaration 0x246db30
    AdjustBorderExpansion();
    // XP2 declaration 0x2344dc0
    static const char * GetTypeName();
    // XP2 declaration 0x2344dd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct NoCultureBorderExpansion {
    bool Initialize();
    bool Apply(Record&) const;
    bool Remove(Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::NoCultureBorderExpansion
public:
    // XP2 declaration 0x2438be0
    virtual ~NoCultureBorderExpansion();  // virtual slot 0
    // XP2 declaration 0x2620160
    NoCultureBorderExpansion();
    // XP2 declaration 0x23dd460
    static const char * GetTypeName();
    // XP2 declaration 0x23dd470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDisableSettling {
    bool disabled = false;
    bool Initialize(bool value = false);
    bool Apply(initialization::GrantPlayer&) const;
    bool Remove(initialization::GrantPlayer&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDisableSettling
public:
    // XP2 declaration 0x2435dc0
    virtual ~AdjustDisableSettling();  // virtual slot 0
    // XP2 declaration 0x2581930
    AdjustDisableSettling();
    // XP2 declaration 0x23a4930
    static const char * GetTypeName();
    // XP2 declaration 0x23a4940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityReligionOnCapture {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(StartingUnit&) const;
    bool Remove(StartingUnit&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionOnCapture
public:
    // XP2 declaration 0x2431480
    virtual ~AdjustCityReligionOnCapture();  // virtual slot 0
    // XP2 declaration 0x2478490
    AdjustCityReligionOnCapture();
    // XP2 declaration 0x2347a60
    static const char * GetTypeName();
    // XP2 declaration 0x2347a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantPlot {
    bool Apply(harvest::World&, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlot
public:
    // XP2 declaration 0x2434750
    virtual ~GrantPlot();  // virtual slot 0
    // XP2 declaration 0x24ec210
    GrantPlot();
    // XP2 declaration 0x236c540
    static const char * GetTypeName();
    // XP2 declaration 0x236c550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};


// Run while the city's borrowed production and placement managers are still live.
void ReleaseBuildQueue(CityBuildQueue&);

struct PlotYieldBindings {
    const std::vector<PlotYieldEffect>& GetCollection(const World&) const;
    requirements::Signal<const modifiers::Object&>& GetCollectionItemAddedEvent();
    void RemoveAllPlotYields(World&);
    modifiers::ModifierSystem* system = nullptr;
    requirements::Signal<const modifiers::Object&> added{};

#if 0 // XP2 scaffold
// GameEffects::PlotYields
// Native 0x0: GameEffects::Instance & m_GameEffects;
// Native 0x8: uint m_Counter;
// Native 0x10: GameEffects::SignalWithObject m_CollectionItemAddedEvent;
// Native 0x28: std::__1::vector<unsigned int, GameEffects::Memory::Allocator<unsigned int> > m_ObjectHandles;
// Native 0x40: GameEffects::ModifierObjectReferenceList m_Objects;
public:
    // XP2 declaration 0x23f1790  stock constructor
    PlotYieldBindings(GameEffects::Instance & gameEffects);
    // XP2 declaration 0x23f1810
    ~PlotYieldBindings();
    // No separate body
    PlotYieldBindings(const GameEffects::PlotYields &);
    // No separate body
    PlotYieldBindings(GameEffects::PlotYields &&);
    // No separate body
    GameEffects::PlotYields & operator=(const GameEffects::PlotYields &);
    // No separate body
    GameEffects::PlotYields & operator=(GameEffects::PlotYields &&);
    // XP2 declaration 0x23f1b40
    GameEffects::ModifierReferenceList GetModifiers(c6::found_city::PlotYieldBindings::Handle handle);
#endif // XP2 scaffold
};

// The original city argument and the current owning city can differ.
struct PlotYieldObject final : modifiers::ModifierObject {
    PlotYieldObject(const World&, Id plot, WorkerCityID city, Id improvement);
    bool Equal(const modifiers::ModifierObject&) const override;
    [[nodiscard]] Id GetPlayerId() const;
    // Linux XP2 RVA 0x238e3a0
    [[nodiscard]] Id GetImprovementOverride() const { return improvement; }
    [[nodiscard]] std::optional<WorkerCityID> GetCityComponentId() const;
    void ChangePlotYield(Id type, Id amount);
    const World& world;
    Id plot;
    WorkerCityID city;
    Id improvement;
    plot_yield::PlotYieldData data{};

#if 0 // XP2 scaffold
// GameEffects::Objects::PlotYields
public:
    // XP2 declaration 0x2438c80
    // XP2 declaration 0x2438d00
    virtual ~PlotYieldObject();  // virtual slot 0
    // XP2 declaration 0x23ede20
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x23edec0  stock effect-adapter
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23ee010
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23ee240
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23ede40
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23ede80
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23ee150
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23ee250  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 26
    // XP2 declaration 0x23ee270  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 27
    // XP2 declaration 0x23ee290  stock effect-adapter
    virtual GameEffects::PlotYieldData & EditPlotYields();  // virtual slot 28
    // XP2 declaration 0x23ee2b0  stock effect-adapter
    virtual const GameEffects::PlotYieldData & GetPlotYields() const;  // virtual slot 29
    // XP2 declaration 0x23ee2d0  stock effect-adapter
    virtual const GameEffects::PlotReference GetPlot() const;  // virtual slot 30
    // XP2 declaration 0x23ee300  stock effect-adapter
    virtual const GameEffects::PlotIndex GetPlotIndex() const;  // virtual slot 31
    // XP2 declaration 0x23ee460
    virtual bool IsFixedLocation() const;  // virtual slot 32
    // XP2 declaration 0x23ee320  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 33
    // XP2 declaration 0x23ee3b0  stock effect-adapter
    virtual const GameCore::Player::Instance * GetPlayer() const;  // virtual slot 34
    // XP2 declaration 0x23ee400  stock effect-adapter
    virtual const GameCore::PlotCoord GetPlotLocation() const;  // virtual slot 36
    // XP2 declaration 0x23ee480  stock effect-adapter
    virtual GameCore::City::Instance * EditCity();  // virtual slot 37
    // XP2 declaration 0x23ee550  stock effect-adapter
    virtual const GameCore::City::Instance * GetCity() const;  // virtual slot 38
    // XP2 declaration 0x23ee5e0  stock effect-adapter
    virtual const GameCore::TeamTypes GetTeam() const;  // virtual slot 40
    // XP2 declaration 0x23ee610  stock effect-adapter
    virtual const GameCore::Player::List * GetTeamPlayers() const;  // virtual slot 41
#endif // XP2 scaffold
};

struct AdjustPlotYield {
    static Id WholeAmount(Id amount_q8);
    static Id YieldIndex(Hash index);
    std::vector<Id> amounts{}, yields{};
    bool Initialize(std::span<const Id> amounts_q8, std::span<const Id> types);
    bool Apply(const modifiers::Object&, Id modifier) const;
    bool Remove(const modifiers::Object&, Id modifier) const;
    [[nodiscard]] modifiers::Effect Bind() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlotYield
public:
    // XP2 declaration 0x24a7110
    AdjustPlotYield();
    // No separate body
    AdjustPlotYield(const GameEffects::Effects::AdjustPlotYield &);
    // No separate body
    AdjustPlotYield(GameEffects::Effects::AdjustPlotYield &&);
    // No separate body
    GameEffects::Effects::AdjustPlotYield & operator=(const GameEffects::Effects::AdjustPlotYield &);
    // No separate body
    GameEffects::Effects::AdjustPlotYield & operator=(GameEffects::Effects::AdjustPlotYield &&);
    // XP2 declaration 0x24327a0
    // XP2 declaration 0x24327d0
    virtual ~AdjustPlotYield();  // virtual slot 0
    // XP2 declaration 0x2352ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2352ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Collections::CityPlotYields
public:
    // XP2 declaration 0x245c440
    CityPlotYields();
    // XP2 declaration 0x233f7b0
    // XP2 declaration 0x233f810
    virtual ~CityPlotYields();  // virtual slot 0
    // XP2 declaration 0x233f830
    static const char * GetTypeName();
    // XP2 declaration 0x233f840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerPlotYields
public:
    // XP2 declaration 0x24640b0
    PlayerPlotYields();
    // XP2 declaration 0x2341d50
    // XP2 declaration 0x2341db0
    virtual ~PlayerPlotYields();  // virtual slot 0
    // XP2 declaration 0x2341dd0
    static const char * GetTypeName();
    // XP2 declaration 0x2341de0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Collections::SinglePlotYields
public:
    // XP2 declaration 0x2465240
    SinglePlotYields();
    // XP2 declaration 0x2342310
    // XP2 declaration 0x2342370
    virtual ~SinglePlotYields();  // virtual slot 0
    // XP2 declaration 0x2342390
    static const char * GetTypeName();
    // XP2 declaration 0x23423a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::found_city
