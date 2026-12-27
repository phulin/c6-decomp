#include "FixedPointT.inl"
#include "GameEffects/Effects/GrantTourismPerExcessLuxuries.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantTourismPerExcessLuxuries.cpp.h"

// Linux XP2 RVA 0x236d8d0
bool GameEffects::Effects::GrantTourismPerExcessLuxuries::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236d700
const char * GrantTourismPerExcessLuxuries::GetTypeName() { return "EFFECT_GRANT_TOURISM_PER_EXCESS_LUXURIES"; }

// Linux XP2 RVA 0x236d710
void GrantTourismPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236d720
bool GrantTourismPerExcessLuxuries::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236d7a0
bool GrantTourismPerExcessLuxuries::Apply(GameEffects::CityReference object) {
    GameCore::Player::Instance & player =
        GameCore::Context::Globals::EditPlayer(object->GetOwner());
    const int amount = m_Amount * player.GetResources().CalculateExcessLuxuries();
    const int adjustedAmount = GameCore::Rules::Economic::Get().AdjustForGameSpeed(amount);
    for (const auto * major : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (major->GetID() != object->GetOwner()) {
            player.EditCulture().ChangeTourismOn(major->GetID(), FixedPointT<8u>(adjustedAmount));
            player.EditCulture().RecomputeTourismOn(major->GetID());
        }
    }
    return true;
}

// Linux XP2 RVA 0x236d8c0
bool GrantTourismPerExcessLuxuries::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantTourismPerExcessLuxuries.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>> autoregGrantTourismPerExcessLuxuries;
}
