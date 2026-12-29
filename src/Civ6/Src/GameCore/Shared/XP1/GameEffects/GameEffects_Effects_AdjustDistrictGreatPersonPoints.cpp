#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustDistrictGreatPersonPoints.h"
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
#include "au/GameEffects/Effects/AdjustDistrictGreatPersonPoints.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4a10
const char * AdjustDistrictGreatPersonPoints::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_GREAT_PERSON_POINTS"; }

// Linux XP2 RVA 0x23a4a20
void AdjustDistrictGreatPersonPoints::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a4a30
bool AdjustDistrictGreatPersonPoints::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Type = args.GetBooleanValue("Multiplicative", false);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_GreatPersonClassType = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23a4b20
bool AdjustDistrictGreatPersonPoints::Apply(GameEffects::DistrictReference object) {
    if (m_GreatPersonClassType != static_cast<GameCore::GreatPersonClassTypes>(-1)) {
        object->ChangeGreatPersonPointChange(m_GreatPersonClassType, m_Amount);
    } else if (!m_Type) {
        object->ChangeGreatPersonPointAdjuster(m_Amount);
    } else {
        object->ChangeGreatPersonPointMultiplier(m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a4ba0
bool AdjustDistrictGreatPersonPoints::Remove(GameEffects::DistrictReference object) {
    if (m_GreatPersonClassType != static_cast<GameCore::GreatPersonClassTypes>(-1)) {
        object->ChangeGreatPersonPointChange(m_GreatPersonClassType, -m_Amount);
    } else if (!m_Type) {
        object->ChangeGreatPersonPointAdjuster(-m_Amount);
    } else {
        object->ChangeGreatPersonPointMultiplier(-m_Amount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictGreatPersonPoints>> autoregAdjustDistrictGreatPersonPoints;
}
