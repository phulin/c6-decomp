#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustTechnologyBoost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTechnologyBoost>> autoregAdjustTechnologyBoost;
}
