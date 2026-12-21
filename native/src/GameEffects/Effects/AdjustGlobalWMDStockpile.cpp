#include "FixedPointT.inl"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AdjustGlobalWMDStockpile.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Types/Vector.inl"

namespace GameCore::Reporting::Notification {
GameCore::Player::ComponentID Send(GameCore::PlayerTypes, Type);
}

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
        if (counts.size() != 0) {
            unsigned i = 0;
            do {
                target.SetWeaponCount(GameCore::WMDTypes(i), m_iAmount);
                GameCore::Reporting::Notification::Send(
                    object->GetID(), GameCore::Reporting::Notification::Type(0xcbdbd67b));
                ++i;
            } while (i < counts.size());
        }
    } else {
        const auto & players = GameCore::Player::Manager::GetInstance().GetAliveMajors();
        for (auto * player : players) {
            auto & inventory = player->EditWMDs();
            const auto counts = inventory.GetWMDs();
            if (counts.size() != 0) {
                unsigned i = 0;
                do {
                    const auto type = GameCore::WMDTypes(i);
                    const int value = target.GetWeaponCount(type);
                    const int previous = inventory.GetWeaponCount(type);
                    inventory.SetWeaponCount(type, value);
                    if (previous > value) {
                        GameCore::Reporting::Notification::Send(
                            object->GetID(), GameCore::Reporting::Notification::Type(0xacf669bf));
                    } else if (previous < value) {
                        GameCore::Reporting::Notification::Send(
                            object->GetID(), GameCore::Reporting::Notification::Type(0x2e06a051));
                    }
                    ++i;
                } while (i < counts.size());
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23d08e0
bool AdjustGlobalWMDStockpile::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects
