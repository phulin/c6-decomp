#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustTourismBombRange.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustTourismBombRange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7360
const char * AdjustTourismBombRange::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_RANGE"; }

// Linux XP2 RVA 0x23d7370
void AdjustTourismBombRange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d7380
bool AdjustTourismBombRange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iModifier = args.GetNumericValue("Modifier", 0).AsInt();
    m_iRange = args.GetNumericValue("Range", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombRange>> autoregAdjustTourismBombRange;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7450
bool AdjustTourismBombRange::Apply(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedTourismBombPlayerRange(m_iRange);
    object->EditRockBand().ChangeModifiedTourismBombValueAtRange(m_iModifier);
    return true;
}

// Linux XP2 RVA 0x23d7490
bool AdjustTourismBombRange::Remove(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedTourismBombPlayerRange(int(0u - unsigned(m_iRange)));
    object->EditRockBand().ChangeModifiedTourismBombValueAtRange(int(0u - unsigned(m_iModifier)));
    return true;
}

} // namespace GameEffects::Effects
