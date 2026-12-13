#pragma once

#include "c6/found_religion.hpp"
#include "c6/unit_operations.hpp"

namespace c6::unit_owner { struct Manager; }

namespace c6::apostle_operations {

namespace ops = skip_turn;
using unit_operations::Hash;
using unit_operations::Id;
using unit_operations::Registry;
using Unit = initialization::StartingUnit;

struct Definition {
    bool evangelize = false, inquisition = false;
    [[nodiscard]] bool IsEvangelizeBelief() const;
    void SetIsEvangelizeBelief(bool);
    [[nodiscard]] bool IsLaunchInquisition() const;
    void SetIsLaunchInquisition(bool);
};

struct AdjustInquisitionStartCharges {
    Id amount = -1;
    bool Initialize(std::optional<religion::Q8> amount_q8 = {});
    bool Apply(religion::PlayerReligion&) const;
    bool Remove(religion::PlayerReligion&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustInquisitionStartCharges
public:
    // XP2 declaration 0x2435ed0
    virtual ~AdjustInquisitionStartCharges();  // virtual slot 0
    // XP2 declaration 0x2583fd0
    AdjustInquisitionStartCharges();
    // XP2 declaration 0x23a5500
    static const char * GetTypeName();
    // XP2 declaration 0x23a5510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitConvertsBarbarians {
    Id converts = 0;
    bool Initialize(std::optional<bool> value = {});
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitConvertsBarbarians
public:
    // XP2 declaration 0x2432d40
    // XP2 declaration 0x2432d70
    virtual ~AdjustUnitConvertsBarbarians();  // virtual slot 0
    // XP2 declaration 0x24b4710
    AdjustUnitConvertsBarbarians();
    // XP2 declaration 0x23568b0
    static const char * GetTypeName();
    // XP2 declaration 0x23568c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

enum class Failure { charges, territory };

struct Rules {
    found_city::World& world;
    religion::FoundingEffects& effects;
    std::span<const Definition> definitions; // Indexed as in StartingGrants::types.
    std::function<void(Id owner, Id religion)> inquisition_launched{};
    unit_owner::Manager* transfer = nullptr;
    bool observer_can_see_player = false;
    bool visible_to_local_player = false;
    std::vector<Failure>* failures = nullptr; // Optional reports for key 0x87150719.
};

struct EvangelizeBelief final : ops::BaseHandler {
    explicit EvangelizeBelief(Rules&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<EvangelizeBelief> Create(Rules&);
    static bool Register(Registry&, Rules&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

private:
    Rules& rules;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::EvangelizeBelief
public:
    // XP2 declaration 0x2d9d0a0
    virtual ~EvangelizeBelief();  // virtual slot 0
#endif // XP2 scaffold
};

struct LaunchInquisition final : ops::BaseHandler {
    explicit LaunchInquisition(Rules&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<LaunchInquisition> Create(Rules&);
    static bool Register(Registry&, Rules&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

private:
    Rules& rules;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::LaunchInquisition
public:
    // XP2 declaration 0x2da0400
    virtual ~LaunchInquisition();  // virtual slot 0
#endif // XP2 scaffold
};

struct ConvertBarbarians final : ops::BaseHandler {
    explicit ConvertBarbarians(Rules&);
    static Hash GetOperationHash();
    static Id GetOperationType(const ops::Context&);
    static std::unique_ptr<ConvertBarbarians> Create(Rules&);
    static bool Register(Registry&, Rules&);
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

private:
    Rules& rules;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ConvertBarbarians
public:
    // XP2 declaration 0x2d9b910
    virtual ~ConvertBarbarians();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::apostle_operations
