#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPopulationAfterConquest.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPopulationAfterConquest.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d60f0
const char * AdjustPopulationAfterConquest::GetTypeName() { return "EFFECT_ADJUST_POPULATION_AFTER_CONQUEST"; }

// Linux XP2 RVA 0x23d6100
void AdjustPopulationAfterConquest::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d6110
bool AdjustPopulationAfterConquest::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Percent = args.GetNumericValue("Percent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d6190
bool AdjustPopulationAfterConquest::Apply(GameEffects::PlayerReference object) {
    object->EditCities().SetPopulationAfterConquest(m_Percent);
    return true;
}

// Linux XP2 RVA 0x23d61b0
bool AdjustPopulationAfterConquest::Remove(GameEffects::PlayerReference object) {
    object->EditCities().SetPopulationAfterConquest(0);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPopulationAfterConquest>> autoregAdjustPopulationAfterConquest;
}
