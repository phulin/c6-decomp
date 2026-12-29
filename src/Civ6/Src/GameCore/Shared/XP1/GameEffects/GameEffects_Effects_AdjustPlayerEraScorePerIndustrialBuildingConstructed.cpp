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
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScorePerIndustrialBuildingConstructed.h"
#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.parts/HeroesManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.parts/Instance.auto.inl"
#endif
#include "au/GameEffects/Effects/PlayerModifiers.cpp.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerEraScorePerIndustrialBuildingConstructed.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6c60
const char * AdjustPlayerEraScorePerIndustrialBuildingConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_INDUSTRIAL_BUILDING_CONSTRUCTED"; }

// Linux XP2 RVA 0x23a6c70
void AdjustPlayerEraScorePerIndustrialBuildingConstructed::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a6c80
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed>> autoregAdjustPlayerEraScorePerIndustrialBuildingConstructed;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a6d00
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Apply(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerIndustrialBuildingConstructed(object->GetID(), m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23a6d40
bool AdjustPlayerEraScorePerIndustrialBuildingConstructed::Remove(GameEffects::PlayerReference object) {
    if (GameCore::Context::Globals::GetGame()) {
        GameCore::Game::Eras::Edit().ChangePlayerEraScorePerIndustrialBuildingConstructed(object->GetID(), -m_Amount);
        return true;
    }
    return false;
}

} // namespace GameEffects::Effects
