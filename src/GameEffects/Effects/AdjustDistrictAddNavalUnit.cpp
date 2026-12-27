#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustDistrictAddNavalUnit.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictAddNavalUnit.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAddNavalUnit>> autoregAdjustDistrictAddNavalUnit;
}
