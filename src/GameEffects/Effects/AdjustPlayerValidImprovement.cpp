#include "Types/Vector.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerValidImprovement.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerValidImprovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerValidImprovement>> autoregAdjustPlayerValidImprovement;
}
