#include "FixedPointT.inl"
#include "GameCore/Governor/Instance.hpp"
#include "GameEffects/Effects/AdjustGovernorAlliancePoints.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Effects/AdjustGovernorAlliancePoints.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0d70
const char * AdjustGovernorAlliancePoints::GetTypeName() { return "EFFECT_ADJUST_GOVERNOR_ALLIANCE_POINTS"; }

// Linux XP2 RVA 0x23d0d80
void AdjustGovernorAlliancePoints::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d0d90
bool AdjustGovernorAlliancePoints::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d0e10
bool AdjustGovernorAlliancePoints::Apply(GameEffects::GovernorReference object) {
    object->ChangeAlliancePoints(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d0e30
bool AdjustGovernorAlliancePoints::Remove(GameEffects::GovernorReference object) {
    object->ChangeAlliancePoints(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGovernorAlliancePoints.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorAlliancePoints>> autoregAdjustGovernorAlliancePoints;
}
