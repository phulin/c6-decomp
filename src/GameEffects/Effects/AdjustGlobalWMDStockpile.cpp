#include "FixedPointT.inl"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AdjustGlobalWMDStockpile.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Types/Vector.inl"
#include "au/GameEffects/Effects/AdjustGlobalWMDStockpile.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0560
const char * AdjustGlobalWMDStockpile::GetTypeName() { return "EFFECT_ADJUST_GLOBAL_WMD_STOCKPILE"; }

// Linux XP2 RVA 0x23d0570
void AdjustGlobalWMDStockpile::GetTypeInfo(GameEffects::TypeInfo & info) {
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
bool AdjustGlobalWMDStockpile::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bTargetOnly = args.GetBooleanValue("TargetOnly", false);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d06c0
bool AdjustGlobalWMDStockpile::Apply(GameEffects::PlayerReference object) {
    auto & target = object->EditWMDs();
    if (m_bTargetOnly) {
        const auto counts = target.GetWMDs();
        for (unsigned i = 0; i < counts.size(); ++i) {
            target.SetWeaponCount(GameCore::WMDTypes(i), m_iAmount);
            GameCore::Reporting::Notification::Send(
                object->GetID(), 0xcbdbd67bu);
        }
    } else {
        const auto & players = GameCore::Player::Manager::GetInstance().EditAliveMajors();
        for (auto * player : players) {
            auto & inventory = player->EditWMDs();
            const auto counts = inventory.GetWMDs();
            for (unsigned i = 0; i < counts.size(); ++i) {
                const auto type = GameCore::WMDTypes(i);
                const int value = target.GetWeaponCount(type);
                const int previous = inventory.GetWeaponCount(type);
                inventory.SetWeaponCount(type, value);
                if (previous > value) {
                    GameCore::Reporting::Notification::Send(
                        object->GetID(), 0xacf669bfu);
                } else if (previous < value) {
                    GameCore::Reporting::Notification::Send(
                        object->GetID(), 0x2e06a051u);
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23d08e0
bool AdjustGlobalWMDStockpile::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGlobalWMDStockpile.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGlobalWMDStockpile>> autoregAdjustGlobalWMDStockpile;
}
