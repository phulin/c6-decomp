#pragma once

#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Analysis/Civic.hpp"
#include "GameCore/Analysis/Economy.hpp"
#include "GameCore/Analysis/Technology.hpp"

namespace GameCore::Analysis {

class Manager {
public:
    Manager();
    // Borrow the active game's research components in place of Context globals.
    void Bind(const Game::Techs&, const Game::Culture&);
    // XP2 declaration 0x21e1900
    void Initialize();
private:
    // XP2 declaration 0x21e1930
    void InitializeLogging();
    // XP2 declaration 0x21e19c0
    void SubscribeToSignals();
public:
    void InitializePostLoad();
    void Uninitialize();
private:
    void UnsubscribeFromSignals();
    // XP2 declaration 0x21e1af0
    void RunTechnologyAnalysis();
    // XP2 declaration 0x21e1ca0
    void LogEntry(const char * entry);
    // XP2 declaration 0x21e1cf0
    void RunCivicAnalysis();
    // XP2 declaration 0x21e1ea0
    void RunBuildingAnalysis();
    // XP2 declaration 0x21e2110
    void RunUnitAnalysis();
    // XP2 declaration 0x21e2370
    GameCore::FixedPoint CalculateUnitMilitaryValue(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x21e2440
    void RunMapAnalysis();
    // XP2 declaration 0x21e2e10
    void RunPlayerEconomyAnalysis(const GameCore::Player::Instance * player);
    // XP2 declaration 0x21e3290
    void OnPlayerTurnStarted(const GameCore::Player::Instance * player);
public:
    const GameCore::Analysis::Technology & GetTechnology() const;
    const GameCore::Analysis::Civic & GetCivic() const;
    // XP2 declaration 0x21e3a70
    const GameCore::Analysis::Economy & GetEconomy() const;
    ~Manager();
private:
    static const int ANALYSIS_MANAGER_LOGGING = -104062858;
    Technology m_Technology;  // 0x0
    Civic m_Civic;  // 0x20
    Economy m_Economy;  // 0x40
    GameCore::Message::Handle m_onPlayerTurnStarted;  // 0x48
};

} // namespace GameCore::Analysis
