#include "AutoVariable/ToString.inl"
#include "AutoVariableString.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/AI/GovernorAnalysis.cpp.h"

namespace GameCore::AI {



// Linux XP2 RVA 0x21162e0
void GovernorAnalysis::Evaluate() {
    if (m_governor == GovernorTypes(-1)) return;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const auto& modifiers = Context::Globals::GetGame()->GetGlobalAi().GetGovernorModifierAnalyzers();
    const Player::Cities& cities = m_player->GetCities();
    const int numTargets = cities.GetCount() + Player::Manager::GetInstance().GetAliveMinorsCount() + 1;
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
    for (const City::Instance& city : cities) {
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

namespace GameCore::AI {



// Linux XP2 RVA 0x2116130
AutoVariableString GovernorAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Gov Analysis governorType=%d,", m_governor);
    text += " m_cityIDs=";
    text << m_cityIds;
    text += ", m_values=";
    text << m_values;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21160e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::GovernorAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
