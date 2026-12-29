#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustImprovementGoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustImprovementGoodyHut.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d620
const char * AdjustImprovementGoodyHut::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_GOODY_HUT"; }

// Linux XP2 RVA 0x234d630
void AdjustImprovementGoodyHut::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234d640
bool AdjustImprovementGoodyHut::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_GoodyHutImprovement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("GoodyHutImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234d6f0
bool AdjustImprovementGoodyHut::Apply(GameEffects::PlayerReference object) {
    object->SetModifiedGoody(m_Improvement, m_GoodyHutImprovement);
    return true;
}

// Linux XP2 RVA 0x234d710
bool AdjustImprovementGoodyHut::Remove(GameEffects::PlayerReference object) {
    object->RemoveModifiedGoody(m_Improvement);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementGoodyHut>> autoregAdjustImprovementGoodyHut;
}
