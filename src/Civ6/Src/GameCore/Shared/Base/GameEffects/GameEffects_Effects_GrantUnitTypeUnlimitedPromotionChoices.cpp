#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantUnitTypeUnlimitedPromotionChoices.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantUnitTypeUnlimitedPromotionChoices.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e7b0
const char * GrantUnitTypeUnlimitedPromotionChoices::GetTypeName() { return "EFFECT_GRANT_UNIT_TYPE_UNLIMITED_PROMOTION_CHOICES"; }

// Linux XP2 RVA 0x236e7c0
void GrantUnitTypeUnlimitedPromotionChoices::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("UnitType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e800
bool GrantUnitTypeUnlimitedPromotionChoices::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_UnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x236e870
bool GrantUnitTypeUnlimitedPromotionChoices::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().AddUnlimitedPromotionChoiceUnitType(m_UnitType);
    return true;
}

// Linux XP2 RVA 0x236e890
bool GrantUnitTypeUnlimitedPromotionChoices::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().RemoveUnlimitedPromotionChoiceUnitType(m_UnitType);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>> autoregGrantUnitTypeUnlimitedPromotionChoices;
}
