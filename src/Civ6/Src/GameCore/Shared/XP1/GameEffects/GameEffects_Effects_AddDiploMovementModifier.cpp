#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AddDiploMovementModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ConvertCity.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Tension.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploMovementModifier>> autoregAddDiploMovementModifier;
}
