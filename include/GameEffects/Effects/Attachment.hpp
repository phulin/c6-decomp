#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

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

namespace GameEffects::Effects {

struct BaseEffect {
    Simulation::Modifiers::Object context{};
    // Linux XP2 RVA 0x2430a30 0x2431c70
    virtual ~BaseEffect() = default;
    virtual bool Initialize(const Simulation::Modifiers::Definition&);
    virtual void AttachModifier(Simulation::Modifiers::Id);
    virtual void DetachModifier(Simulation::Modifiers::Id);
    virtual void BeforeUpdate(Simulation::Modifiers::Id);
    virtual void AfterUpdate(Simulation::Modifiers::Id);
    virtual bool Apply(const Simulation::Modifiers::Object&) = 0;
    virtual bool Remove(const Simulation::Modifiers::Object&);
    [[nodiscard]] virtual bool SupportsRemove() const;

public:
    // XP2 declaration 0x2327d40
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x243bc60
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Modifiers {

Effect BindEffect(const std::shared_ptr<GameEffects::Effects::BaseEffect>& effect);

EffectFactory MakeEffectFactory(std::uint32_t type, std::function<std::shared_ptr<GameEffects::Effects::BaseEffect>()> make);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2430a40
struct DoNothing final : BaseEffect {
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
struct BeliefEffect : BaseEffect {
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
struct DistrictEffect : BaseEffect {
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    virtual bool Apply(Simulation::DistrictWork&) = 0;
    virtual bool Remove(Simulation::DistrictWork&);

public:
    // XP2 declaration 0x2480e50
    static void Construct();
};

// Linux XP2 RVA 0x2436d00
struct GovernorEffect : BaseEffect {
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
struct TradeRouteEffect : BaseEffect {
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
struct AllianceEffect : BaseEffect {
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

// Linux XP2 RVA 0x2433b90
struct CityEffect : BaseEffect {
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    virtual bool Apply(GameCore::City::Instance&) = 0;
    virtual bool Remove(GameCore::City::Instance&);

public:
    // XP2 declaration 0x2468510
    static void Construct();
};

// Linux XP2 RVA 0x2434e30
struct UnitEffect : BaseEffect {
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
class AttachModifierEffect final : public BaseEffect {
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
class AttachModifierToMinorCivBonusType final : public BaseEffect {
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
class AttachModifierToPlayerType final : public BaseEffect {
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
