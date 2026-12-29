#include "auto/GameCore/Exports/GameStats.inl"
#include "GameCore/Game/Functions.hpp"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "auto/Types/Functions.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/IGameStats1.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Exports/GameStats.hpp"
#include "au/GameCore/Exports/GameStats.cpp.h"

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88d20
void GameStats::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c88d80
float GameStats::GetAverageEmergencyAllianceSize() const {
    return m_Stats.GetAverageEmergencyAllianceSize();
}

// Linux XP2 RVA 0x2c88d70
int GameStats::GetLargestEmergencyAllianceSize() const {
    return m_Stats.GetLargestEmergencyAllianceSize();
}

// Linux XP2 RVA 0x2c88d60
int GameStats::GetSmallestEmergencyAllianceSize() const {
    return m_Stats.GetSmallestEmergencyAllianceSize();
}

// Linux XP2 RVA 0x2c88d30
int GameStats::GetTotalAlliancesFormed() const {
    return m_Stats.GetTotalAlliancesFormed();
}

// Linux XP2 RVA 0x2c88d40
int GameStats::GetTotalEmergencyAlliances() const {
    return m_Stats.GetTotalEmergencyAlliances();
}

// Linux XP2 RVA 0x2c88d50
int GameStats::GetTotalFreeCities() const {
    return m_Stats.GetTotalFreeCities();
}

// Linux XP2 RVA 0x2c88cc0
void * GameStats::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameStats1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88db0
unsigned int GameStats::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88c90
GameStats::GameStats(const GameCore::Game::Stats & stats) : m_Stats(stats), m_uiRefCount(1) {}

} // namespace GameCore::Exports
