#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Economy.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Technology.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Analysis {

class Manager {
    static const int ANALYSIS_MANAGER_LOGGING = -104062858;
    GameCore::Analysis::Technology m_Technology;
    GameCore::Analysis::Civic m_Civic;
    GameCore::Analysis::Economy m_Economy;
    GameCore::Message::Handle m_onPlayerTurnStarted;
public:
    // XP2 declaration 0x21e18a0
    Manager();
    // XP2 declaration 0x21e1900
    void Initialize();
    // XP2 declaration 0x21e1a90
    void InitializePostLoad();
    // XP2 declaration 0x21e1ab0
    void Uninitialize();
    // XP2 declaration 0x21e39e0
    const GameCore::Analysis::Technology & GetTechnology() const;
    // XP2 declaration 0x21e3a40
    const GameCore::Analysis::Civic & GetCivic() const;
    // XP2 declaration 0x21e3a70
    const GameCore::Analysis::Economy & GetEconomy() const;
private:
    // XP2 declaration 0x21e1af0
    void RunTechnologyAnalysis();
    // XP2 declaration 0x21e1cf0
    void RunCivicAnalysis();
    // XP2 declaration 0x21e1ea0
    void RunBuildingAnalysis();
    // XP2 declaration 0x21e2110
    void RunUnitAnalysis();
    // XP2 declaration 0x21e2440
    void RunMapAnalysis();
    // XP2 declaration 0x21e2e10
    void RunPlayerEconomyAnalysis(const GameCore::Player::Instance * player);
    // XP2 declaration 0x21e2370
    GameCore::FixedPoint CalculateUnitMilitaryValue(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x21e1930
    void InitializeLogging();
    // XP2 declaration 0x21e1ca0
    void LogEntry(const char * entry);
    // XP2 declaration 0x21e19c0
    void SubscribeToSignals();
    // XP2 declaration 0x21e1ac0
    void UnsubscribeFromSignals();
    // XP2 declaration 0x21e3290
    void OnPlayerTurnStarted(const GameCore::Player::Instance * player);
};

// Linux XP2 RVA 0x21e3a70
inline const GameCore::Analysis::Economy & Manager::GetEconomy() const {
    return m_Economy;
}

inline const GameCore::Analysis::Technology & Manager::GetTechnology() const { return m_Technology; }
}
namespace GameCore::Analysis {
inline const GameCore::Analysis::Civic & Manager::GetCivic() const { return m_Civic; }
}
