#include "GameEffects/Effects/GrantTourismPerExcessLuxuries.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Player/Resources.hpp"

#include <stdexcept>

namespace GameEffects::Effects {

GrantTourismPerExcessLuxuries::GrantTourismPerExcessLuxuries(Simulation::Modifiers::CityRewardBindings& data)
    : data(data) {}

// Linux XP2 RVA 0x236d720
bool GrantTourismPerExcessLuxuries::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data.functions;
    amount = Simulation::PlayerEffects::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236d7a0
bool GrantTourismPerExcessLuxuries::Apply(GameCore::City::Instance& city) {
    auto& grants = data.world.game.grants;
    const auto owner = city.GetOwner();
    auto* player = grants.game.GetPlayer(owner);
    const auto* resources = player ? player->GetResources() : nullptr;
    if (!resources) throw std::logic_error("missing city owner resources");
    const auto excess = resources->CalculateExcessLuxuries();
    const auto total = grants.AdjustForGameSpeed(static_cast<Simulation::Modifiers::Id>(std::uint32_t(amount) * excess));
    const auto& world = data.tourism(owner);
    for (const auto& other : world.alive_majors) {
        if (other.id == city.GetOwner()) continue;
        player->EditCulture()->ChangeTourismOn(other.id, static_cast<Simulation::Modifiers::Id>(std::uint32_t(total) << 8));
        player->EditCulture()->RecomputeTourismOn(grants.civics, world, other);
    }
    return true;
}

// Linux XP2 RVA 0x236d8c0
bool GrantTourismPerExcessLuxuries::Remove(GameCore::City::Instance&) { return false; }

// Linux XP2 RVA 0x236d8d0
bool GrantTourismPerExcessLuxuries::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236d700
const char* GrantTourismPerExcessLuxuries::GetTypeName() { return "EFFECT_GRANT_TOURISM_PER_EXCESS_LUXURIES"; }

// Linux XP2 RVA 0x236d710
void GrantTourismPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24efa30
void GrantTourismPerExcessLuxuries::Construct() {
    /* XP2 assembly
    0x24efa30: push   rbx
    0x24efa31: mov    rbx,rdi
    0x24efa34: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24efa39: mov    rax,QWORD PTR [rip+0x1627e00]        # 3b17840 <vtable for GameEffects::Effects::GrantTourismPerExcessLuxuries+0xce408>
    0x24efa40: add    rax,0x10
    0x24efa44: mov    QWORD PTR [rbx],rax
    0x24efa47: pop    rbx
    0x24efa48: ret
    */
    ::xp2::unimplemented(0x24efa30);
}

} // namespace GameEffects::Effects
