#pragma once

#include "c6/modifiers/modifier_arguments.hpp"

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

};

Effect BindEffect(const std::shared_ptr<BaseEffect>& effect);

EffectFactory MakeEffectFactory(std::uint32_t type, std::function<std::shared_ptr<BaseEffect>()> make);

struct DoNothing final : BaseEffect {
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool SupportsRemove() const override;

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

};

} // namespace c6::modifiers
