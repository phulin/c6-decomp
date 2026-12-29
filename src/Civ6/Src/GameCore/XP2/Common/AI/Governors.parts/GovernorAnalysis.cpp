#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/AI/GovernorAnalysis.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x21162e0
void GovernorAnalysis::Evaluate() {
    if (m_governor == GovernorTypes(-1)) return;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const auto& modifiers = Context::Globals::GetGame()->GetGlobalAi().GetGovernorModifierAnalyzers();
    const int numTargets = m_player->GetCities().GetCount() + Player::Manager::GetInstance().GetAliveMinorsCount() + 1;
    m_cityIds.assign(numTargets, Player::CityID(PlayerTypes(-1), static_cast<uint>(-1)));
    m_values.assign(numTargets, FixedPoint(0));

    const Player::Governors& governors = Player::Governors::Get(m_player->GetID());
    if (!governors.HasGovernor(m_governor) && !governors.CanEverAppointGovernor(m_governor)) return;

    const auto* definition = Definitions::GetGovernorDefinitions().At(static_cast<uint>(m_governor));
    int numMembers = 1;
    for (const auto& society : definition->GetSecretSocietyCollection()) {
        if (!society) continue;
        const int numPlayers = Game::SecretSocietyManager::Get().GetNumPlayersInSociety(
            static_cast<SecretSocietyTypes>(society->GetCollectionIndex()));
        if (numPlayers > Player::Manager::GetInstance().GetWasEverAliveMajorsCount()
                             / static_cast<int>(Definitions::GetSecretSocietyDefinitions().GetCount()) + 1)
            return;
        numMembers = numPlayers + 1;
    }

    m_cityIds[0] = Player::CityID();
    m_values[0] = ValueManager::Value(m_governor, discount, 0, 100, *m_player, nullptr,
                                      &modifiers[static_cast<int>(m_governor)]) / FixedPoint(numMembers);
    int index = 1;
    for (const City::Instance& city : m_player->GetCities()) {
        m_cityIds[index] = city.GetComponentID();
        m_values[index] = ValueManager::Value(m_governor, discount, 0, 100, *m_player, &city,
                                              &modifiers[static_cast<int>(m_governor)]);
        ++index;
    }

    if (definition->IsAssignCityState()) {
        for (const auto& minor : Player::Manager::GetInstance().GetAliveMinors()) {
            const City::Instance* capital = minor->GetCities().GetCapitalCity();
            if (capital && m_player->GetDiplomacy().HasMet(minor->GetID())) {
                m_cityIds[index] = capital->GetComponentID();
                m_values[index] = ValueManager::Value(m_governor, discount, 0, 100, *m_player, capital,
                                                      &modifiers[static_cast<int>(m_governor)]);
            }
            ++index;
        }
    }
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21160e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "au/GameCore/AI/GovernorPromotionAnalysis.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2116940
void GovernorPromotionAnalysis::Initialize(
    GameCore::GovernorPromotionTypes promotion,
    const GameCore::Player::Instance* player) {
    m_player = player;
    m_promotion = promotion;
    m_forGovernors.clear();

    const auto& governorDefinitions = GameCore::Definitions::GetGovernorDefinitions();
    const auto& kPlayerGovernors = GameCore::Player::Governors::Get(player);
    for (auto* governor : governorDefinitions) {
        if (kPlayerGovernors.CanEverEarnPromotion(
                static_cast<GameCore::GovernorTypes>(governor->GetCollectionIndex()), promotion)) {
            m_forGovernors.push_back(
                static_cast<GameCore::GovernorTypes>(governor->GetCollectionIndex()));
        }
    }
}

// Linux XP2 RVA 0x21169f0
void GovernorPromotionAnalysis::Evaluate() {
    if (m_promotion == GovernorPromotionTypes(-1)) return;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const auto& modifiers = Context::Globals::GetGame()->GetGlobalAi().GetGovernorPromotionModifierAnalyzers();
    m_value = std::max(ValueManager::Value(m_promotion, discount, 0, 100, *m_player,
                                           &modifiers[static_cast<int>(m_promotion)]), FixedPoint(10));
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21161c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorPromotionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "au/GameCore/AI/GovernorAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2116b10
void GovernorAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyses && m_canUseGovernors) {
        for (auto& analysis : m_analyses->edit()) analysis.Evaluate();
        for (auto& promotion : m_promotionAnalyses->edit()) promotion.Evaluate();
    }
    m_isUpdated = true;
}

} // namespace GameCore::AI
