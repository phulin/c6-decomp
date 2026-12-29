#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustWonderYieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustWonderYieldChange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235cc90
const char * AdjustWonderYieldChange::GetTypeName() { return "EFFECT_ADJUST_WONDER_YIELD_CHANGE"; }

// Linux XP2 RVA 0x235cca0
void AdjustWonderYieldChange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235ccb0
bool AdjustWonderYieldChange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x235cd70
bool AdjustWonderYieldChange::Apply(GameEffects::CityReference object) {
    object->EditBuildings().ChangeWonderYieldChange(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x235cd90
bool AdjustWonderYieldChange::Remove(GameEffects::CityReference object) {
    object->EditBuildings().ChangeWonderYieldChange(m_Yield, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWonderYieldChange>> autoregAdjustWonderYieldChange;
}
