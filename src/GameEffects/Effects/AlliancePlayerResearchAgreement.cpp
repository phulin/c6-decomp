#include "FixedPointT.inl"
#include "GameEffects/Effects/AlliancePlayerResearchAgreement.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/GameSpeed_ScalingTypes.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AlliancePlayerResearchAgreement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa620
const char * AlliancePlayerResearchAgreement::GetTypeName() { return "EFFECT_ALLIANCE_RESEARCH_AGREEMENT"; }

// Linux XP2 RVA 0x23aa630
void AlliancePlayerResearchAgreement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aa640
bool AlliancePlayerResearchAgreement::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
        args.GetNumericValue("Amount", 0).AsInt(), GameCore::GameSpeed_ScalingTypes::SCALING_HALF);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AlliancePlayerResearchAgreement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerResearchAgreement>> autoregAlliancePlayerResearchAgreement;
}
