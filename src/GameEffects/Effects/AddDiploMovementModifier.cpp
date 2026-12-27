#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AddDiploMovementModifier.hpp"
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
#include "au/GameEffects/Effects/AddDiploMovementModifier.cpp.h"
#include <cstring>

// Linux XP2 RVA 0x23a1120
bool GameEffects::Effects::AddDiploMovementModifier::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a0e70
bool AddDiploMovementModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    const auto source = args.GetStringValue("DiplomaticYieldSource", "LIBERATION");
    if (std::strcmp(source.c_str(), "LIBERATION") == 0) m_eSource = GameCore::DiplomaticYieldSources::LIBERATION;
    else if (std::strcmp(source.c_str(), "WAR_DECLARATION_RECEIVED") == 0) m_eSource = GameCore::DiplomaticYieldSources::WAR_DECLARATION_RECEIVED;
    else if (std::strcmp(source.c_str(), "WAR_DECLARATION_INITIATED") == 0) m_eSource = GameCore::DiplomaticYieldSources::WAR_DECLARATION_INITIATED;
    else if (std::strcmp(source.c_str(), "SURPRISE_WAR_INITIATED") == 0) m_eSource = GameCore::DiplomaticYieldSources::SURPRISE_WAR_INITIATED;
    else if (std::strcmp(source.c_str(), "TERRITORIAL_EXPANSION_WAR_INITIATED") == 0) m_eSource = GameCore::DiplomaticYieldSources::TERRITORIAL_EXPANSION_WAR_INITIATED;
    else if (std::strcmp(source.c_str(), "LIBERATION_WAR_INITIATED") == 0) m_eSource = GameCore::DiplomaticYieldSources::LIBERATION_WAR_INITIATED;
    else if (std::strcmp(source.c_str(), "CITY_CAPTURED") == 0) m_eSource = GameCore::DiplomaticYieldSources::CITY_CAPTURED;
    else if (std::strcmp(source.c_str(), "PROTECTORATE_WAR_INITIATED") == 0) m_eSource = GameCore::DiplomaticYieldSources::PROTECTORATE_WAR_INITIATED;
    m_iTurnsActive = args.GetNumericValue("TurnsActive", 0).AsInt();
    m_iExtraMoves = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a0e50
const char * AddDiploMovementModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_MOVEMENT_MODIFIER"; }

// Linux XP2 RVA 0x23a0e60
void AddDiploMovementModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a10e0
bool AddDiploMovementModifier::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().AddDiplomaticMovementModifier(m_eSource, m_iTurnsActive, m_iExtraMoves);
    return true;
}

// Linux XP2 RVA 0x23a1110
bool AddDiploMovementModifier::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddDiploMovementModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>> autoregAddDiploMovementModifier;
}
