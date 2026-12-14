#pragma once

#include "XP2/Types.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <string>

namespace Simulation::Harvest { struct World; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431010
struct AdjustBorderExpansion {
    Simulation::FoundCity::Id amount = 0;
    bool Initialize(Simulation::FoundCity::Id amount_q8 = 0);
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x246db30
    static void Construct();
};

// Linux XP2 RVA 0x2438be0
struct NoCultureBorderExpansion {
    bool Initialize();
    bool Apply(GameCore::City::Instance&) const;
    bool Remove(GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2620160
    static void Construct();
};

// Linux XP2 RVA 0x2435dc0
struct AdjustDisableSettling {
    bool disabled = false;
    bool Initialize(bool value = false);
    bool Apply(Simulation::Initialization::GrantPlayer&) const;
    bool Remove(Simulation::Initialization::GrantPlayer&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2581930
    static void Construct();
};

// Linux XP2 RVA 0x2431480
struct AdjustCityReligionOnCapture {
    bool enable = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Unit::Instance&) const;
    bool Remove(GameCore::Unit::Instance&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2478490
    static void Construct();
};

// Linux XP2 RVA 0x2434750
struct GrantPlot {
    bool Apply(Simulation::Harvest::World&, const GameCore::Unit::Instance&) const;
    bool Remove(const GameCore::Unit::Instance&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ec210
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::FoundCity {

// Run while the city's borrowed production and placement managers are still live.
void ReleaseBuildQueue(GameCore::City::BuildQueue&);

}

namespace GameEffects {

struct PlotYields {
    explicit PlotYields(ModifierSystem*);
    std::function<void(const GameEffects::Objects::ModifierObject&, Simulation::Modifiers::ObjectTypeId)> unsupported_interface{};
    const std::vector<Simulation::FoundCity::PlotYieldEffect>& GetCollection(const GameCore::City::Placement&) const;
    Simulation::Requirements::Signal<const Simulation::Modifiers::Object&>& GetCollectionItemAddedEvent();
    void RemoveAllPlotYields(GameCore::City::Placement&);
    ModifierSystem* system = nullptr;
    Simulation::Requirements::Signal<const Simulation::Modifiers::Object&> added{};

public:
    // XP2 declaration 0x23f1810
    void Destruct();
    // XP2 declaration 0x23f1b40
    // DWARF: GameEffects::ModifierReferenceList GetModifiers(GameEffects::PlotYields::Handle handle);
    GameEffects::ModifierReferenceList GetModifiers(::xp2::Type<"GameEffects::PlotYields::Handle"> handle);
};

} // namespace GameEffects

namespace Simulation::FoundCity {

struct PlotYieldInterface : Modifiers::Events::ObjectInterface {
    virtual GameEffects::PlotYieldData& EditPlotYields() = 0;
    virtual const GameEffects::PlotYieldData& GetPlotYields() const = 0;
};

}

namespace GameEffects::Objects {

// The original city argument and the current owning city can differ.
struct PlotYields final : ModifierObject, Simulation::Modifiers::Events::GameInterface,
        Simulation::Modifiers::Events::PlayerInterface, Simulation::Modifiers::Events::PlotInterface,
        Simulation::Modifiers::Events::CityInterface, Simulation::FoundCity::PlotYieldInterface {
    PlotYields(GameCore::City::Placement&, Simulation::FoundCity::Id plot, Simulation::WorkerCityID city, Simulation::FoundCity::Id improvement);
    [[nodiscard]] bool IsTemporary() const;
    [[nodiscard]] bool IsFixedLocation() const;
    bool Equal(const ModifierObject&) const override;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId&, bool report);
    Simulation::Initialization::Initializer* EditGame() override;
    const Simulation::Initialization::Initializer* GetGame() const override;
    GameCore::Player::Instance* EditPlayer() override;
    const GameCore::Player::Instance* GetPlayer() const override;
    [[nodiscard]] Simulation::FoundCity::Id GetPlayerId() const override;
    [[nodiscard]] Simulation::FoundCity::Id GetTeam() const;
    [[nodiscard]] const std::vector<Simulation::FoundCity::Id>* GetTeamPlayers() const;
    GameEffects::PlotYieldData& EditPlotYields() override;
    const GameEffects::PlotYieldData& GetPlotYields() const override;
    const GameCore::Map::IInstance::Plot* GetPlot() const override;
    Simulation::FoundCity::Id GetPlotIndex() const override;
    Simulation::PlotCoord GetPlotLocation() const override;
    GameCore::City::Instance* EditCity() override;
    GameCore::City::Instance* GetCity() const override;
    // Linux XP2 RVA 0x238e3a0
    [[nodiscard]] Simulation::FoundCity::Id GetImprovementOverride() const { return improvement; }
    [[nodiscard]] GameCore::Player::ComponentID GetCityComponentId() const override;
    void ChangePlotYield(Simulation::FoundCity::Id type, Simulation::FoundCity::Id amount);
    GameCore::City::Placement& world;
    Simulation::FoundCity::Id plot;
    Simulation::WorkerCityID city;
    Simulation::FoundCity::Id improvement;
    GameEffects::PlotYieldData data{};

public:
    using ModifierObject::GetTypeId;
    // XP2 declaration 0x23ede20
    Simulation::Modifiers::ObjectTypeId GetTypeId(::xp2::NativeCall) const;
    // XP2 declaration 0x23ede40
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const;
    // XP2 declaration 0x23ede80
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const;
    // XP2 declaration 0x23ee010
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23ee150
    bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x2438c80
    // XP2 declaration 0x2438d00
    void Destruct();
};

} // namespace GameEffects::Objects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24327a0 0x24327d0
struct AdjustPlotYield {
    static Simulation::FoundCity::Id WholeAmount(Simulation::FoundCity::Id amount_q8);
    static Simulation::FoundCity::Id YieldIndex(Simulation::FoundCity::Hash index);
    std::vector<Simulation::FoundCity::Id> amounts{}, yields{};
    bool Initialize(std::span<const Simulation::FoundCity::Id> amounts_q8, std::span<const Simulation::FoundCity::Id> types);
    bool Apply(const Simulation::Modifiers::Object&, Simulation::FoundCity::Id modifier) const;
    bool Remove(const Simulation::Modifiers::Object&, Simulation::FoundCity::Id modifier) const;
    [[nodiscard]] Simulation::Modifiers::Effect Bind() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a7110
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::FoundCity {

// Resolve the owner's interface at initialization. A disengaged result
// represents an object lacking the requested interface.
struct PlotYieldCollection : GameEffects::Collections::SimpleCollection {
    explicit PlotYieldCollection(GameCore::City::Placement& world) : world(world) {}
    ~PlotYieldCollection() override;
    PlotYieldCollection(const PlotYieldCollection&) = delete;
    GameCore::City::Placement& world;
    virtual bool ObjectRelevant(const Modifiers::Object&) const = 0;
    virtual void ItemAdded(const Modifiers::Object&) = 0;
protected:
    bool AppendItems(Modifiers::Objects&);
    bool Listen(bool valid);
    Modifiers::Unsubscribe disconnect{};
};

}

namespace GameEffects::Collections {

struct CityPlotYields final : Simulation::FoundCity::PlotYieldCollection {
    using Simulation::FoundCity::PlotYieldCollection::PlotYieldCollection;
    std::function<std::optional<Simulation::WorkerCityID>(const Simulation::Modifiers::Object&)> city{};
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const override;
    void ItemAdded(const Simulation::Modifiers::Object&) override;
private:
    std::optional<Simulation::WorkerCityID> key{};

public:
    // XP2 declaration 0x233f7b0
    // XP2 declaration 0x233f810
    void Destruct();
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x245c440
    static void Construct();
};

struct PlayerPlotYields final : Simulation::FoundCity::PlotYieldCollection {
    using Simulation::FoundCity::PlotYieldCollection::PlotYieldCollection;
    std::function<Simulation::FoundCity::Id(const Simulation::Modifiers::Object&)> player{};
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const override;
    void ItemAdded(const Simulation::Modifiers::Object&) override;
private:
    Simulation::FoundCity::Id owner = -1;

public:
    // XP2 declaration 0x2341d50
    // XP2 declaration 0x2341db0
    void Destruct();
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24640b0
    static void Construct();
};

struct SinglePlotYields final : Simulation::FoundCity::PlotYieldCollection {
    using Simulation::FoundCity::PlotYieldCollection::PlotYieldCollection;
    std::function<std::optional<Simulation::FoundCity::Id>(const Simulation::Modifiers::Object&)> plot{};
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const override;
    void ItemAdded(const Simulation::Modifiers::Object&) override;
private:
    Simulation::FoundCity::Id index = 0;

public:
    // XP2 declaration 0x2342310
    // XP2 declaration 0x2342370
    void Destruct();
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2465240
    static void Construct();
};

} // namespace GameEffects::Collections
