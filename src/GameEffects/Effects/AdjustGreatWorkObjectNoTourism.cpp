#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustGreatWorkObjectNoTourism.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGreatWorkObjectNoTourism.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d12a0
const char * AdjustGreatWorkObjectNoTourism::GetTypeName() { return "EFFECT_ADJUST_GREAT_WORK_OBJECT_NO_TOURISM"; }

// Linux XP2 RVA 0x23d12b0
void AdjustGreatWorkObjectNoTourism::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d12c0
bool AdjustGreatWorkObjectNoTourism::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_greatWorkObjectType = GameCore::GreatWorkObjectTypes(args.GetDefinitionIndex("GreatWorkObjectType", GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(), -1));
    m_noTourism = args.GetBooleanValue("NoTourism", false);
    return true;
}

// Linux XP2 RVA 0x23d1360
bool AdjustGreatWorkObjectNoTourism::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().SetGreatWorkObjectNoTourism(m_greatWorkObjectType, m_noTourism);
    return true;
}

// Linux XP2 RVA 0x23d1380
bool AdjustGreatWorkObjectNoTourism::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().SetGreatWorkObjectNoTourism(m_greatWorkObjectType, !m_noTourism);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGreatWorkObjectNoTourism.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>> autoregAdjustGreatWorkObjectNoTourism;
}
