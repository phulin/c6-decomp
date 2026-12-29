#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::AI { class Economic; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Economic &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Economic &);
}

namespace GameCore::AI {

class Economic {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Economic &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Economic &);
public:
    enum class SAVINGS_TYPE : int32 { SLUSH_FUND = 0, PURCHASE_SAVING = 1, EXPANSION_SAVING = 2, GREAT_PERSON_SAVING = 3, NUM_SAVINGS_ACCOUNTS = 4, };
private:
    FAutoArchiveClassContainer<GameCore::AI::Economic> m_syncArchive;
    bool m_Initialized;
    GameCore::Player::Instance * m_player;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Economic> m_priority;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_startTurnSignal;
    GameCore::Message::Handle m_offTurnSignal;
    GameCore::Message::Handle m_receivedContractSignal;
    GameCore::Message::Handle m_newUnitCallback;
    bool m_doneOffTurn;
    FAutoVariable<FixedPointT<8>, GameCore::AI::Economic> m_currentBalance;
    FAutoVariable<FixedPointT<8>, GameCore::AI::Economic> m_cityIncome;
    FAutoVariable<FixedPointT<8>, GameCore::AI::Economic> m_religiousIncome;
    FAutoVariable<FixedPointT<8>, GameCore::AI::Economic> m_diplomaticIncome;
    FAutoVariable<FixedPointT<8>, GameCore::AI::Economic> m_percentageBonusesIncome;
    FAutoVariable<FixedPointT<8>, GameCore::AI::Economic> m_cityExpenses;
    FAutoVariable<int, GameCore::AI::Economic> m_turnsWithNegativeIncome;
    FAutoVariable<int, GameCore::AI::Economic> m_totalSavingWeight;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Economic> m_savingWeights;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Economic> m_yieldPriorityBoost;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::DefaultInline<FixedPointT<8>, 4, 1, 0> >, GameCore::AI::Economic> m_savings;
    FAutoVariable<::Types::Vector<GameCore::AI::Control::Handle, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Economic> m_managedContracts;
    FAutoVariable<GameCore::AI::Trade::Player, GameCore::AI::Economic> m_tradeManager;
public:
    // XP2 declaration 0x20a34b0
    Economic();
    // XP2 declaration 0x20a3b80
    ~Economic();
    // XP2 declaration 0x20a3c80
    bool Initialize(GameCore::Player::Instance * player);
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
    // XP2 declaration 0x2127f70
    GameCore::FixedPoint YieldBonus(GameCore::YieldTypes yield) const;
    const GameCore::AI::Trade::Player & GetTradeManager() const;
    // XP2 declaration 0x20a5a90
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x20a47a0
    bool TryPurchasePlot(const GameCore::PlotCoord & location);
    // XP2 declaration 0x20a4af0
    bool TryPurchaseUnit(GameCore::City::Instance * city, GameCore::UnitTypes unit, GameCore::MilitaryFormationTypes eMilitaryFormation);
    // XP2 declaration 0x20a5050
    bool TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    // XP2 declaration 0x20a5450
    bool TryUpgradeUnit(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x20a5770
    bool CanPurchasePlot(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x20a5850
    bool CanAfford(GameCore::FixedPoint cost, GameCore::AI::Economic::SAVINGS_TYPE savings, GameCore::FixedPoint maxSlushFundPercentage) const;
    // XP2 declaration 0x20a5920
    void Spend(GameCore::FixedPoint cost, GameCore::AI::Economic::SAVINGS_TYPE savings);
    // XP2 declaration 0x20a5a60
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x20a5a70
    void UnlockNewTradeRoute(GameCore::RouteTypes route);
private:
    // XP2 declaration 0x20a3f70
    void InitArchive();
    // XP2 declaration 0x20a3fe0
    void InitializeSignals();
    // XP2 declaration 0x20a7440
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20a7470
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x20a7050
    void DestroyUnitsForMaintenance(GameCore::FixedPoint maintenanceNeeded);
    // XP2 declaration 0x20a3260
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x20a3110
    void Write(::Serialization::OStream & stream) const;
    // XP2 declaration 0x20a6470
    void PurchaseGreatPeople();
    // XP2 declaration 0x20a69f0
    void PurchasePlots();
    // XP2 declaration 0x20a6d80
    void PayOffTribes();
};

} // namespace GameCore::AI
