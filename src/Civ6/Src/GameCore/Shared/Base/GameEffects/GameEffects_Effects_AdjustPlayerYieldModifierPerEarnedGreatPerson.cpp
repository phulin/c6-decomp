#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerYieldModifierPerEarnedGreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerYieldModifierPerEarnedGreatPerson.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352af0
const char * AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_MODIFIER_PER_EARNED_GREAT_PERSON"; }

// Linux XP2 RVA 0x2352b00
void AdjustPlayerYieldModifierPerEarnedGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2352b10
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2352bd0
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Apply(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangeYieldModifierPerEarnedGreatPerson(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2352c20
bool AdjustPlayerYieldModifierPerEarnedGreatPerson::Remove(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().ChangeYieldModifierPerEarnedGreatPerson(m_Yield, GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerYieldModifierPerEarnedGreatPerson>> autoregAdjustPlayerYieldModifierPerEarnedGreatPerson;
}
