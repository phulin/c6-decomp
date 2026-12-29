#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerRandomCivicBoostGoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerRandomCivicBoostGoodyHut.cpp.h"

// Linux XP2 RVA 0x234fde0
bool GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234fc70
const char * AdjustPlayerRandomCivicBoostGoodyHut::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_CIVIC_BOOST_GOODY_HUT"; }

// Linux XP2 RVA 0x234fc80
void AdjustPlayerRandomCivicBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234fc90
bool AdjustPlayerRandomCivicBoostGoodyHut::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_eSource = GameCore::BoostSource(1);
    (void)(args.GetStringValue("Source", "") == "CAPTURED_CITY" &&
        (m_eSource = GameCore::BoostSource(7), true));
    return true;
}

// Linux XP2 RVA 0x234fdd0
bool AdjustPlayerRandomCivicBoostGoodyHut::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x234fdb0
bool AdjustPlayerRandomCivicBoostGoodyHut::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().GrantRandomBoostGoodyHut(m_Amount, m_eSource);
    return false;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut>> autoregAdjustPlayerRandomCivicBoostGoodyHut;
}
