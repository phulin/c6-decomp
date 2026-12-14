#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class Economic {
    // XP2 declaration 0x20a3110
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x20a3260
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x20a34b0
    Economic();
    // XP2 declaration 0x20a3b80
    ~Economic();
    // XP2 declaration 0x20a3c80
    bool Initialize(GameCore::Player::Instance * player);
private:
    // XP2 declaration 0x20a3f70
    void InitArchive();
    // XP2 declaration 0x20a3fe0
    void InitializeSignals();
public:
    // XP2 declaration 0x20a4280
    void InitializePostLoad();
    // XP2 declaration 0x20a42d0
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x20a4380
    bool IsInitialized() const;
    // XP2 declaration 0x20a4390
    void Uninitialize();
    // XP2 declaration 0x20a44b0
    void AnalyzeIncome();
    // XP2 declaration 0x20a47a0
    bool TryPurchasePlot(const GameCore::PlotCoord & location);
    // XP2 declaration 0x20a5050
    bool TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    // XP2 declaration 0x20a5450
    bool TryUpgradeUnit(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x20a5770
    bool CanPurchasePlot(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x20a5850
    // DWARF: bool CanAfford(GameCore::FixedPoint cost, GameCore::AI::Economic::SAVINGS_TYPE savings, GameCore::FixedPoint maxSlushFundPercentage) const;
    bool CanAfford(GameCore::FixedPoint cost, xp2::Type<"GameCore::AI::Economic::SAVINGS_TYPE"> savings, GameCore::FixedPoint maxSlushFundPercentage) const;
    // XP2 declaration 0x20a5920
    // DWARF: void Spend(GameCore::FixedPoint cost, GameCore::AI::Economic::SAVINGS_TYPE savings);
    void Spend(GameCore::FixedPoint cost, xp2::Type<"GameCore::AI::Economic::SAVINGS_TYPE"> savings);
    // XP2 declaration 0x20a5a60
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x20a5a70
    void UnlockNewTradeRoute(GameCore::RouteTypes route);
    // XP2 declaration 0x20a5a90
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
private:
    // XP2 declaration 0x20a6470
    void PurchaseGreatPeople();
    // XP2 declaration 0x20a69f0
    void PurchasePlots();
    // XP2 declaration 0x20a6d80
    void PayOffTribes();
    // XP2 declaration 0x20a7050
    void DestroyUnitsForMaintenance(GameCore::FixedPoint maintenanceNeeded);
    // XP2 declaration 0x20a7440
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20a7470
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
public:
    // XP2 declaration 0x2127f70
    GameCore::FixedPoint YieldBonus(GameCore::YieldTypes yield) const;
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::AI::Economic>"> m_syncArchive;  // 0x0
    bool m_Initialized;  // 0x98
    GameCore::Player::Instance * m_player;  // 0xa0
    xp2::Type<"FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Economic>"> m_priority;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_turnActivatedSignal;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_startTurnSignal;  // 0xd0
    xp2::Type<"GameCore::Message::Handle"> m_offTurnSignal;  // 0xe0
    xp2::Type<"GameCore::Message::Handle"> m_receivedContractSignal;  // 0xf0
    xp2::Type<"GameCore::Message::Handle"> m_newUnitCallback;  // 0x100
    bool m_doneOffTurn;  // 0x110
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::Economic>"> m_currentBalance;  // 0x118
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::Economic>"> m_cityIncome;  // 0x130
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::Economic>"> m_religiousIncome;  // 0x148
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::Economic>"> m_diplomaticIncome;  // 0x160
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::Economic>"> m_percentageBonusesIncome;  // 0x178
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::AI::Economic>"> m_cityExpenses;  // 0x190
    xp2::Type<"FAutoVariable<int, GameCore::AI::Economic>"> m_turnsWithNegativeIncome;  // 0x1a8
    xp2::Type<"FAutoVariable<int, GameCore::AI::Economic>"> m_totalSavingWeight;  // 0x1c0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Economic>"> m_savingWeights;  // 0x1d8
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Economic>"> m_yieldPriorityBoost;  // 0x200
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::DefaultInline<FixedPointT<8>, 4, 1, 0> >, GameCore::AI::Economic>"> m_savings;  // 0x228
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Economic>"> m_managedContracts;  // 0x270
    xp2::Type<"FAutoVariable<GameCore::AI::Trade::Player, GameCore::AI::Economic>"> m_tradeManager;  // 0x298
};

} // namespace xp2::GameCore::AI
