#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitCombatStrengthForEra.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitCombatStrengthForEra.cpp.h"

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
    if (type == "MELEE") m_eType = StrengthTypes::MELEE;
    else if (type == "RANGED") m_eType = StrengthTypes::RANGED;
    else if (type == "BOMBARD") m_eType = StrengthTypes::BOMBARD;
    else if (type == "ANTIAIR") m_eType = StrengthTypes::ANTIAIR;
    else m_eType = StrengthTypes::MELEE;
    return true;
}

// Linux XP2 RVA 0x2356690
bool AdjustUnitCombatStrengthForEra::Apply(GameEffects::UnitReference object) {
    const int amount = GetEraAmount(object);
    if (amount != 0) {
        switch (m_eType) {
        case StrengthTypes::MELEE:
            object->EditCombatModifiers().ChangeCombatStrengthModifier(amount);
            break;
        case StrengthTypes::RANGED:
            object->EditCombatModifiers().ChangeRangedStrengthModifier(amount);
            break;
        case StrengthTypes::BOMBARD:
            object->EditCombatModifiers().ChangeBombardStrengthModifier(amount);
            break;
        case StrengthTypes::ANTIAIR:
            object->EditCombatModifiers().ChangeAntiAirStrengthModifier(amount);
            break;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2356720
int AdjustUnitCombatStrengthForEra::GetEraAmount(GameEffects::UnitReference object) const {
    GameCore::Context::Globals::GetPlayer(object->GetOwner());
    auto eraIndex = GameCore::Game::Eras::Get().GetCurrentEra();
    if (eraIndex == GameCore::EraTypes::NO_ERA || eraIndex == GameCore::EraTypes::ERA_UNDEFINED) {
        eraIndex = GameCore::Rules::Era::Get().GetFirstEra();
    }

    const auto * era = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned>(eraIndex));
    if (era == nullptr) return 0;

    switch (era->GetEraTypeHash()) {
    case 0x91a5c357:
        return m_iAncientEraAmount;
    case 0xe7d909fe:
        return m_iMedievalEraAmount;
    case 0x53804a82:
        return m_iClassicalEraAmount;
    case 0x3293c0c9:
        return m_iRenaissanceEraAmount;
    case 0xa503a0d0:
        return m_iIndustrialEraAmount;
    case 0x1a436c9a:
        return m_iModernEraAmount;
    case 0x74246bec:
        return m_iAtomicEraAmount;
    case 0xf63c800a:
        return m_iInformationEraAmount;
    case 0x81393e1d:
        return m_iFutureEraAmount;
    default:
        return 0;
    }
}

// Linux XP2 RVA 0x2356810
bool AdjustUnitCombatStrengthForEra::Remove(GameEffects::UnitReference object) {
    const int amount = GetEraAmount(object);
    if (amount != 0) {
        switch (m_eType) {
        case StrengthTypes::MELEE:
            object->EditCombatModifiers().ChangeCombatStrengthModifier(static_cast<int>(0u - amount));
            break;
        case StrengthTypes::RANGED:
            object->EditCombatModifiers().ChangeRangedStrengthModifier(static_cast<int>(0u - amount));
            break;
        case StrengthTypes::BOMBARD:
            object->EditCombatModifiers().ChangeBombardStrengthModifier(static_cast<int>(0u - amount));
            break;
        case StrengthTypes::ANTIAIR:
            object->EditCombatModifiers().ChangeAntiAirStrengthModifier(static_cast<int>(0u - amount));
            break;
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitCombatStrengthForEra.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatStrengthForEra>> autoregAdjustUnitCombatStrengthForEra;
}
