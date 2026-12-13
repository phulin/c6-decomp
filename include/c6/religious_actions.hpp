#pragma once

#include "c6/unit_commands.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/unit_operations.hpp"

namespace c6::congress { struct Player; }
namespace c6::relics { struct Player; }

namespace c6::religious_actions {

namespace ops = skip_turn;
namespace cmd = unit_commands;
using initialization::Occupant;
using initialization::StartingUnit;
using initialization::Id;
using initialization::Hash;
using Location = cmd::Upgrade::Location;
inline constexpr Hash condemn = 0xdc60e164, dissent = 0xb45e3413, failures = 0x87150719;

struct AdjustAnyoneCondemnsFavor {
    Id amount = 1, type = -1;
    bool Initialize(std::optional<Id> amount_q8 = {}, Id religion = -1);
    bool Apply(religion::GameReligion&) const;
    bool Remove(religion::GameReligion&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAnyoneCondemnsFavor
public:
    // XP2 declaration 0x2437430
    virtual ~AdjustAnyoneCondemnsFavor();  // virtual slot 0
    // XP2 declaration 0x25e5430
    AdjustAnyoneCondemnsFavor();
    // XP2 declaration 0x23cd9a0
    static const char * GetTypeName();
    // XP2 declaration 0x23cd9b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCondemnProhibited {
    bool prohibited = true;
    Id type = -1;
    bool Initialize(std::optional<Id> prohibited_q8 = {}, Id religion = -1);
    bool Apply(religion::GameReligion&) const;
    bool Remove(religion::GameReligion&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCondemnProhibited
public:
    // XP2 declaration 0x2437810
    virtual ~AdjustCondemnProhibited();  // virtual slot 0
    // XP2 declaration 0x25efaa0
    AdjustCondemnProhibited();
    // XP2 declaration 0x23cfa80
    static const char * GetTypeName();
    // XP2 declaration 0x23cfa90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustReligiousCombatLoss {
    Id reduction = 0;
    bool Initialize(std::optional<Id> reduction_q8 = {});
    bool Apply(religion::PlayerReligion&) const;
    bool Remove(religion::PlayerReligion&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligiousCombatLoss
public:
    // XP2 declaration 0x24328e0
    virtual ~AdjustReligiousCombatLoss();  // virtual slot 0
    // XP2 declaration 0x24a99a0
    AdjustReligiousCombatLoss();
    // XP2 declaration 0x2353980
    static const char * GetTypeName();
    // XP2 declaration 0x2353990
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityReligiousCombatBonus {
    Id amount = 0;
    bool Initialize(std::optional<Id> amount_q8 = {});
    bool Apply(religion::CityReligion&) const;
    bool Remove(religion::CityReligion&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligiousCombatBonus
public:
    // XP2 declaration 0x2435bf0
    virtual ~AdjustCityReligiousCombatBonus();  // virtual slot 0
    // XP2 declaration 0x257d2f0
    AdjustCityReligiousCombatBonus();
    // XP2 declaration 0x23a37e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a37f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitsReligiousStrengthByReligionType {
    Id index = -1, amount = 0;
    bool Initialize(std::optional<Id> amount_q8 = {}, Id religion_index = -1);
    bool Apply(religion::PlayerReligion&) const;
    bool Remove(religion::PlayerReligion&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitsReligiousStrengthByRelionType
public:
    // XP2 declaration 0x24386c0
    virtual ~AdjustUnitsReligiousStrengthByReligionType();  // virtual slot 0
    // XP2 declaration 0x2615900
    AdjustUnitsReligiousStrengthByReligionType();
    // XP2 declaration 0x23d8740
    static const char * GetTypeName();
    // XP2 declaration 0x23d8750
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityReligionIgnoreCombat {
    bool enable = false;
    bool Initialize(std::optional<bool> enabled = {});
    bool Apply(religion::CityReligion&) const;
    bool Remove(religion::CityReligion&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligionIgnoreCombat
public:
    // XP2 declaration 0x2435b90
    virtual ~AdjustCityReligionIgnoreCombat();  // virtual slot 0
    // XP2 declaration 0x257c2d0
    AdjustCityReligionIgnoreCombat();
    // XP2 declaration 0x23a3560
    static const char * GetTypeName();
    // XP2 declaration 0x23a3570
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitDirectLoyaltyDamage {
    Id amount = 0;
    bool Initialize(std::optional<Id> amount_q8 = {});
    bool Apply(movement::Unit&, Id maximum = 30) const;
    bool Remove(movement::Unit&, Id maximum = 30) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDirectLoyaltyDamage
public:
    // XP2 declaration 0x2436520
    virtual ~AdjustUnitDirectLoyaltyDamage();  // virtual slot 0
    // XP2 declaration 0x2594880
    AdjustUnitDirectLoyaltyDamage();
    // XP2 declaration 0x23a9350
    static const char * GetTypeName();
    // XP2 declaration 0x23a9360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Notice {
    static constexpr Hash type = 0x3f11d594;
    Occupant victim, actor;
    PlotCoord location;
};

struct Rules {
    unit_lifetime::Manager& lifetime;
    combat::HealthEffects& health;
    cmd::Manager& commands;
    Id heal_amount = 40, victory_pressure = 250, capture_pressure = 125;
    Id victory_range = 6, capture_range = 6;
    std::function<bool(Id owner)> observer_can_see{};
    std::function<bool(PlotCoord)> local_visibility{};
    std::function<void(const StartingUnit&, Id count)> healed{};
    std::function<void(Notice)> notify{};
    std::function<congress::Player&(Id)> congress{};
    std::function<bool(const StartingUnit&)> has_spread_dissent{};
    std::function<const relics::Player&(Id)> relics{};

    void SpreadReligiousPressure(Id winner, Id loser, PlotCoord, Id responsible,
                                 Id gain, Id loss_q8, Id radius) const;
    void ApplyReligiousCombatImpact(Id winner, Id loser, PlotCoord, Id responsible, bool capture) const;
};

struct ReligiousHeal final : ops::BaseHandler {
    Rules& rules;
    explicit ReligiousHeal(Rules&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static ops::Request MakeRequest(const ops::Context&);
    static std::unique_ptr<ReligiousHeal> Create(Rules&);
    static bool Register(unit_operations::Registry&, Rules&);
    [[nodiscard]] std::vector<Occupant> GetHealTargets(const ops::Manager&) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ReligiousHeal
public:
    // XP2 declaration 0x2da8ab0
    virtual ~ReligiousHeal();  // virtual slot 0
#endif // XP2 scaffold
};

struct CondemnHeretic : cmd::BaseHandler {
    Rules& rules;
    explicit CondemnHeretic(Rules&);
    static std::unique_ptr<CondemnHeretic> Create(Rules&);
    static void Register(Rules&);
    using BaseHandler::MakeRequest;
    static cmd::Request MakeRequest(const cmd::Manager&);
    bool CanStart(const cmd::Actor&, const cmd::Command&, bool, cmd::Values*) override;
    void Start(cmd::Actor&, const cmd::Command&) override;

protected:
    bool CheckTargets(const cmd::Actor&, bool preview, cmd::Values*, bool expansion) const;
    void Execute(cmd::Actor&, const cmd::Command&, bool expansion);

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::CondemnHeretic
public:
    // XP2 declaration 0x2d7f970
    virtual ~CondemnHeretic();  // virtual slot 0
#endif // XP2 scaffold
};

struct XP2CondemnHeretic final : CondemnHeretic {
    explicit XP2CondemnHeretic(Rules&);
    static std::unique_ptr<XP2CondemnHeretic> Create(Rules&);
    static void Register(Rules&);
    bool CanStart(const cmd::Actor&, const cmd::Command&, bool, cmd::Values*) override;
    void Start(cmd::Actor&, const cmd::Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::CondemnHeretic
public:
    // XP2 declaration 0x2d930e0
    virtual ~XP2CondemnHeretic();  // virtual slot 0
#endif // XP2 scaffold
};

void ChangeActionCharges(StartingUnit&, Id delta, ops::Effects&);

struct SpreadDissent final : cmd::BaseHandler {
    Rules& rules;
    explicit SpreadDissent(Rules&);
    static std::unique_ptr<SpreadDissent> Create(Rules&);
    static void Register(Rules&);
    static Id GetCommandType(const cmd::Manager&);
    static bool MakeRequests(const cmd::Manager&, PlotCoord, cmd::Request&);
    static Location& EditParameters(const std::shared_ptr<cmd::Parameters>&);
    std::shared_ptr<cmd::Parameters> MakeParameters() const override;
    void InspectTarget(const StartingUnit&, const Map::Plot&, bool& found) const;
    bool CanStart(const cmd::Actor&, const cmd::Command&, bool, cmd::Values*) override;
    void Start(cmd::Actor&, const cmd::Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::SpreadDissent
public:
    // XP2 declaration 0x2d914e0
    virtual ~SpreadDissent();  // virtual slot 0
    // No separate body
    static const c6::religious_actions::SpreadDissent::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef);
#endif // XP2 scaffold
};

} // namespace c6::religious_actions
