#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace GameCore::Definition { struct Building_XP2; }
namespace Simulation::Religion { struct FoundingEffects; }
namespace Simulation::SpyOperations { struct CityMissionRules; }
namespace GameCore::Trade { struct Manager; }
namespace Simulation::World { struct Effects; }
namespace GameCore::Game { struct Archaeology; }
namespace GameCore::Game::Climate { struct Manager; }
namespace Simulation::ProductionCommands { struct World; }
namespace Simulation::MeleeOperations { struct Conquest; }
namespace GameCore::Map::Terrain { struct Builder; }

namespace Simulation::Modifiers {

struct WorldBindings {
    GameCore::Map::Terrain::Builder& terrain;
    GameCore::Game::Climate::Manager& climate;
    std::span<const GameEffects::ArgumentFunction> functions{};
    ProductionCommands::World* production = nullptr;
    std::span<const std::string> yield_types{};
    MeleeOperations::Conquest* conquest = nullptr;
    std::span<const GameCore::Definition::Building_XP2> buildings{};
    World::Effects* world_effects = nullptr;
    std::span<const GameCore::Definition::RealismSetting* const> realism{};

    std::span<const GameCore::Definition::HeroClass* const> hero_classes{};

    Simulation::Religion::FoundingEffects* founding_effects = nullptr;

    std::span<const GameCore::Definition::Governor* const> governors{};
    std::span<const GameCore::Definition::Policy* const> policies{};
    const SpyOperations::CityMissionRules* spy_rules = nullptr;
    GameCore::Trade::Manager* trade = nullptr;

    GameCore::Player::Instance* EditSubject(const GameCore::Player::Instance&) const;
    std::optional<EffectFactory> Factory(std::uint32_t type, std::string_view name);
};

// World effects still using simulator definitions borrow their services here.
struct PlayerEffectAdapter : EffectAdapter<GameEffects::Effects::PlayerEffect> {
    using Player = GameCore::Player::Instance;
    explicit PlayerEffectAdapter(WorldBindings& data) : data_(data) {}
    bool Apply(const Object& object) { return PlayerEffect::Apply(object, 0); }
    bool Remove(const Object& object) { return PlayerEffect::Remove(object, 0); }
    bool Apply(GameEffects::PlayerReference player) override { return player && Apply(*player); }
    bool Remove(GameEffects::PlayerReference player) override { return player && Remove(*player); }
    virtual bool Apply(const Player&) = 0;
    virtual bool Remove(const Player&) = 0;
protected:
    WorldBindings& data_;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434320
struct GameEffect : Simulation::Modifiers::ObjectEffectAdapter {
    using Game = GameCore::Game::Archaeology;
    explicit GameEffect(Simulation::Modifiers::WorldBindings& data) : data_(data) {}
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    virtual bool Apply(Game&) = 0;
    virtual bool Remove(Game&);
protected:
    Simulation::Modifiers::WorldBindings& data_;

public:
    // XP2 declaration 0x248d020
    static void Construct();
};

// Linux XP2 RVA 0x2434de0 0x2434e10
class TriggerGameMechanic final : public GameEffect {
public:
    using GameEffect::GameEffect;
    using GameEffect::Apply;
    using GameEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(Game&) override;
    bool Remove(Game&) override;
    bool SupportsRemove() const override;
private:
    std::string name_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24fb2f0
    static void Construct();
};

// Linux XP2 RVA 0x24325b0
struct AdjustPlayerUnitDistrictPercent final : Simulation::Modifiers::PlayerEffectAdapter {
    using PlayerEffectAdapter::PlayerEffectAdapter;
    using PlayerEffectAdapter::Apply;
    using PlayerEffectAdapter::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Simulation::Modifiers::Id amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a2220
    static void Construct();
};

// Linux XP2 RVA 0x2434c40
struct PlayerAdjustYieldFromDelegations final : Simulation::Modifiers::PlayerEffectAdapter {
    using PlayerEffectAdapter::PlayerEffectAdapter;
    using PlayerEffectAdapter::Apply;
    using PlayerEffectAdapter::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Simulation::Modifiers::Id yield_ = -1, amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f7690
    static void Construct();
};

// Linux XP2 RVA 0x2434c60
struct PlayerAdjustYieldFromEmbassies final : Simulation::Modifiers::PlayerEffectAdapter {
    using PlayerEffectAdapter::PlayerEffectAdapter;
    using PlayerEffectAdapter::Apply;
    using PlayerEffectAdapter::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Simulation::Modifiers::Id yield_ = -1, amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f7bf0
    static void Construct();
};

// Linux XP2 RVA 0x2434300
struct ExploreEntireMap final : Simulation::Modifiers::PlayerEffectAdapter {
    using PlayerEffectAdapter::PlayerEffectAdapter;
    using PlayerEffectAdapter::Apply;
    using PlayerEffectAdapter::Remove;
    static std::string_view GetTypeName();
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    bool SupportsRemove() const override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e1440
    static void Construct();
};

// Linux XP2 RVA 0x24372e0
class AddSequesteredCarbon final : public Simulation::Modifiers::PlayerEffectAdapter {
public:
    using PlayerEffectAdapter::PlayerEffectAdapter;
    using PlayerEffectAdapter::Apply;
    using PlayerEffectAdapter::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Simulation::Modifiers::Id amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e23a0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Modifiers {

PlotCoord GetAdjacentPlotAtDistance(PlotCoord origin, Id direction, Id distance,
                                    Id width, Id height, bool wrap_x, bool wrap_y);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434b40
class MapRemoveCliffsInDirection final : public Simulation::Modifiers::ObjectEffectAdapter {
public:
    explicit MapRemoveCliffsInDirection(Simulation::Modifiers::WorldBindings& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
private:
    Simulation::Modifiers::WorldBindings& data_;
    Simulation::Modifiers::Id radius_ = 0;
    std::uint32_t directions_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f4bb0
    static void Construct();
};

} // namespace GameEffects::Effects
