#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCivicBoost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCivicBoost.cpp.h"

// Linux XP2 RVA 0x2349ac0
void GameEffects::Effects::AdjustCivicBoost::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x2349ad0
void GameEffects::Effects::AdjustCivicBoost::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x2349ae0
void GameEffects::Effects::AdjustCivicBoost::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2349af0
void GameEffects::Effects::AdjustCivicBoost::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2349b00
bool GameEffects::Effects::AdjustCivicBoost::Apply(const GameEffects::ModifierObjectReference &, int) {
    if (auto * player = m_Owner->QueryInterface<GameEffects::IPlayerInterface>())
        player->EditPlayer()->EditCulture().ChangeModifiedBoost(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2349b40
bool GameEffects::Effects::AdjustCivicBoost::Remove(const GameEffects::ModifierObjectReference &, int) {
    if (auto * player = m_Owner->QueryInterface<GameEffects::IPlayerInterface>())
        player->EditPlayer()->EditCulture().ChangeModifiedBoost(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x2431780
bool GameEffects::Effects::AdjustCivicBoost::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23499d0
const char * AdjustCivicBoost::GetTypeName() { return "EFFECT_ADJUST_CIVIC_BOOST"; }

// Linux XP2 RVA 0x23499e0
void AdjustCivicBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23499f0
bool AdjustCivicBoost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Owner = parameters.Owner;
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2349b90
bool AdjustCivicBoost::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x2349ba0
bool AdjustCivicBoost::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

// Linux XP2 RVA 0x2349b80
void AdjustCivicBoost::PushTextArguments(LocalizedString&, int, ModifierObjectReference) const {}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCivicBoost>> autoregAdjustCivicBoost;
}
