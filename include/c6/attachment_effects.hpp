#pragma once

#include "c6/modifier_arguments.hpp"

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

    [[nodiscard]] std::optional<EffectFactory> Factory(std::uint32_t type, std::string_view name);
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
