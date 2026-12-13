#pragma once

#include "c6/modifier_arguments.hpp"

namespace c6 { struct DistrictWork; }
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

#if 0 // XP2 scaffold
// GameEffects::Effects::BaseEffect
public:
    // XP2 declaration 0x243bc60
    BaseEffect();
    // No separate body
    BaseEffect(const GameEffects::Effects::BaseEffect &);
    // No separate body
    BaseEffect(GameEffects::Effects::BaseEffect &&);
    // No separate body
    GameEffects::Effects::BaseEffect & operator=(const GameEffects::Effects::BaseEffect &);
    // No separate body
    GameEffects::Effects::BaseEffect & operator=(GameEffects::Effects::BaseEffect &&);
    // XP2 declaration 0x2430a30
    // XP2 declaration 0x2431c70
    virtual ~BaseEffect();  // virtual slot 0
    // XP2 declaration 0x2327d40
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
    // XP2 declaration 0x2327d50
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;  // virtual slot 9
    // XP2 declaration 0x2327d60
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;  // virtual slot 10
#endif // XP2 scaffold
};

Effect BindEffect(const std::shared_ptr<BaseEffect>& effect);

EffectFactory MakeEffectFactory(std::uint32_t type, std::function<std::shared_ptr<BaseEffect>()> make);

struct DoNothing final : BaseEffect {
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool SupportsRemove() const override;

#if 0 // XP2 scaffold
// GameEffects::Effects::DoNothing
public:
    // XP2 declaration 0x2430a40
    virtual ~DoNothing();  // virtual slot 0
    // XP2 declaration 0x243fdf0
    DoNothing();
    // XP2 declaration 0x2327d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AttachmentBindings {
    ModifierSystem* system;
    const initialization::StartingGrants& grants;
    const initialization::MinorCivBonuses& bonuses;
    std::function<Object(const initialization::Player&)> player_object;
    std::function<Object(const initialization::StartingUnit&)> unit_object;
    std::function<const initialization::StartingUnit*(const Object&)> unit;

    // Optional definition resolvers and registered numeric functions.
    std::function<std::uint32_t(const Definition&)> promotion_class{};
    std::function<Id(const Definition&)> minor_bonus{};
    std::span<const ArgumentFunction> functions{};
    // Optional damage callbacks when the owner's unit end-turn service is absent.
    combat::HealthEffects* health = nullptr;

    [[nodiscard]] std::optional<EffectFactory> Factory(std::uint32_t type, std::string_view name);
};

struct BeliefEffect : BaseEffect {
    using Reference = std::pair<Id, std::pair<Id, Id>>;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(Reference) = 0;
    virtual bool Remove(Reference);
};

struct DistrictEffect : BaseEffect {
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(DistrictWork&) = 0;
    virtual bool Remove(DistrictWork&);
};

struct GovernorEffect : BaseEffect {
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(governors::Instance&) = 0;
    virtual bool Remove(governors::Instance&) = 0;
};

struct TradeRouteEffect : BaseEffect {
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(trade::Route&) = 0;
    virtual bool Remove(trade::Route&) = 0;
};

struct AllianceEffect : BaseEffect {
    explicit AllianceEffect(initialization::Initializer& game) : game(game) {}
    initialization::Initializer& game;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(initialization::Player&, initialization::Player&) = 0;
    virtual bool Remove(initialization::Player&, initialization::Player&) = 0;
};

