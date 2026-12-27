#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustTechnologyBoost.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustTechnologyBoost.cpp.h"

// Linux XP2 RVA 0x2354720
bool GameEffects::Effects::AdjustTechnologyBoost::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * playerInterface = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    if (playerInterface) playerInterface->EditPlayer()->EditTechs().ChangeModifiedBoost(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2354760
bool GameEffects::Effects::AdjustTechnologyBoost::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto * playerInterface = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    if (playerInterface) {
        playerInterface->EditPlayer()->EditTechs().ChangeModifiedBoost(
            static_cast<int>(0u - static_cast<unsigned int>(m_Amount)));
    }
    return true;
}

// Linux XP2 RVA 0x23546e0
void GameEffects::Effects::AdjustTechnologyBoost::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23546f0
void GameEffects::Effects::AdjustTechnologyBoost::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x2354700
void GameEffects::Effects::AdjustTechnologyBoost::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2354710
void GameEffects::Effects::AdjustTechnologyBoost::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2432a20
bool GameEffects::Effects::AdjustTechnologyBoost::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23545e0
const char * AdjustTechnologyBoost::GetTypeName() { return "EFFECT_ADJUST_TECHNOLOGY_BOOST"; }

// Linux XP2 RVA 0x23545f0
void AdjustTechnologyBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2354600
bool AdjustTechnologyBoost::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23547b0
bool AdjustTechnologyBoost::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x23547c0
bool AdjustTechnologyBoost::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }


// Linux XP2 RVA 0x23547a0
void AdjustTechnologyBoost::PushTextArguments(LocalizedString&, int, ModifierObjectReference) const {}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTechnologyBoost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>> autoregAdjustTechnologyBoost;
}
