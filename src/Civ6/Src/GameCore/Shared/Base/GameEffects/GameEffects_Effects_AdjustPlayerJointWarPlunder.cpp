#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerJointWarPlunder.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerJointWarPlunder.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f260
const char * AdjustPlayerJointWarPlunder::GetTypeName() { return "EFFECT_ADJUST_PLAYER_JOINTWAR_PLUNDER"; }

// Linux XP2 RVA 0x234f270
void AdjustPlayerJointWarPlunder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f280
bool AdjustPlayerJointWarPlunder::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Multiplier = args.GetNumericValue("Multiplier", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234f300
bool AdjustPlayerJointWarPlunder::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeJointWarPlunderMultiplier(m_Multiplier);
    return true;
}

// Linux XP2 RVA 0x234f320
bool AdjustPlayerJointWarPlunder::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeJointWarPlunderMultiplier(static_cast<int>(0u - m_Multiplier));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerJointWarPlunder>> autoregAdjustPlayerJointWarPlunder;
}
