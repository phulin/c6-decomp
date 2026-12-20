#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitCombatStrengthForEra.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23561a0
const char * AdjustUnitCombatStrengthForEra::GetTypeName() { return "EFFECT_ADJUST_UNIT_COMBAT_STRENGTH_FOR_ERA"; }

// Linux XP2 RVA 0x23561b0
void AdjustUnitCombatStrengthForEra::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23561c0
bool AdjustUnitCombatStrengthForEra::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iAncientEraAmount = args.GetNumericValue("AncientEraAmount", 0).AsInt();
    m_iClassicalEraAmount = args.GetNumericValue("ClassicalEraAmount", 0).AsInt();
    m_iMedievalEraAmount = args.GetNumericValue("MedievalEraAmount", 0).AsInt();
    m_iRenaissanceEraAmount = args.GetNumericValue("RenaissanceEraAmount", 0).AsInt();
    m_iIndustrialEraAmount = args.GetNumericValue("IndustrialEraAmount", 0).AsInt();
    m_iModernEraAmount = args.GetNumericValue("ModernEraAmount", 0).AsInt();
    m_iAtomicEraAmount = args.GetNumericValue("AtomicEraAmount", 0).AsInt();
    m_iInformationEraAmount = args.GetNumericValue("InformationEraAmount", 0).AsInt();
    m_iFutureEraAmount = args.GetNumericValue("FutureEraAmount", 0).AsInt();
    const auto type = args.GetStringValue("Type", "");
    m_eType = static_cast<StrengthTypes>(type == "RANGED" ? 2 : type == "BOMBARD" ? 3 : type == "ANTIAIR" ? 4 : 1);
    return true;
}

} // namespace GameEffects::Effects
