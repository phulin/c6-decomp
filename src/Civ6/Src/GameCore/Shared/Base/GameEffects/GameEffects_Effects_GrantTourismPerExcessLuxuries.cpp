#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantTourismPerExcessLuxuries.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantTourismPerExcessLuxuries>> autoregGrantTourismPerExcessLuxuries;
}
