#include "GameEffects/Effects/GrantYieldPerExcessLuxuries.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Player/Resources.hpp"

#include <stdexcept>

namespace GameEffects::Effects {

GrantYieldPerExcessLuxuries::GrantYieldPerExcessLuxuries(Simulation::Modifiers::CityRewardBindings& data)
    : data(data) {}

// Linux XP2 RVA 0x236ef30
bool GrantYieldPerExcessLuxuries::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data.functions;
    yield = args.GetYieldIndex("YieldType", data.yield_types, -1);
    amount = Simulation::PlayerEffects::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236eff0
bool GrantYieldPerExcessLuxuries::Apply(GameCore::City::Instance& city) {
    auto& grants = data.world.game.grants;
    const auto owner = city.GetOwner();
    const auto* player = grants.game.GetPlayer(owner);
    const auto* resources = player ? player->GetResources() : nullptr;
    if (!resources) throw std::logic_error("missing city owner resources");
    const auto excess = resources->CalculateExcessLuxuries();
    const auto total = grants.AdjustForGameSpeed(static_cast<Simulation::Modifiers::Id>(std::uint32_t(amount) * excess));
    grants.GrantYield(owner, yield, static_cast<Simulation::Modifiers::Id>(std::uint32_t(total) << 8), data.world.yields.defs.types);
    return true;
}

// Linux XP2 RVA 0x236f060
bool GrantYieldPerExcessLuxuries::Remove(GameCore::City::Instance&) { return false; }

// Linux XP2 RVA 0x236f070
bool GrantYieldPerExcessLuxuries::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236ef10
const char* GrantYieldPerExcessLuxuries::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_EXCESS_LUXURIES"; }

// Linux XP2 RVA 0x236ef20
void GrantYieldPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f3060
void GrantYieldPerExcessLuxuries::Construct() {
    /* XP2 assembly
    0x24f3060: push   rbx
    0x24f3061: mov    rbx,rdi
    0x24f3064: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f3069: mov    rax,QWORD PTR [rip+0x161e820]        # 3b11890 <vtable for GameEffects::Effects::GrantYieldPerExcessLuxuries+0xc7e28>
    0x24f3070: add    rax,0x10
    0x24f3074: mov    QWORD PTR [rbx],rax
    0x24f3077: pop    rbx
    0x24f3078: ret
    */
    ::xp2::unimplemented(0x24f3060);
}

} // namespace GameEffects::Effects
