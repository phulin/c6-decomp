#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustSpyCounterspyAdjacentLevelBoost.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustSpyCounterspyAdjacentLevelBoost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6c20
const char * AdjustSpyCounterspyAdjacentLevelBoost::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_COUNTERSPY_ADJACENT_LEVEL_BOOST"; }

// Linux XP2 RVA 0x23d6c30
void AdjustSpyCounterspyAdjacentLevelBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d6c40
bool AdjustSpyCounterspyAdjacentLevelBoost::Initialize(const GameEffects::EffectParameters & parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d6ce0
bool AdjustSpyCounterspyAdjacentLevelBoost::Apply(GameEffects::UnitReference object) {
    object->EditEspionage().ChangeCounterSpyAdjacentLevelBoost(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6d00
bool AdjustSpyCounterspyAdjacentLevelBoost::Remove(GameEffects::UnitReference object) {
    object->EditEspionage().ChangeCounterSpyAdjacentLevelBoost(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>> autoregAdjustSpyCounterspyAdjacentLevelBoost;
}
