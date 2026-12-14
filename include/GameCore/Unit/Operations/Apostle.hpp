#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/Unit.hpp"

#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace Simulation::UnitOwner { struct Manager; }

namespace Simulation::ApostleOperations {

namespace ops = SkipTurn;
using UnitOperations::Hash;
using UnitOperations::Id;
using UnitOperations::Registry;
using Unit = GameCore::Unit::Instance;

using Definition = GameCore::Definition::Unit;

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435ed0
struct AdjustInquisitionStartCharges {
    Simulation::ApostleOperations::Id amount = -1;
    bool Initialize(std::optional<Simulation::Religion::Q8> amount_q8 = {});
    bool Apply(GameCore::Player::Religion&) const;
    bool Remove(GameCore::Player::Religion&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2583fd0
    static void Construct();
};

// Linux XP2 RVA 0x2432d40 0x2432d70
struct AdjustUnitConvertsBarbarians {
    Simulation::ApostleOperations::Id converts = 0;
    const GameEffects::ModifierObjectReference owner{};
    bool Initialize(std::optional<bool> value = {});
    bool Apply(Simulation::ApostleOperations::Unit&) const;
    bool Remove(Simulation::ApostleOperations::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b4710
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::ApostleOperations {

enum class Failure { charges, territory };

struct Rules {
    GameCore::City::Placement& world;
    Simulation::Religion::FoundingEffects& effects;
    std::span<const Definition> definitions; // Indexed as in StartingGrants::types.
    std::function<void(Id owner, Id religion)> inquisition_launched{};
    UnitOwner::Manager* transfer = nullptr;
    bool observer_can_see_player = false;
    bool visible_to_local_player = false;
    std::vector<Failure>* failures = nullptr; // Optional reports for key 0x87150719.
};

}

namespace GameCore::Unit::Operations {

struct EvangelizeBelief final : BaseHandler {
    explicit EvangelizeBelief(Simulation::ApostleOperations::Rules&);
    static Simulation::ApostleOperations::Hash GetOperationHash();
    static Simulation::ApostleOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<EvangelizeBelief> Create(Simulation::ApostleOperations::Rules&);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::ApostleOperations::Rules&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

private:
    Simulation::ApostleOperations::Rules& rules;

public:
    ~EvangelizeBelief() override;
};

struct LaunchInquisition final : BaseHandler {
    explicit LaunchInquisition(Simulation::ApostleOperations::Rules&);
    static Simulation::ApostleOperations::Hash GetOperationHash();
    static Simulation::ApostleOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<LaunchInquisition> Create(Simulation::ApostleOperations::Rules&);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::ApostleOperations::Rules&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

private:
    Simulation::ApostleOperations::Rules& rules;

public:
    ~LaunchInquisition() override;
};

struct ConvertBarbarians final : BaseHandler {
    explicit ConvertBarbarians(Simulation::ApostleOperations::Rules&);
    static Simulation::ApostleOperations::Hash GetOperationHash();
    static Simulation::ApostleOperations::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<ConvertBarbarians> Create(Simulation::ApostleOperations::Rules&);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::ApostleOperations::Rules&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

private:
    Simulation::ApostleOperations::Rules& rules;

public:
    ~ConvertBarbarians() override;
};

} // namespace GameCore::Unit::Operations
