#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustGreatWorkObjectNoTourism.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustGreatWorkObjectNoTourism.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d12a0
const char * AdjustGreatWorkObjectNoTourism::GetTypeName() { return "EFFECT_ADJUST_GREAT_WORK_OBJECT_NO_TOURISM"; }

// Linux XP2 RVA 0x23d12b0
void AdjustGreatWorkObjectNoTourism::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d12c0
bool AdjustGreatWorkObjectNoTourism::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_greatWorkObjectType = GameCore::GreatWorkObjectTypes(args.GetDefinitionIndex("GreatWorkObjectType", GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(), -1));
    m_noTourism = args.GetBooleanValue("NoTourism", false);
    return true;
}

// Linux XP2 RVA 0x23d1360
bool AdjustGreatWorkObjectNoTourism::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().SetGreatWorkObjectNoTourism(m_greatWorkObjectType, m_noTourism);
    return true;
}

// Linux XP2 RVA 0x23d1380
bool AdjustGreatWorkObjectNoTourism::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().SetGreatWorkObjectNoTourism(m_greatWorkObjectType, !m_noTourism);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>> autoregAdjustGreatWorkObjectNoTourism;
}
