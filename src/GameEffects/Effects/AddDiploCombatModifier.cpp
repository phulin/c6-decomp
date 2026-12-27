#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AddDiploCombatModifier.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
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
#include "au/GameEffects/Effects/AddDiploCombatModifier.cpp.h"
#include <cstring>

// Linux XP2 RVA 0x23a0e40
bool GameEffects::Effects::AddDiploCombatModifier::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a0b40
const char * AddDiploCombatModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x23a0b50
void AddDiploCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a0b60
bool AddDiploCombatModifier::Initialize(const GameEffects::EffectParameters & parameters) {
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
    m_iTurnsActive = args.GetNumericValue("TurnsActive", 0).AsInt();
    m_iCombatBonus = args.GetNumericValue("Amount", 0).AsInt();
    m_bReligiousOnly = args.GetBooleanValue("ReligiousOnly", false);
    return true;
}

// Linux XP2 RVA 0x23a0e00
bool AddDiploCombatModifier::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().AddDiplomaticCombatModifier(m_eSource, m_iTurnsActive, m_iCombatBonus, m_bReligiousOnly);
    return true;
}

// Linux XP2 RVA 0x23a0e30
bool AddDiploCombatModifier::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddDiploCombatModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploCombatModifier>> autoregAddDiploCombatModifier;
}
