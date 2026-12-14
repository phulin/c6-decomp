#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

#include <string>

namespace Simulation::CoastalRaid { struct Capture; }
namespace Simulation::SkipTurn { struct Effects; }
namespace GameCore::Unit { struct Manager; }
namespace Simulation { struct DistrictWork; }
namespace GameCore::AI { struct ValueManager; }
namespace GameCore::Combat { struct Manager; }
namespace Simulation::Combat { class HealthEffects; }
namespace GameCore::Governor { struct Instance; }
namespace GameCore::Trade { struct Route; }
namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::City { struct Instance; }

namespace Simulation::Initialization {
struct MinorCivBonuses;
}

namespace GameCore::Player { struct Instance; }

namespace Simulation::Initialization {
struct StartingGrants;
}

namespace GameCore::Unit { struct Instance; }

namespace Simulation::Modifiers {

// Effects that still consume simulator definitions keep their owner here.
// The native interfaces and city yield effects have no bound context.
template<class Native>
struct EffectAdapter : Native {
    Object context;
    bool Initialize(const GameEffects::EffectParameters& parameters) override {
        const auto* ref = dynamic_cast<const DefinitionRef*>(parameters.Definition.get());
        if (!ref) return false;
        context = std::dynamic_pointer_cast<GameEffects::Objects::ModifierObject>(parameters.Owner);
        return Initialize(ref->definition);
    }
    virtual bool Initialize(const Definition&) { return true; }
};

struct ObjectEffectAdapter : EffectAdapter<GameEffects::Effects::BaseEffect> {
    bool Apply(const GameEffects::ModifierObjectReference&, int) override;
    bool Remove(const GameEffects::ModifierObjectReference&, int) override;
    virtual bool Apply(const Object&) = 0;
    virtual bool Remove(const Object& object) { return BaseEffect::Remove(object, 0); }
};

struct CityEffectAdapter : EffectAdapter<GameEffects::Effects::CityEffect> {
    bool Apply(const Object& object) { return CityEffect::Apply(object, 0); }
    bool Remove(const Object& object) { return CityEffect::Remove(object, 0); }
    bool Apply(GameEffects::CityReference city) override { return city && Apply(*city); }
    bool Remove(GameEffects::CityReference city) override { return city && Remove(*city); }
    virtual bool Apply(GameCore::City::Instance&) = 0;
    virtual bool Remove(GameCore::City::Instance& city) { return CityEffect::Remove(&city); }
};

Effect BindEffect(const GameEffects::ModifierEffectReference& effect);

template<class Make>
EffectFactory MakeEffectFactory(std::uint32_t type, Make make) {
    return EffectFactory{type,
        [make](const Definition& def, const Object& owner) -> std::optional<Effect> {
            auto effect = make();
            effect->context = owner;
            if (!effect->Initialize(def)) return {};
            return BindEffect(effect);
        },
        [make](const Definition& def) { return make()->Initialize(def) ? 0 : 2; }};
}

} // namespace Simulation::Modifiers

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430a40
struct DoNothing final : Simulation::Modifiers::ObjectEffectAdapter {
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool SupportsRemove() const override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x243fdf0
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Modifiers {

struct AttachmentBindings {
    GameEffects::ModifierSystem* system;
    const Initialization::StartingGrants& grants;
    const Initialization::MinorCivBonuses& bonuses;
    std::function<Object(const GameCore::Player::Instance&)> player_object;
    std::function<Object(const GameCore::Unit::Instance&)> unit_object;

    // Optional definition resolvers and registered numeric functions.
    std::function<std::uint32_t(const Definition&)> promotion_class{};
    std::span<const GameEffects::ArgumentFunction> functions{};
    // Optional damage callbacks when the owner's unit end-turn service is absent.
    Combat::HealthEffects* health = nullptr;
    const GameCore::AI::ValueManager* yields = nullptr;
    GameCore::Combat::Manager* combat_world = nullptr;
    GameCore::Unit::Manager* lifetime = nullptr;
    SkipTurn::Effects* unit_reports = nullptr;
    CoastalRaid::Capture* capture = nullptr;
    GameCore::Unit::Instance* EditSubject(const GameCore::Unit::Instance&) const;
    [[nodiscard]] std::optional<EffectFactory> Factory(std::uint32_t type, std::string_view name);
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433b60
struct BeliefEffect : Simulation::Modifiers::ObjectEffectAdapter {
    using Reference = std::pair<Simulation::Modifiers::Id, std::pair<Simulation::Modifiers::Id, Simulation::Modifiers::Id>>;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    virtual bool Apply(Reference) = 0;
    virtual bool Remove(Reference);

public:
    // XP2 declaration 0x246b030
    static void Construct();
};

// Linux XP2 RVA 0x2434260
struct DistrictEffect : Simulation::Modifiers::ObjectEffectAdapter {
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    virtual bool Apply(Simulation::DistrictWork&) = 0;
    virtual bool Remove(Simulation::DistrictWork&);

public:
    // XP2 declaration 0x2480e50
    static void Construct();
};

// Linux XP2 RVA 0x2436d00
struct GovernorEffect : Simulation::Modifiers::ObjectEffectAdapter {
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    virtual bool Apply(GameCore::Governor::Instance&) = 0;
    virtual bool Remove(GameCore::Governor::Instance&) = 0;

public:
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    // XP2 declaration 0x25834f0
    static void Construct();
};

// Linux XP2 RVA 0x2436f10
struct TradeRouteEffect : Simulation::Modifiers::ObjectEffectAdapter {
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    virtual bool Apply(GameCore::Trade::Route&) = 0;
    virtual bool Remove(GameCore::Trade::Route&) = 0;

public:
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    // XP2 declaration 0x2592790
    static void Construct();
};

// Linux XP2 RVA 0x24366a0
struct AllianceEffect : Simulation::Modifiers::ObjectEffectAdapter {
    explicit AllianceEffect(Simulation::Initialization::Initializer& game) : game(game) {}
    Simulation::Initialization::Initializer& game;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    virtual bool Apply(GameCore::Player::Instance&, GameCore::Player::Instance&) = 0;
    virtual bool Remove(GameCore::Player::Instance&, GameCore::Player::Instance&) = 0;

public:
    // XP2 declaration 0x2597930
    static void Construct();
};

// Linux XP2 RVA 0x2434e30
struct UnitEffect : Simulation::Modifiers::ObjectEffectAdapter {
    using Unit = GameCore::Unit::Instance;
    explicit UnitEffect(Simulation::Modifiers::AttachmentBindings& data) : data_(data) {}
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    virtual bool Apply(const Unit&) = 0;
    virtual bool Remove(const Unit&);
protected:
    Simulation::Modifiers::AttachmentBindings& data_;

public:
    // XP2 declaration 0x2424860
    static void Construct();
};

// Linux XP2 RVA 0x2432d90
class AdjustUnitDamage final : public UnitEffect {
public:
    explicit AdjustUnitDamage(Simulation::Modifiers::AttachmentBindings&);
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    Simulation::Modifiers::Id amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2434d50
class RestoreUnitMovement final : public UnitEffect {
public:
    explicit RestoreUnitMovement(Simulation::Modifiers::AttachmentBindings&);
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    bool movement_only_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x24331a0
class AdjustUnitIgnoreResourceMaintenance final : public UnitEffect {
public:
    explicit AdjustUnitIgnoreResourceMaintenance(Simulation::Modifiers::AttachmentBindings&);
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    bool ignore_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2433af0 0x2433b20
class AttachModifierEffect final : public Simulation::Modifiers::ObjectEffectAdapter {
public:
    explicit AttachModifierEffect(Simulation::Modifiers::AttachmentBindings& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    bool SupportsRemove() const override;
private:
    Simulation::Modifiers::AttachmentBindings& data_;
    GameEffects::ModifierSystem* system_ = nullptr;
    std::string id_;
    Simulation::Modifiers::ModifierArguments arguments_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24d0d00
    static void Construct();
};

// Linux XP2 RVA 0x2438740 0x2438770
class AttachModifierIfPromotionClassMatches final : public UnitEffect {
public:
    using UnitEffect::UnitEffect;
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    GameEffects::ModifierSystem* system_ = nullptr;
    std::string id_;
    std::uint32_t promotion_class_ = UINT32_MAX;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2616e80
    static void Construct();
};

// Linux XP2 RVA 0x2438790 0x24387c0
class AttachModifierToMinorCivBonusType final : public Simulation::Modifiers::ObjectEffectAdapter {
public:
    explicit AttachModifierToMinorCivBonusType(Simulation::Modifiers::AttachmentBindings& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
private:
    Simulation::Modifiers::AttachmentBindings& data_;
    GameEffects::ModifierSystem* system_ = nullptr;
    std::string id_;
    Simulation::Modifiers::Id bonus_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2617400
    static void Construct();
};

// Linux XP2 RVA 0x24387e0 0x2438810
class AttachModifierToPlayerType final : public Simulation::Modifiers::ObjectEffectAdapter {
public:
    explicit AttachModifierToPlayerType(Simulation::Modifiers::AttachmentBindings& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
private:
    Simulation::Modifiers::AttachmentBindings& data_;
    GameEffects::ModifierSystem* system_ = nullptr;
    std::string id_;
    Simulation::Modifiers::Id player_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2617980
    static void Construct();
};

} // namespace GameEffects::Effects
