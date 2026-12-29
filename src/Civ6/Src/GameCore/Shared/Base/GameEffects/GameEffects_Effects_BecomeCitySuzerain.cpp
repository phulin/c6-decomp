#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_BecomeCitySuzerain.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/BecomeCitySuzerain.cpp.h"

// Linux XP2 RVA 0x235e8a0
bool GameEffects::Effects::BecomeCitySuzerain::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235e720
const char * BecomeCitySuzerain::GetTypeName() { return "EFFECT_BECOME_CITY_SUZERAIN"; }

// Linux XP2 RVA 0x235e730
void BecomeCitySuzerain::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235e740
bool BecomeCitySuzerain::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bRemoveOthers = args.GetBooleanValue("RemoveOthers", false);
    return true;
}

// Linux XP2 RVA 0x235e7a0
bool BecomeCitySuzerain::Apply(GameEffects::UnitReference object) {
    if (!object || !object->GetPlot()) return false;

    auto & owner = GameCore::Player::Manager::GetInstance().EditPlayer(object->GetOwner());
    auto & cityState = GameCore::Player::Manager::GetInstance().EditPlayer(object->GetPlot()->GetOwner());
    if (!cityState.IsValid() || !owner.IsValid()) return false;
    if (!cityState.IsMinor() || !owner.IsMajor()) return false;

    cityState.EditInfluence().GrantPlayerSuzerainship(object->GetOwner());
    if (m_bRemoveOthers) cityState.EditInfluence().RemoveNonSuzerainTokens();
    return true;
}

// Linux XP2 RVA 0x235e890
bool BecomeCitySuzerain::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::BecomeCitySuzerain>> autoregBecomeCitySuzerain;
}
