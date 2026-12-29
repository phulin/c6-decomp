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
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerPostCombatLoyalty.h"
#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.parts/HeroesManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.parts/Instance.auto.inl"
#endif
#include "au/GameEffects/Effects/PlayerModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerPostCombatLoyalty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a7a90
const char * AdjustPlayerPostCombatLoyalty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_POST_COMBAT_LOYALTY"; }

// Linux XP2 RVA 0x23a7aa0
void AdjustPlayerPostCombatLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustPlayerPostCombatLoyalty");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Effect for setting the post combat city loyalty change");
    info.Argument("Amount")
        .Description("The delta amount to change the city's current Loyalty")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("AffectLocal")
        .Description("If true, the effect will apply to the victor's city, if false it will apply to the enemy's city")
        .ArgumentType("bool")
        .DefaultValue("true");
    info.Argument("AdditionalGoldenAge")
        .Description("Adds an additional amount against targets in a golden age")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23a7b80
bool AdjustPlayerPostCombatLoyalty::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = args.GetNumericValue("Amount", 0).AsInt();
    m_bAffectLocal = args.GetBooleanValue("AffectLocal", true);
    m_iAdditionalGoldenAge = args.GetNumericValue("AdditionalGoldenAge", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>> autoregAdjustPlayerPostCombatLoyalty;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a7c80
bool AdjustPlayerPostCombatLoyalty::Apply(GameEffects::PlayerReference object) {
    if (m_bAffectLocal) object->EditCulturalIdentity().ChangePostCombatLocalLoyalty(m_iDelta);
    else object->EditCulturalIdentity().ChangePostCombatForeignLoyalty(m_iDelta);
    object->EditCulturalIdentity().ChangeAdditionalGoldenAgePostCombatLoyalty(m_iAdditionalGoldenAge);
    return true;
}

// Linux XP2 RVA 0x23a7cd0
bool AdjustPlayerPostCombatLoyalty::Remove(GameEffects::PlayerReference object) {
    if (m_bAffectLocal) object->EditCulturalIdentity().ChangePostCombatLocalLoyalty(-m_iDelta);
    else object->EditCulturalIdentity().ChangePostCombatForeignLoyalty(-m_iDelta);
    object->EditCulturalIdentity().ChangeAdditionalGoldenAgePostCombatLoyalty(-m_iAdditionalGoldenAge);
    return true;
}

} // namespace GameEffects::Effects
