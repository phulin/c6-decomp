#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/modifier_arguments.hpp"

#include <string>

namespace c6::skip_turn { struct Effects; }
namespace c6::unit_lifetime { struct Manager; }
namespace c6 { struct DistrictWork; }
namespace c6::plot_yield { struct Definitions; }
namespace c6::ranged_operations { struct World; }
namespace c6::combat { class HealthEffects; }
namespace c6::governors { struct Instance; }
namespace c6::trade { struct Route; }
namespace c6::initialization { struct Initializer; }
namespace c6::found_city { struct Record; }
namespace c6::initialization {
struct MinorCivBonuses;
struct Player;
struct StartingGrants;
struct StartingUnit;
}

namespace c6::modifiers {

struct BaseEffect {
    Object context{};
    virtual ~BaseEffect() = default;
    virtual bool Initialize(const Definition&);
    virtual void AttachModifier(Id);
    virtual void DetachModifier(Id);
    virtual void BeforeUpdate(Id);
    virtual void AfterUpdate(Id);
    virtual bool Apply(const Object&) = 0;
    virtual bool Remove(const Object&);
    [[nodiscard]] virtual bool SupportsRemove() const;

public:
    // XP2 declaration 0x2327d40
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2327d50
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2327d60
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x2430a30
    // XP2 declaration 0x2431c70
    void Destruct();
    // XP2 declaration 0x243bc60
    static void Construct();
};

Effect BindEffect(const std::shared_ptr<BaseEffect>& effect);

EffectFactory MakeEffectFactory(std::uint32_t type, std::function<std::shared_ptr<BaseEffect>()> make);

struct DoNothing final : BaseEffect {
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool SupportsRemove() const override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2430a40
    void Destruct();
    // XP2 declaration 0x243fdf0
    static void Construct();
};

struct AttachmentBindings {
    ModifierSystem* system;
    const initialization::StartingGrants& grants;
    const initialization::MinorCivBonuses& bonuses;
    std::function<Object(const initialization::Player&)> player_object;
    std::function<Object(const initialization::StartingUnit&)> unit_object;

    // Optional definition resolvers and registered numeric functions.
    std::function<std::uint32_t(const Definition&)> promotion_class{};
    std::span<const ArgumentFunction> functions{};
    // Optional damage callbacks when the owner's unit end-turn service is absent.
    combat::HealthEffects* health = nullptr;
    const plot_yield::Definitions* yields = nullptr;
    ranged_operations::World* combat_world = nullptr;
    unit_lifetime::Manager* lifetime = nullptr;
    skip_turn::Effects* unit_reports = nullptr;
    initialization::StartingUnit* EditSubject(const initialization::StartingUnit&) const;
    [[nodiscard]] std::optional<EffectFactory> Factory(std::uint32_t type, std::string_view name);
};

struct BeliefEffect : BaseEffect {
    using Reference = std::pair<Id, std::pair<Id, Id>>;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(Reference) = 0;
    virtual bool Remove(Reference);

public:
    // XP2 declaration 0x2433b60
    void Destruct();
    // XP2 declaration 0x246b030
    static void Construct();
};

struct DistrictEffect : BaseEffect {
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(DistrictWork&) = 0;
    virtual bool Remove(DistrictWork&);

public:
    // XP2 declaration 0x2434260
    void Destruct();
    // XP2 declaration 0x2480e50
    static void Construct();
};

struct GovernorEffect : BaseEffect {
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(governors::Instance&) = 0;
    virtual bool Remove(governors::Instance&) = 0;

public:
    // XP2 declaration 0x23adf00
    bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2436d00
    void Destruct();
    // XP2 declaration 0x25834f0
    static void Construct();
};

struct TradeRouteEffect : BaseEffect {
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(trade::Route&) = 0;
    virtual bool Remove(trade::Route&) = 0;

public:
    // XP2 declaration 0x23af6b0
    bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2436f10
    void Destruct();
    // XP2 declaration 0x2592790
    static void Construct();
};

struct AllianceEffect : BaseEffect {
    explicit AllianceEffect(initialization::Initializer& game) : game(game) {}
    initialization::Initializer& game;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(initialization::Player&, initialization::Player&) = 0;
    virtual bool Remove(initialization::Player&, initialization::Player&) = 0;

public:
    // XP2 declaration 0x24366a0
    void Destruct();
    // XP2 declaration 0x2597930
    static void Construct();
};

struct CityEffect : BaseEffect {
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(found_city::Record&) = 0;
    virtual bool Remove(found_city::Record&);

public:
    // XP2 declaration 0x2433b90
    void Destruct();
    // XP2 declaration 0x2468510
    static void Construct();
};

struct UnitEffect : BaseEffect {
    using Unit = initialization::StartingUnit;
    explicit UnitEffect(AttachmentBindings& data) : data_(data) {}
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(const Unit&) = 0;
    virtual bool Remove(const Unit&);
protected:
    AttachmentBindings& data_;

public:
    // XP2 declaration 0x2424860
    static void Construct();
    // XP2 declaration 0x2434e30
    void Destruct();
};

class AdjustUnitDamage final : public UnitEffect {
public:
    explicit AdjustUnitDamage(AttachmentBindings&);
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    Id amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432d90
    void Destruct();
};

class RestoreUnitMovement final : public UnitEffect {
public:
    explicit RestoreUnitMovement(AttachmentBindings&);
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    bool movement_only_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434d50
    void Destruct();
};

class AdjustUnitIgnoreResourceMaintenance final : public UnitEffect {
public:
    explicit AdjustUnitIgnoreResourceMaintenance(AttachmentBindings&);
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    bool ignore_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24331a0
    void Destruct();
};

class AttachModifierEffect final : public BaseEffect {
public:
    explicit AttachModifierEffect(AttachmentBindings& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    bool SupportsRemove() const override;
private:
    AttachmentBindings& data_;
    ModifierSystem* system_ = nullptr;
    std::string id_;
    ModifierArguments arguments_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433af0
    // XP2 declaration 0x2433b20
    void Destruct();
    // XP2 declaration 0x24d0d00
    static void Construct();
};

class AttachModifierIfPromotionClassMatches final : public UnitEffect {
public:
    using UnitEffect::UnitEffect;
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    ModifierSystem* system_ = nullptr;
    std::string id_;
    std::uint32_t promotion_class_ = UINT32_MAX;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438740
    // XP2 declaration 0x2438770
    void Destruct();
    // XP2 declaration 0x2616e80
    static void Construct();
};

class AttachModifierToMinorCivBonusType final : public BaseEffect {
public:
    explicit AttachModifierToMinorCivBonusType(AttachmentBindings& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    AttachmentBindings& data_;
    ModifierSystem* system_ = nullptr;
    std::string id_;
    Id bonus_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438790
    // XP2 declaration 0x24387c0
    void Destruct();
    // XP2 declaration 0x2617400
    static void Construct();
};

class AttachModifierToPlayerType final : public BaseEffect {
public:
    explicit AttachModifierToPlayerType(AttachmentBindings& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    AttachmentBindings& data_;
    ModifierSystem* system_ = nullptr;
    std::string id_;
    Id player_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24387e0
    // XP2 declaration 0x2438810
    void Destruct();
    // XP2 declaration 0x2617980
    static void Construct();
};

} // namespace c6::modifiers
