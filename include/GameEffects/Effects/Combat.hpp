#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"

#include <string>

namespace Simulation::CityTransfer { struct World; }
namespace GameCore::City { struct Instance; }
namespace Simulation::Initialization { struct GrantPlayer; struct Initializer; }
namespace Simulation::RangedOperations { struct Actor; struct PromotionClasses; }

namespace GameEffects::Effects {

// The host supplies definition indices and signed Q8 numeric arguments.
// Linux XP2 RVA 0x2431f60
struct AdjustNumUnitsSupported {
    std::int32_t building = -1, amount = 0;
    bool Initialize(std::int32_t building_type = -1, std::int32_t amount_q8 = 0);
    bool Apply(GameCore::City::Instance&, const Simulation::CityTransfer::World&);
    bool Remove(GameCore::City::Instance&, const Simulation::CityTransfer::World&);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2492140
    static void Construct();
};

// Linux XP2 RVA 0x2432bd0
struct AdjustUnitAttackRange {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(GameCore::Unit::Instance&) const;
    bool Remove(GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b1140
    static void Construct();
};

// Linux XP2 RVA 0x24384a0
struct AdjustUnitBypassWallsPromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(Simulation::RangedOperations::Actor&, const Simulation::RangedOperations::PromotionClasses&) const;
    bool Remove(Simulation::RangedOperations::Actor&, const Simulation::RangedOperations::PromotionClasses&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2610da0
    static void Construct();
};

// Linux XP2 RVA 0x2438510
struct AdjustUnitEnableWallAttackPromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(Simulation::RangedOperations::Actor&, const Simulation::RangedOperations::PromotionClasses&) const;
    bool Remove(Simulation::RangedOperations::Actor&, const Simulation::RangedOperations::PromotionClasses&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2611860
    static void Construct();
};

// Linux XP2 RVA 0x2438550
struct AdjustUnitEnableWallAttackWholeGamePromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(Simulation::Initialization::GrantPlayer&) const;
    bool Remove(Simulation::Initialization::GrantPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2612320
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Combat {

// Resolve the owner interfaces on each call. The global game provides the
// calendar and player counts. Property fallback requires the owner's game.
struct ProposalBindings {
    const Initialization::Initializer& game;
    std::function<const GameCore::Player::Instance*(const Modifiers::Object&)> player{};
    std::function<const GameCore::Unit::Instance*(const Modifiers::Object&)> unit{};
    std::function<const Initialization::Initializer*(const Modifiers::Object&)> owner_game{};
    std::function<std::optional<Modifiers::Collections::AllianceReference>(const Modifiers::Object&)> alliance{};
    std::function<std::int32_t(std::string_view)> unit_type{}, yield_type{};
    std::span<const GameEffects::ArgumentFunction> functions{};
    // Required by effects registered through the native IModifierEffectFactory.
    GameEffects::Instance* effects = nullptr;
    [[nodiscard]] Modifiers::EffectFactory AdjacentUnitFactory(std::uint32_t type) const;
    [[nodiscard]] std::optional<Modifiers::EffectFactory> Factory(std::uint32_t type, std::string_view name) const;
};

class ProposalEffect : public Simulation::Modifiers::ObjectEffectAdapter {
public:
    explicit ProposalEffect(const ProposalBindings& bindings, const Modifiers::Object& owner = {}) : data_(bindings) {
        context = owner;
    }
protected:
    using Object = Modifiers::Object;
    using Definition = Modifiers::Definition;
    using Id = Modifiers::Id;
    const ProposalBindings& data_;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24323a0 0x24323d0
class AdjustPlayerStrengthModifier final : public Simulation::Combat::ProposalEffect {
public:
    explicit AdjustPlayerStrengthModifier(const Simulation::Combat::ProposalBindings& bindings, const Object& owner = {})
        : Simulation::Combat::ProposalEffect(bindings), owner_(owner) {}
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    void AttachModifier(Id) override;
    void DetachModifier(Id) override;
    void BeforeUpdate(Id) override;
    void AfterUpdate(Id) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    bool SupportsRemove() const override;
private:
    std::string modifier_id_;
    Object owner_;
    Id amount_ = 0, stack_percent_ = 100, max_ = INT32_MAX;
    std::uint32_t key_ = UINT32_MAX;
    Id scalar_q8_ = 256, advanced_start_ = 0;
    bool inverse_ = false;
    Id total_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2350940
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x249cfe0
    static void Construct();
};

// Linux XP2 RVA 0x2435870 0x24358a0
class AdjustAlliancePlayerStrengthModifier final : public Simulation::Combat::ProposalEffect {
public:
    using Simulation::Combat::ProposalEffect::ProposalEffect;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    Id amount_ = 0;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2574c30
    static void Construct();
};

// Linux XP2 RVA 0x24358c0 0x24358f0
class AdjustAttackerStrengthModifier final : public Simulation::Combat::ProposalEffect {
public:
    using Simulation::Combat::ProposalEffect::ProposalEffect;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    std::string name_;
    Id amount_ = 0, stack_percent_ = 100;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25751a0
    static void Construct();
};

// Linux XP2 RVA 0x2435d10 0x2435d40
class AdjustDefenderStrengthModifier final : public Simulation::Combat::ProposalEffect {
public:
    using Simulation::Combat::ProposalEffect::ProposalEffect;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    std::string name_;
    Id amount_ = 0, stack_percent_ = 100;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25803a0
    static void Construct();
};

// Linux XP2 RVA 0x24364b0 0x24364e0
class AdjustUnitCombatUnitCapture final : public Simulation::Combat::ProposalEffect {
public:
    explicit AdjustUnitCombatUnitCapture(const Simulation::Combat::ProposalBindings& bindings, const Object& owner = {})
        : Simulation::Combat::ProposalEffect(bindings), owner_(owner) {}
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    std::string modifier_id_;
    Object owner_;
    bool capture_ = false;
    Id type_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2593db0
    static void Construct();
};

// Linux XP2 RVA 0x2438660 0x2438680
class AdjustUnitPostCombatYield final : public Simulation::Combat::ProposalEffect {
public:
    using Simulation::Combat::ProposalEffect::ProposalEffect;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    void AttachModifier(Id) override;
    void DetachModifier(Id) override;
    bool Remove(const Object&) override;
    void BeforeUpdate(Id) override;
    void AfterUpdate(Id) override;
    bool SupportsRemove() const override;
private:
    Id yield_ = -1, percent_ = 0;
    bool earlier_ = false, religious_ = false;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8630
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
    // XP2 declaration 0x2614e40
    static void Construct();
};

} // namespace GameEffects::Effects
