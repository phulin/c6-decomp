#pragma once

#include "String/Basic.hpp"

#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameCore/Map/IInstance.hpp"

namespace GameCore::Definition { struct Building_XP2; }
namespace Simulation::Religion { struct FoundingEffects; }
namespace Simulation::SpyOperations { struct CityMissionRules; }
namespace GameCore::Game::Climate { struct Manager; }
namespace Simulation::MeleeOperations { struct Conquest; }
namespace GameCore::Map::Terrain { struct Builder; }

namespace Simulation::Modifiers {

Initialization::Initializer* GameSession(GameEffects::GameReference);

struct WorldBindings {
    GameCore::Map::Terrain::Builder& terrain;
    GameCore::Game::Climate::Manager& climate;
    std::span<const GameEffects::ArgumentFunction> functions{};
    std::span<const std::string> yield_types{};
    MeleeOperations::Conquest* conquest = nullptr;
    std::span<const GameCore::Definition::Building_XP2> buildings{};

    std::span<const GameCore::Definition::HeroClass* const> hero_classes{};

    Simulation::Religion::FoundingEffects* founding_effects = nullptr;

    std::span<const GameCore::Definition::Governor* const> governors{};
    std::span<const GameCore::Definition::Policy* const> policies{};
    const SpyOperations::CityMissionRules* spy_rules = nullptr;

    GameCore::Player::Instance* EditSubject(const GameCore::Player::Instance&) const;
    std::optional<EffectFactory> Factory(std::uint32_t type, std::string_view name);
};

// World effects still using simulator definitions borrow their services here.
struct PlayerEffectAdapter : EffectAdapter<GameEffects::Effects::PlayerEffect> {
    using Player = GameCore::Player::Instance;
    explicit PlayerEffectAdapter(WorldBindings& data);
    bool Apply(const Object& object);
    bool Remove(const Object& object);
    bool Apply(GameEffects::PlayerReference player) override;
    bool Remove(GameEffects::PlayerReference player) override;
    virtual bool Apply(const Player&) = 0;
    virtual bool Remove(const Player&) = 0;
protected:
    WorldBindings& data_;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434320
struct GameEffect : public BaseEffect {
    GameEffect();
    bool Apply(const ModifierObjectReference&, int) override;
    virtual bool Apply(GameReference) = 0;
    bool Remove(const ModifierObjectReference&, int) override;
    virtual bool Remove(GameReference);
};

// Linux XP2 RVA 0x2434de0 0x2434e10 0x24fb2f0
class TriggerGameMechanic : public GameEffect {
public:
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using GameEffect::Apply;
    using GameEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(GameReference) override;
    bool Remove(GameReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::LocalizationString m_MechanicName;
};

// Linux XP2 RVA 0x24325b0 0x24a2220
struct AdjustPlayerUnitDistrictPercent : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2434c40 0x24f7690
struct PlayerAdjustYieldFromDelegations : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2434c60 0x24f7bf0
struct PlayerAdjustYieldFromEmbassies : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

// Linux XP2 RVA 0x2434300 0x24e1440
struct ExploreEntireMap : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;
};

// Linux XP2 RVA 0x24372e0 0x25e23a0
class AddSequesteredCarbon : public PlayerEffect {
public:
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

} // namespace GameEffects::Effects

namespace Simulation::Modifiers {

PlotCoord GetAdjacentPlotAtDistance(PlotCoord origin, Id direction, Id distance,
                                    Id width, Id height, bool wrap_x, bool wrap_y);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434b40 0x24f4bb0
class MapRemoveCliffsInDirection : public BaseEffect {
public:
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;

private:
    int m_iRadius;
    unsigned int m_uiDirectionMask;
};

} // namespace GameEffects::Effects
