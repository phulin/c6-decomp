#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/attachment_effects.hpp"
#include "c6/geometry.hpp"

namespace c6 { struct GrowthBuilding; }
namespace c6::religion { struct FoundingEffects; }
namespace c6::spy_operations { struct CityMissionRules; }
namespace c6::trade { struct Manager; }
namespace c6::world { struct Effects; }
namespace c6::archaeology { struct World; }
namespace c6::climate { struct Manager; }
namespace c6::production_commands { struct World; }
namespace c6::melee_operations { struct Conquest; }
namespace c6::terrain { struct Builder; }

namespace c6::modifiers {

struct WorldBindings {
    terrain::Builder& terrain;
    climate::Manager& climate;
    std::span<const ArgumentFunction> functions{};
    production_commands::World* production = nullptr;
    std::span<const std::string> yield_types{};
    melee_operations::Conquest* conquest = nullptr;
    std::span<const GrowthBuilding> buildings{};
    world::Effects* world_effects = nullptr;
    std::span<const GameCore::Definition::RealismSetting* const> realism{};

    std::span<const GameCore::Definition::HeroClass* const> hero_classes{};

    religion::FoundingEffects* founding_effects = nullptr;

    std::span<const GameCore::Definition::Governor* const> governors{};
    std::span<const GameCore::Definition::Policy* const> policies{};
    const spy_operations::CityMissionRules* spy_rules = nullptr;
    trade::Manager* trade = nullptr;

    initialization::Player* EditSubject(const initialization::Player&) const;
    std::optional<EffectFactory> Factory(std::uint32_t type, std::string_view name);
};

struct GameEffect : BaseEffect {
    using Game = archaeology::World;
    explicit GameEffect(WorldBindings& data) : data_(data) {}
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(Game&) = 0;
    virtual bool Remove(Game&);
protected:
    WorldBindings& data_;

public:
    // XP2 declaration 0x2434320
    void Destruct();
    // XP2 declaration 0x248d020
    static void Construct();
};

class TriggerGameMechanic final : public GameEffect {
public:
    using GameEffect::GameEffect;
    using GameEffect::Apply;
    using GameEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(Game&) override;
    bool Remove(Game&) override;
    bool SupportsRemove() const override;
private:
    std::string name_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434de0
    // XP2 declaration 0x2434e10
    void Destruct();
    // XP2 declaration 0x24fb2f0
    static void Construct();
};

struct PlayerEffect : BaseEffect {
    using Player = initialization::Player;
    explicit PlayerEffect(WorldBindings& data) : data_(data) {}
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(const Player&) = 0;
    virtual bool Remove(const Player&);
protected:
    WorldBindings& data_;

public:
    // XP2 declaration 0x2434d00
    void Destruct();
    // XP2 declaration 0x2468a90
    static void Construct();
};

struct AdjustPlayerUnitDistrictPercent final : PlayerEffect {
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Id amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24325b0
    void Destruct();
    // XP2 declaration 0x24a2220
    static void Construct();
};

struct PlayerAdjustYieldFromDelegations final : PlayerEffect {
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Id yield_ = -1, amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434c40
    void Destruct();
    // XP2 declaration 0x24f7690
    static void Construct();
};

struct PlayerAdjustYieldFromEmbassies final : PlayerEffect {
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Id yield_ = -1, amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434c60
    void Destruct();
    // XP2 declaration 0x24f7bf0
    static void Construct();
};

struct ExploreEntireMap final : PlayerEffect {
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    bool SupportsRemove() const override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434300
    void Destruct();
    // XP2 declaration 0x24e1440
    static void Construct();
};

class AddSequesteredCarbon final : public PlayerEffect {
public:
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    Id amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24372e0
    void Destruct();
    // XP2 declaration 0x25e23a0
    static void Construct();
};

PlotCoord GetAdjacentPlotAtDistance(PlotCoord origin, Id direction, Id distance,
                                    Id width, Id height, bool wrap_x, bool wrap_y);

class MapRemoveCliffsInDirection final : public BaseEffect {
public:
    explicit MapRemoveCliffsInDirection(WorldBindings& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    WorldBindings& data_;
    Id radius_ = 0;
    std::uint32_t directions_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434b40
    void Destruct();
    // XP2 declaration 0x24f4bb0
    static void Construct();
};

} // namespace c6::modifiers
