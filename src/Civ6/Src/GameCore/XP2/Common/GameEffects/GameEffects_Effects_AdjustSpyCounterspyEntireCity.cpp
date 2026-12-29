#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustSpyCounterspyEntireCity.h"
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
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "au/GameEffects/Effects/AdjustSpyCounterspyEntireCity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6d20
const char * AdjustSpyCounterspyEntireCity::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_COUNTERSPY_ENTIRE_CITY"; }

// Linux XP2 RVA 0x23d6d30
void AdjustSpyCounterspyEntireCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d6d40
bool AdjustSpyCounterspyEntireCity::Initialize(const GameEffects::EffectParameters & parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_bEntireCity = args.GetBooleanValue("EntireCity", true);
    return true;
}

// Linux XP2 RVA 0x23d6dc0
bool AdjustSpyCounterspyEntireCity::Apply(GameEffects::UnitReference object) {
    object->EditEspionage().SetCounterSpyEntireCity(m_bEntireCity);
    return true;
}

// Linux XP2 RVA 0x23d6de0
bool AdjustSpyCounterspyEntireCity::Remove(GameEffects::UnitReference object) {
    object->EditEspionage().SetCounterSpyEntireCity(!m_bEntireCity);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>> autoregAdjustSpyCounterspyEntireCity;
}
