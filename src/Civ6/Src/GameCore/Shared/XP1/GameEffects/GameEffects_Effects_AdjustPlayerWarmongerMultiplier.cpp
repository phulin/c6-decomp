#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerWarmongerMultiplier.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerWarmongerMultiplier.cpp.h"

// Linux XP2 RVA 0x23a84c0
bool GameEffects::Effects::AdjustPlayerWarmongerMultiplier::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a83c0
const char * AdjustPlayerWarmongerMultiplier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WARMONGER_MULTIPLIER"; }

// Linux XP2 RVA 0x23a83d0
void AdjustPlayerWarmongerMultiplier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a83e0
bool AdjustPlayerWarmongerMultiplier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_amount = args.GetNumericValue("Amount", 1).AsFloat();
    return true;
}

// Linux XP2 RVA 0x23a84b0
bool AdjustPlayerWarmongerMultiplier::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x23a8470
bool AdjustPlayerWarmongerMultiplier::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetWarmongerScalingMultiplier(m_amount);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>> autoregAdjustPlayerWarmongerMultiplier;
}
