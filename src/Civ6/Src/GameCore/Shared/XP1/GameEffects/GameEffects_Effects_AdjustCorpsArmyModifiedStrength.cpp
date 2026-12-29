#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCorpsArmyModifiedStrength.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameEffects/Effects/AdjustCorpsArmyModifiedStrength.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4190
const char * AdjustCorpsArmyModifiedStrength::GetTypeName() { return "EFFECT_ADJUST_CORPS_ARMY_MODIFIED_STRENGTH"; }

// Linux XP2 RVA 0x23a41a0
void AdjustCorpsArmyModifiedStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a41b0
bool AdjustCorpsArmyModifiedStrength::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_bCorps = args.GetBooleanValue("Corps", true);
    const auto domain = args.GetStringValue("Domain", "DOMAIN_LAND");
    m_eDomain = GameCore::Definition::Utility::NameToDomainType(
        GameCore::Utilities::MakeHash(domain.c_str()));
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCorpsArmyModifiedStrength>> autoregAdjustCorpsArmyModifiedStrength;
}
