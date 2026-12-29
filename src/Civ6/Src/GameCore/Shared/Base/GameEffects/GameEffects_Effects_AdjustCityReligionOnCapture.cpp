#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityReligionOnCapture.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllPlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityReligionOnCapture.cpp.h"

// Linux XP2 RVA 0x2347b20
bool GameEffects::Effects::AdjustCityReligionOnCapture::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347a60
const char * AdjustCityReligionOnCapture::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_ON_CAPTURE"; }

// Linux XP2 RVA 0x2347a70
void AdjustCityReligionOnCapture::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2347a80
bool AdjustCityReligionOnCapture::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bReligionCapture = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2347b10
bool AdjustCityReligionOnCapture::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionOnCapture>> autoregAdjustCityReligionOnCapture;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347af0
bool AdjustCityReligionOnCapture::Apply(GameEffects::UnitReference object) {
    object->SetDominantOnConquer(m_bReligionCapture != 0);
    return false;
}

} // namespace GameEffects::Effects
