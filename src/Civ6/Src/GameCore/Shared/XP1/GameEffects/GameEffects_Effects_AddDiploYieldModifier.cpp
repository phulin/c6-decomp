#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AddDiploYieldModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddDiploYieldModifier>> autoregAddDiploYieldModifier;
}