struct CityEffect : BaseEffect {
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    virtual bool Apply(found_city::Record&) = 0;
    virtual bool Remove(found_city::Record&);

#if 0 // XP2 scaffold
// GameEffects::Effects::CityEffect
public:
    // XP2 declaration 0x2468510
    CityEffect();
    // No separate body
    CityEffect(const GameEffects::Effects::CityEffect &);
    // No separate body
    CityEffect(GameEffects::Effects::CityEffect &&);
    // No separate body
    GameEffects::Effects::CityEffect & operator=(const GameEffects::Effects::CityEffect &);
    // No separate body
    GameEffects::Effects::CityEffect & operator=(GameEffects::Effects::CityEffect &&);
    // XP2 declaration 0x2433b90
    virtual ~CityEffect();  // virtual slot 0
    // No separate body
    virtual bool Apply(GameEffects::CityReference) = 0;  // virtual slot 13
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::UnitEffect
public:
    // XP2 declaration 0x2424860
    UnitEffect();
    // No separate body
    UnitEffect(const GameEffects::Effects::UnitEffect &);
    // No separate body
    UnitEffect(GameEffects::Effects::UnitEffect &&);
    // No separate body
    GameEffects::Effects::UnitEffect & operator=(const GameEffects::Effects::UnitEffect &);
    // No separate body
    GameEffects::Effects::UnitEffect & operator=(GameEffects::Effects::UnitEffect &&);
    // XP2 declaration 0x2434e30
    virtual ~UnitEffect();  // virtual slot 0
    // No separate body
    virtual bool Apply(GameEffects::UnitReference) = 0;  // virtual slot 13
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDamage
public:
    // XP2 declaration 0x2432d90
    virtual ~AdjustUnitDamage();  // virtual slot 0
    // XP2 declaration 0x23569b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::RestoreUnitMovement
public:
    // XP2 declaration 0x2434d50
    virtual ~RestoreUnitMovement();  // virtual slot 0
    // XP2 declaration 0x23710a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance
public:
    // XP2 declaration 0x24331a0
    virtual ~AdjustUnitIgnoreResourceMaintenance();  // virtual slot 0
    // XP2 declaration 0x2358930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierEffect
public:
    // XP2 declaration 0x24d0d00
    AttachModifierEffect();
    // No separate body
    AttachModifierEffect(const GameEffects::Effects::AttachModifierEffect &);
    // No separate body
    AttachModifierEffect(GameEffects::Effects::AttachModifierEffect &&);
    // No separate body
    GameEffects::Effects::AttachModifierEffect & operator=(const GameEffects::Effects::AttachModifierEffect &);
    // No separate body
    GameEffects::Effects::AttachModifierEffect & operator=(GameEffects::Effects::AttachModifierEffect &&);
    // XP2 declaration 0x2433af0
    // XP2 declaration 0x2433b20
    virtual ~AttachModifierEffect();  // virtual slot 0
    // XP2 declaration 0x235e380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierIfPromotionClassMatches
public:
    // XP2 declaration 0x2438740
    // XP2 declaration 0x2438770
    virtual ~AttachModifierIfPromotionClassMatches();  // virtual slot 0
    // XP2 declaration 0x2616e80
    AttachModifierIfPromotionClassMatches();
    // XP2 declaration 0x23d8c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierToMinorCivBonusType
public:
    // XP2 declaration 0x2617400
    AttachModifierToMinorCivBonusType();
    // No separate body
    AttachModifierToMinorCivBonusType(const GameEffects::Effects::AttachModifierToMinorCivBonusType &);
    // No separate body
    AttachModifierToMinorCivBonusType(GameEffects::Effects::AttachModifierToMinorCivBonusType &&);
    // No separate body
    GameEffects::Effects::AttachModifierToMinorCivBonusType & operator=(const GameEffects::Effects::AttachModifierToMinorCivBonusType &);
    // No separate body
    GameEffects::Effects::AttachModifierToMinorCivBonusType & operator=(GameEffects::Effects::AttachModifierToMinorCivBonusType &&);
    // XP2 declaration 0x2438790
    // XP2 declaration 0x24387c0
    virtual ~AttachModifierToMinorCivBonusType();  // virtual slot 0
    // XP2 declaration 0x23d8fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierToPlayerType
public:
    // XP2 declaration 0x2617980
    AttachModifierToPlayerType();
    // No separate body
    AttachModifierToPlayerType(const GameEffects::Effects::AttachModifierToPlayerType &);
    // No separate body
    AttachModifierToPlayerType(GameEffects::Effects::AttachModifierToPlayerType &&);
    // No separate body
    GameEffects::Effects::AttachModifierToPlayerType & operator=(const GameEffects::Effects::AttachModifierToPlayerType &);
    // No separate body
    GameEffects::Effects::AttachModifierToPlayerType & operator=(GameEffects::Effects::AttachModifierToPlayerType &&);
    // XP2 declaration 0x24387e0
    // XP2 declaration 0x2438810
    virtual ~AttachModifierToPlayerType();  // virtual slot 0
    // XP2 declaration 0x23d9450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::modifiers
