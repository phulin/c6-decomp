#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustBoostAllSpies.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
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
#include "au/GameEffects/Effects/AdjustBoostAllSpies.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce190
const char * AdjustBoostAllSpies::GetTypeName() { return "EFFECT_ADJUST_UNIT_BOOST_ALL_SPIES"; }

// Linux XP2 RVA 0x23ce1a0
void AdjustBoostAllSpies::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ce1b0
bool AdjustBoostAllSpies::Initialize(const GameEffects::EffectParameters & parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_bDefense = args.GetBooleanValue("Defense", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBoostAllSpies>> autoregAdjustBoostAllSpies;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce270
bool AdjustBoostAllSpies::Apply(GameEffects::UnitReference object) {
    if (m_bDefense) object->EditEspionage().ChangeNerfAllEnemySpies(m_iAmount);
    else object->EditEspionage().ChangeBoostAllSpies(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23ce2b0
bool AdjustBoostAllSpies::Remove(GameEffects::UnitReference object) {
    if (m_bDefense) object->EditEspionage().ChangeNerfAllEnemySpies(static_cast<int>(0u - m_iAmount));
    else object->EditEspionage().ChangeBoostAllSpies(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects
