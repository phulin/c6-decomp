#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AddDiploYieldModifier.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AddDiploYieldModifier.cpp.h"

#include <cstring>

// Linux XP2 RVA 0x23a1490
bool GameEffects::Effects::AddDiploYieldModifier::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1130
const char * AddDiploYieldModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23a1140
void AddDiploYieldModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a1150
bool AddDiploYieldModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    const auto source = args.GetStringValue("DiplomaticYieldSource", "LIBERATION");
    if (std::strcmp(source.c_str(), "LIBERATION") == 0) {
        m_eSource = GameCore::DiplomaticYieldSources::LIBERATION;
    } else if (std::strcmp(source.c_str(), "WAR_DECLARATION_RECEIVED") == 0) {
        m_eSource = GameCore::DiplomaticYieldSources::WAR_DECLARATION_RECEIVED;
    } else if (std::strcmp(source.c_str(), "WAR_DECLARATION_INITIATED") == 0) {
        m_eSource = GameCore::DiplomaticYieldSources::WAR_DECLARATION_INITIATED;
    } else if (std::strcmp(source.c_str(), "SURPRISE_WAR_INITIATED") == 0) {
        m_eSource = GameCore::DiplomaticYieldSources::SURPRISE_WAR_INITIATED;
    } else if (std::strcmp(source.c_str(), "TERRITORIAL_EXPANSION_WAR_INITIATED") == 0) {
        m_eSource = GameCore::DiplomaticYieldSources::TERRITORIAL_EXPANSION_WAR_INITIATED;
    } else if (std::strcmp(source.c_str(), "LIBERATION_WAR_INITIATED") == 0) {
        m_eSource = GameCore::DiplomaticYieldSources::LIBERATION_WAR_INITIATED;
    } else if (std::strcmp(source.c_str(), "CITY_CAPTURED") == 0) {
        m_eSource = GameCore::DiplomaticYieldSources::CITY_CAPTURED;
    } else if (std::strcmp(source.c_str(), "PROTECTORATE_WAR_INITIATED") == 0) {
        m_eSource = GameCore::DiplomaticYieldSources::PROTECTORATE_WAR_INITIATED;
    }

    m_eYield = static_cast<GameCore::YieldTypes>(args.GetDefinitionIndex(
        "YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_iTurnsActive = args.GetNumericValue("TurnsActive", 0).AsInt();
    m_iYieldModifier = args.GetNumericValue("Amount", 0).AsInt();
    m_bStackWithOtherDiploYieldModifiers = args.GetBooleanValue("StackWithOtherDiploYieldModifiers", false);
    return true;
}

// Linux XP2 RVA 0x23a1430
bool AddDiploYieldModifier::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().AddDiplomaticYieldModifier(m_eSource, m_iTurnsActive, m_eYield, m_iYieldModifier, m_bStackWithOtherDiploYieldModifiers);
    return true;
}

// Linux XP2 RVA 0x23a1460
bool AddDiploYieldModifier::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().RemoveDiplomaticYieldModifier(m_eSource, m_iTurnsActive, m_eYield, m_iYieldModifier, m_bStackWithOtherDiploYieldModifiers);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddDiploYieldModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>> autoregAddDiploYieldModifier;
}
