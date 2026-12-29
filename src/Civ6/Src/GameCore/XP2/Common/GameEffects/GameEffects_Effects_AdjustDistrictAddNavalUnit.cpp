#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustDistrictAddNavalUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustDistrictAddNavalUnit.cpp.h"

// Linux XP2 RVA 0x23cfcb0
bool GameEffects::Effects::AdjustDistrictAddNavalUnit::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cfbe0
const char * AdjustDistrictAddNavalUnit::GetTypeName() { return "EFFECT_DISTRICT_ADD_NAVAL_UNIT"; }

// Linux XP2 RVA 0x23cfbf0
void AdjustDistrictAddNavalUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cfc00
bool AdjustDistrictAddNavalUnit::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eDistrict = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23cfc70
bool AdjustDistrictAddNavalUnit::Apply(GameEffects::PlayerReference object) {
    object->SetDistrictAddNavalUnits(m_eDistrict);
    return true;
}

// Linux XP2 RVA 0x23cfc90
bool AdjustDistrictAddNavalUnit::Remove(GameEffects::PlayerReference object) {
    object->RemoveDistrictAddNavalUnits(m_eDistrict);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>> autoregAdjustDistrictAddNavalUnit;
}
