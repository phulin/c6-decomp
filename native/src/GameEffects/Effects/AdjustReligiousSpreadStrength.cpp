#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustReligiousSpreadStrength.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2353be0
const char * AdjustReligiousSpreadStrength::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_SPREAD_STRENGTH"; }

// Linux XP2 RVA 0x2353bf0
void AdjustReligiousSpreadStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2353c00
bool AdjustReligiousSpreadStrength::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto& technologies = GameCore::Definitions::GetTechnologyDefinitions();
    ArgumentProcessor args(parameters);
    m_iSpreadMultiplier = args.GetNumericValue("SpreadMultiplier", 0).AsInt();
    m_eSpreadEnhancingTech = static_cast<GameCore::TechTypes>(
        args.GetDefinitionIndex("EnhancingTechType", technologies, UINT32_MAX));
    m_iTechEnabledSpreadMultiplier = args.GetNumericValue("TechEnabledSpreadMultiplier", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects
