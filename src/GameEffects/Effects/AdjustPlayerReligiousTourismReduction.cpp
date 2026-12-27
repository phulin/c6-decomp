#include "FixedPointT.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerReligiousTourismReduction.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerReligiousTourismReduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234ff70
const char * AdjustPlayerReligiousTourismReduction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RELIGIOUS_TOURISM_REDUCTION"; }

// Linux XP2 RVA 0x234ff80
void AdjustPlayerReligiousTourismReduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234ff90
bool AdjustPlayerReligiousTourismReduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iModifier = args.GetNumericValue("Modifier", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2350010
bool AdjustPlayerReligiousTourismReduction::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeReligiousTourismReduction(m_iModifier);
    return true;
}

// Linux XP2 RVA 0x2350030
bool AdjustPlayerReligiousTourismReduction::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().ChangeReligiousTourismReduction(static_cast<int>(0u - m_iModifier));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerReligiousTourismReduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>> autoregAdjustPlayerReligiousTourismReduction;
}
