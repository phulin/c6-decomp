#pragma once

#include "c6/attachment_effects.hpp"
#include "c6/geometry.hpp"

namespace c6::archaeology { struct World; }
namespace c6::climate { struct Manager; }
namespace c6::production_commands { struct World; }
namespace c6::terrain { struct Builder; }

namespace c6::modifiers {

struct WorldBindings {
    terrain::Builder& terrain;
    climate::Manager& climate;
    std::function<archaeology::World*(const Object&)> archaeology;
    std::function<const initialization::Player*(const Object&)> player;
    std::function<const Map::Plot*(const Object&)> plot;
    std::span<const ArgumentFunction> functions{};
    production_commands::World* production = nullptr;
    std::span<const std::string> yield_types{};

    std::optional<EffectFactory> Factory(std::uint32_t type, std::string_view name);
};

struct GameEffect : BaseEffect {
    using Game = archaeology::World;
    explicit GameEffect(WorldBindings& data) : data_(data) {}
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(Game&) = 0;
    virtual bool Remove(Game&);
private:
    WorldBindings& data_;

#if 0 // XP2 scaffold
// GameEffects::Effects::GameEffect
public:
    // XP2 declaration 0x248d020
    GameEffect();
    // No separate body
    GameEffect(const GameEffects::Effects::GameEffect &);
    // No separate body
    GameEffect(GameEffects::Effects::GameEffect &&);
    // No separate body
    GameEffects::Effects::GameEffect & operator=(const GameEffects::Effects::GameEffect &);
    // No separate body
    GameEffects::Effects::GameEffect & operator=(GameEffects::Effects::GameEffect &&);
    // XP2 declaration 0x2434320
    virtual ~GameEffect();  // virtual slot 0
    // No separate body
    virtual bool Apply(GameEffects::GameReference) = 0;  // virtual slot 13
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::TriggerGameMechanic
public:
    // XP2 declaration 0x2434de0
    // XP2 declaration 0x2434e10
    virtual ~TriggerGameMechanic();  // virtual slot 0
    // XP2 declaration 0x24fb2f0
    TriggerGameMechanic();
    // XP2 declaration 0x2371a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerEffect
public:
    // XP2 declaration 0x2468a90
    PlayerEffect();
    // No separate body
    PlayerEffect(const GameEffects::Effects::PlayerEffect &);
    // No separate body
    PlayerEffect(GameEffects::Effects::PlayerEffect &&);
    // No separate body
    GameEffects::Effects::PlayerEffect & operator=(const GameEffects::Effects::PlayerEffect &);
    // No separate body
    GameEffects::Effects::PlayerEffect & operator=(GameEffects::Effects::PlayerEffect &&);
    // XP2 declaration 0x2434d00
    virtual ~PlayerEffect();  // virtual slot 0
    // No separate body
    virtual bool Apply(GameEffects::PlayerReference) = 0;  // virtual slot 13
#endif // XP2 scaffold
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
};

struct ExploreEntireMap final : PlayerEffect {
    using PlayerEffect::PlayerEffect;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    static std::string_view GetTypeName();
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    bool SupportsRemove() const override;

#if 0 // XP2 scaffold
// GameEffects::Effects::ExploreEntireMap
public:
    // XP2 declaration 0x2434300
    virtual ~ExploreEntireMap();  // virtual slot 0
    // XP2 declaration 0x24e1440
    ExploreEntireMap();
    // XP2 declaration 0x2369820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AddSequesteredCarbon
public:
    // XP2 declaration 0x24372e0
    virtual ~AddSequesteredCarbon();  // virtual slot 0
    // XP2 declaration 0x25e23a0
    AddSequesteredCarbon();
    // XP2 declaration 0x23ccbe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::MapRemoveCliffsInDirection
public:
    // XP2 declaration 0x24f4bb0
    MapRemoveCliffsInDirection();
    // No separate body
    MapRemoveCliffsInDirection(const GameEffects::Effects::MapRemoveCliffsInDirection &);
    // No separate body
    MapRemoveCliffsInDirection(GameEffects::Effects::MapRemoveCliffsInDirection &&);
    // No separate body
    GameEffects::Effects::MapRemoveCliffsInDirection & operator=(const GameEffects::Effects::MapRemoveCliffsInDirection &);
    // No separate body
    GameEffects::Effects::MapRemoveCliffsInDirection & operator=(GameEffects::Effects::MapRemoveCliffsInDirection &&);
    // XP2 declaration 0x2434b40
    virtual ~MapRemoveCliffsInDirection();  // virtual slot 0
    // XP2 declaration 0x236f950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::modifiers
