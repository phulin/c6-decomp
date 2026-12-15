#pragma once
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityEffect.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <string>

namespace Simulation::Harvest { struct World; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431010 0x246db30
struct AdjustBorderExpansion : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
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

// Linux XP2 RVA 0x2435dc0 0x2581930
struct AdjustDisableSettling : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    bool m_bDisable;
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
private:
    using Handle = std::uint32_t;

public:
    explicit PlotYields(ModifierSystem*);
    std::function<void(const GameEffects::Objects::ModifierObject&, Simulation::Modifiers::ObjectTypeId)> unsupported_interface{};
    const std::vector<Simulation::FoundCity::PlotYieldEffect>& GetCollection() const;
    Simulation::Requirements::Signal<const Simulation::Modifiers::Object&>& GetCollectionItemAddedEvent();
    void RemoveAllPlotYields(GameCore::City::Placement&);
    ModifierSystem* system = nullptr;
    Simulation::Requirements::Signal<const Simulation::Modifiers::Object&> added{};

    ~PlotYields();
    ModifierReferenceList GetModifiers(Handle handle);
    [[nodiscard]] const PlotYieldData* GetPlotYields(Handle handle) const;

private:
    friend struct GameCore::City::Placement;
    std::vector<Simulation::FoundCity::PlotYieldEffect> effects_;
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
struct PlotYields final : ModifierObject, GameEffects::ITeamInterface, Simulation::Modifiers::Events::GameInterface,
        Simulation::Modifiers::Events::PlayerInterface, Simulation::Modifiers::Events::PlotInterface,
        Simulation::Modifiers::Events::CityInterface, Simulation::FoundCity::PlotYieldInterface {
    PlotYields(GameCore::City::Placement&, Simulation::FoundCity::Id plot, const GameCore::City::Instance* city, Simulation::FoundCity::Id improvement);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    [[nodiscard]] bool IsTemporary() const;
    [[nodiscard]] bool IsFixedLocation() const;
    bool Equal(const ModifierObject&) const override;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId&, bool report);
    Simulation::Initialization::Initializer* EditGame() override;
    const Simulation::Initialization::Initializer* GetGame() const override;
    GameCore::Player::Instance* EditPlayer() override;
    const GameCore::Player::Instance* GetPlayer() const override;
    [[nodiscard]] GameCore::PlayerTypes GetPlayerId() const override;
    [[nodiscard]] GameCore::TeamTypes GetTeam() const override;
    [[nodiscard]] const GameCore::Player::List* GetTeamPlayers() const override;
    GameEffects::PlotYieldData& EditPlotYields() override;
    const GameEffects::PlotYieldData& GetPlotYields() const override;
    const GameCore::Map::IInstance::Plot* GetPlot() const override;
    Simulation::FoundCity::Id GetPlotIndex() const override;
    Simulation::PlotCoord GetPlotLocation() const override;
    GameCore::City::Instance* EditCity() override;
    const GameCore::City::Instance* GetCity() const override;
    [[nodiscard]] GameCore::Player::ComponentID GetCityComponentId() const override;
    GameCore::City::Placement& world;
    Simulation::FoundCity::Id plot;
    GameEffects::PlotYieldData data;

public:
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
    ~PlotYields() override;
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

namespace GameEffects::Collections {

struct CityPlotYields final : SimpleCollection {
    explicit CityPlotYields(GameCore::City::Placement&);
    ~CityPlotYields() override;
    std::function<std::optional<Simulation::WorkerCityID>(const Simulation::Modifiers::Object&)> city{};
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const;
    void ItemAdded(const Simulation::Modifiers::Object&);
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    GameCore::City::Placement& world_;
    std::shared_ptr<GameEffects::PlotYields> signal_owner_;
    GameEffects::PlotYields* m_PlotYields = nullptr;
    GameCore::Player::ComponentID m_CityId{-1, 0, UINT32_MAX};
    GameCore::Message::Handle m_OnPlotYieldsCollectionItemAddedEventHandle;
};

struct PlayerPlotYields final : SimpleCollection {
    explicit PlayerPlotYields(GameCore::City::Placement&);
    ~PlayerPlotYields() override;
    std::function<Simulation::FoundCity::Id(const Simulation::Modifiers::Object&)> player{};
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const;
    void ItemAdded(const Simulation::Modifiers::Object&);
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    GameCore::City::Placement& world_;
    std::shared_ptr<GameEffects::PlotYields> signal_owner_;
    GameEffects::PlotYields* m_PlotYields = nullptr;
    GameCore::PlayerTypes m_ePlayer{};
    GameCore::Message::Handle m_OnPlotYieldsCollectionItemAddedEventHandle;
};

struct SinglePlotYields final : SimpleCollection {
    explicit SinglePlotYields(GameCore::City::Placement&);
    ~SinglePlotYields() override;
    std::function<std::optional<Simulation::FoundCity::Id>(const Simulation::Modifiers::Object&)> plot{};
    bool GetItems(Simulation::Modifiers::Objects&) override;
    bool OnInitialize() override;
    bool ObjectRelevant(const Simulation::Modifiers::Object&) const;
    void ItemAdded(const Simulation::Modifiers::Object&);
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);

private:
    GameCore::City::Placement& world_;
    std::shared_ptr<GameEffects::PlotYields> signal_owner_;
    GameEffects::PlotYields* m_PlotYields = nullptr;
    GameEffects::PlotIndex m_PlotIndex{};
    GameCore::Message::Handle m_OnPlotYieldsCollectionItemAddedEventHandle;
};

} // namespace GameEffects::Collections
