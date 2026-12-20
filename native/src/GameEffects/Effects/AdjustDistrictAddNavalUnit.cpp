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

} // namespace GameEffects::Effects
