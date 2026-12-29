#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerValidImprovement.h"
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
#include "au/GameEffects/Effects/AdjustPlayerValidImprovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352150
const char * AdjustPlayerValidImprovement::GetTypeName() { return "EFFECT_ADJUST_PLAYER_VALID_IMPROVEMENT"; }

// Linux XP2 RVA 0x2352160
void AdjustPlayerValidImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2352170
bool AdjustPlayerValidImprovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    std::array<unsigned int, 32> indices;
    const auto end = args.GetDefinitionIndices("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), indices);
    m_Improvements.clear();
    m_Improvements.reserve(indices.size());
    for (auto it = indices.begin(); it != end; ++it)
        m_Improvements.push_back(GameCore::ImprovementTypes(*it));
    return true;
}

// Linux XP2 RVA 0x2352240
bool AdjustPlayerValidImprovement::Apply(GameEffects::PlayerReference object) {
    (void)GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(object->GetID()));
    for (auto type : m_Improvements) object->AddSpecialAllowedImprovement(type);
    return true;
}

// Linux XP2 RVA 0x23522a0
bool AdjustPlayerValidImprovement::Remove(GameEffects::PlayerReference object) {
    (void)GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(object->GetID()));
    for (auto type : m_Improvements) object->RemoveSpecialAllowedImprovement(type);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>> autoregAdjustPlayerValidImprovement;
}
