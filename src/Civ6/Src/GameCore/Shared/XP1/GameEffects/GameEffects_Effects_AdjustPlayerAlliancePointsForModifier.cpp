#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerAlliancePointsForModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerAlliancePointsForModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a57e0
const char * AdjustPlayerAlliancePointsForModifier::GetTypeName() { return "EFFECT_ADJUST_ALLIANCE_POINTS_FOR_MODIFIER"; }

// Linux XP2 RVA 0x23a57f0
void AdjustPlayerAlliancePointsForModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a5800
bool AdjustPlayerAlliancePointsForModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_AlliancePoints = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a5880
bool AdjustPlayerAlliancePointsForModifier::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeAlliancePointsModifier(m_AlliancePoints);
    return true;
}

// Linux XP2 RVA 0x23a58a0
bool AdjustPlayerAlliancePointsForModifier::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeAlliancePointsModifier(static_cast<int>(0u - m_AlliancePoints));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForModifier>> autoregAdjustPlayerAlliancePointsForModifier;
}
