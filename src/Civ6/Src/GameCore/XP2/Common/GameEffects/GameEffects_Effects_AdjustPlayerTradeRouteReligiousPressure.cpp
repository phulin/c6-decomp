#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerTradeRouteReligiousPressure.h"
#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.parts/HeroesManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.parts/Instance.auto.inl"
#endif
#include "au/GameEffects/Effects/PlayerModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteReligiousPressure.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d57a0
const char * AdjustPlayerTradeRouteReligiousPressure::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_RELIGIOUS_PRESSURE"; }

// Linux XP2 RVA 0x23d57b0
void AdjustPlayerTradeRouteReligiousPressure::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d57c0
bool AdjustPlayerTradeRouteReligiousPressure::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    b_AffectsOrigin = args.GetBooleanValue("Origin", false);
    b_AffectsDestination = args.GetBooleanValue("Destination", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure>> autoregAdjustPlayerTradeRouteReligiousPressure;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d58a0
bool AdjustPlayerTradeRouteReligiousPressure::Apply(GameEffects::PlayerReference object) {
    if (b_AffectsDestination) object->EditReligion().ChangeSpreadTradeRoutePressureDestinationModifier(m_Amount);
    if (b_AffectsOrigin) object->EditReligion().ChangeSpreadTradeRoutePressureOriginModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d58f0
bool AdjustPlayerTradeRouteReligiousPressure::Remove(GameEffects::PlayerReference object) {
    if (b_AffectsDestination)
        object->EditReligion().ChangeSpreadTradeRoutePressureDestinationModifier(-m_Amount);
    if (b_AffectsOrigin)
        object->EditReligion().ChangeSpreadTradeRoutePressureOriginModifier(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects
