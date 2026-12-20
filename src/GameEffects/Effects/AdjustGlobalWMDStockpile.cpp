#include "GameCore/Context/Globals.hpp"
#include "GameCore/Reporting/Notification.hpp"
#include "Serialization/GameStream.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameEffects/Effects/AdjustGlobalWMDStockpile.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x25f3080
AdjustGlobalWMDStockpile::AdjustGlobalWMDStockpile() = default;

// Linux XP2 RVA 0x23d0560
const char* AdjustGlobalWMDStockpile::GetTypeName() { return "EFFECT_ADJUST_GLOBAL_WMD_STOCKPILE"; }

// Linux XP2 RVA 0x23d0570
void AdjustGlobalWMDStockpile::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustGlobalWMDStockpile");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting the number of WMDs for players in the game, primarily as a result of a World Congress resolution. If TargetOnly is set to true, effect only applies to the target player. If false, effect applies to all players based on the number of WMDs the target player has.");
    info.Argument("TargetOnly")
        .Description("A boolean value indicating if the effect only pertains to the target player.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("Amount")
        .Description("If TargetOnly == true, this is the value to set the target player's WMD count(s) to.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23d0610
bool AdjustGlobalWMDStockpile::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bTargetOnly = args.GetBooleanValue("TargetOnly", false);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d06c0
bool AdjustGlobalWMDStockpile::Apply(PlayerReference object) {
    auto& target = object->EditWMDs();
    // All three sends use the resolution target, including the global branch.
    const auto notify = [object](unsigned type) {
        const int id = object->GetID();
        auto* context = GameCore::Context::Globals::GetContext();
        if (!context || &context->GetStream().game != object->game) return;
        auto& slots = context->GetStream().turns.notifications;
        if (unsigned(id) >= slots.size() || !slots[id]) return;
        const auto& binding = *slots[id];
        auto decisions = binding.decisions;
        decisions.player = id;
        decisions.turn = object->game->GetCurrentGameTurn();
        Simulation::Reporting::Send({binding.manager, decisions, binding.update, binding.effects,
                                     binding.update.automatic}, {Simulation::DecisionType(type)});
    };
    if (m_bTargetOnly) {
        const auto counts = target.GetWMDs();
        for (unsigned i = 0; i < counts.size(); ++i) {
            target.SetWeaponCount(GameCore::WMDTypes(i), m_iAmount);
            notify(0xcbdbd67b);
        }
    } else {
        for (const auto id : object->game->GetAliveMajors()) {
            auto& inventory = object->game->GetPlayer(id)->EditWMDs();
            const auto counts = inventory.GetWMDs();
            for (unsigned i = 0; i < counts.size(); ++i) {
                const auto type = GameCore::WMDTypes(i);
                const int value = target.GetWeaponCount(type);
                const int previous = inventory.GetWeaponCount(type);
                inventory.SetWeaponCount(type, value);
                if (previous > value) notify(0xacf669bf);
                else if (previous < value) notify(0x2e06a051);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23d08e0
bool AdjustGlobalWMDStockpile::Remove(PlayerReference) {
    return false;
}

} // namespace GameEffects::Effects
