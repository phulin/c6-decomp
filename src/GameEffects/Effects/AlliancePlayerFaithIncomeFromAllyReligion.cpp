#include "FixedPointT.inl"
#include "GameEffects/Effects/AlliancePlayerFaithIncomeFromAllyReligion.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AlliancePlayerFaithIncomeFromAllyReligion.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aaa80
const char * AlliancePlayerFaithIncomeFromAllyReligion::GetTypeName() { return "EFFECT_ALLIANCE_YIELD_INCOME_FROM_ALLY_RELIGION"; }

// Linux XP2 RVA 0x23aaa90
void AlliancePlayerFaithIncomeFromAllyReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23aaaa0
bool AlliancePlayerFaithIncomeFromAllyReligion::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AlliancePlayerFaithIncomeFromAllyReligion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>> autoregAlliancePlayerFaithIncomeFromAllyReligion;
}
