#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustYieldPerTourismBomb.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustYieldPerTourismBomb.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d89a0
const char * AdjustYieldPerTourismBomb::GetTypeName() { return "EFFECT_ADJUST_UNIT_YIELD_PER_TOURISM_BOMB"; }

// Linux XP2 RVA 0x23d89b0
void AdjustYieldPerTourismBomb::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d89c0
bool AdjustYieldPerTourismBomb::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eYieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d8a80
bool AdjustYieldPerTourismBomb::Apply(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedYieldPerTourismBomb(m_eYieldType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d8aa0
bool AdjustYieldPerTourismBomb::Remove(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedYieldPerTourismBomb(m_eYieldType, static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldPerTourismBomb>> autoregAdjustYieldPerTourismBomb;
}
