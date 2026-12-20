#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/BeliefAnalysisJob.hpp"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/IReligious.hpp"
#include "GameCore/Message/Handle.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

#include <memory>

namespace GameCore::AI { struct Religious; }
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Religious&);
IStream& operator>>(IStream&, GameCore::AI::Religious&);
}

namespace Simulation { template<class Receiver> struct UnitAiTurns; }

namespace GameCore::AI {

struct Religious : IReligious {
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Religious&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Religious&);
    void SubscribeNpcSignals();
    void writeFields(Serialization::OStream&) const;
    void readFields(Serialization::IStream&);
    static void loadArchiveFields(void*, Serialization::IStream&);

    FAutoArchiveClassContainer<Religious> m_syncArchive{*this, "AI::Religious"};
    Player::Instance* m_player{};
    FAutoVariable<bool, Religious> m_isInitialized{"m_isInitialized", m_syncArchive};
    FAutoVariable<Control::ControlPriority, Religious> m_priority{"m_priority", m_syncArchive, Control::ControlPriority{2}};
    FAutoVariable<ReligionTypes, Religious> m_favoredReligion{"m_favoredReligion", m_syncArchive, ReligionTypes{-1}};
    FAutoVariable<bool, Religious> m_mustFoundPantheon{"m_mustFoundPantheon", m_syncArchive};
    FAutoVariable<bool, Religious> m_isReligionComplete{"m_isReligionComplete", m_syncArchive};
    FAutoVariable<bool, Religious> m_onlyConvertOwnCities{"m_onlyConvertOwnCities", m_syncArchive};
    template<class T> using Values = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;
    FAutoVariable<Values<FixedPointT<8>>, Religious> m_yieldPriorityBoost{"m_yieldPriorityBoost", m_syncArchive};
    FAutoVariable<Values<BeliefAnalysis>, Religious> m_beliefAnalyzers{"m_beliefAnalyzers", m_syncArchive};
    FAutoVariable<Values<Control::Handle>, Religious> m_managedContracts{"m_managedContracts", m_syncArchive};
    FAutoVariable<Control::Handle, Religious> m_religiousUnitContract{"m_religiousUnitContract", m_syncArchive};
    FAutoVariable<Values<CityReligionAnalysis>, Religious> m_conversionInfo{"m_conversionInfo", m_syncArchive};
    std::unique_ptr<Simulation::UnitAiTurns<Religious>> turns_;
    std::shared_ptr<Message::ISignal> foundingEndpoint_;
    BeliefAnalysisJob m_jobAnalyzer;
    Message::Handle m_startTurnSignal, m_turnActivatedSignal, m_doTurnSignal, m_offTurnSignal;
    Message::Handle m_religionCreatedSignal, m_religiousBeliefAddedSignal, m_religionFoundedSignal;
    Message::Handle m_receivedContractSignal, m_getEfficiencySignal;
    bool m_doneOffTurn{};
public:
    bool pantheonPending() const;
    Player::Instance* player() const { return m_player; }
    Values<FixedPointT<8>>& yieldPriorityBoosts();
    Values<BeliefAnalysis>& beliefAnalyzers() { return m_beliefAnalyzers.edit(); }
    Values<CityReligionAnalysis>& conversionInfo() { return m_conversionInfo.edit(); }
    const Values<CityReligionAnalysis>& conversionInfo() const { return m_conversionInfo.m_value; }
    Values<Control::Handle>& managedContracts() { return m_managedContracts.edit(); }
    Control::Handle& religiousUnitContract() { return m_religiousUnitContract.edit(); }
    bool onlyConvertOwnCities() const { return m_onlyConvertOwnCities.m_value; }
    void ChoosePantheon();
    GameCore::ReligionTypes GetFavoredReligion() const;
    FixedPointT<8> YieldBonus(GameCore::YieldTypes yield) const;
    bool Initialize(GameCore::Player::Instance * player);
    void InitializeBeliefAnalyzers();
    Religious();
    ~Religious() override;
    void InitializeArchive();
    void InitializeSignals();
    void InitializePostLoad();
    void Uninitialize();
    GameCore::BeliefTypes ChoosePantheonBelief() const;
    bool TryPurchaseUnit(GameCore::City::Instance * city, GameCore::UnitTypes unit, GameCore::MilitaryFormationTypes eMilitaryFormation);
    bool TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x21738b0
    GameCore::PlotCoord GetBestCityForMissionary(const GameCore::Unit::Instance * missionary) const;
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2174670
    void OnReligionCreated();
    // XP2 declaration 0x2174a00
    void OnReligiousBeliefAdded();
    // XP2 declaration 0x2174bb0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2174c30
    bool ClaimedHeroes(GameCore::UnitTypes unit);
    // XP2 declaration 0x2174c80
    void OnReligionFounded(GameCore::PlayerTypes founder, GameCore::ReligionTypes religion);
    // XP2 declaration 0x2174cc0
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    void CalculateMissionaryMoves();
    void PurchaseGreatPeople();
    // XP2 declaration 0x21760c0
    void LogBeliefAnalyzers();
    // XP2 declaration 0x21761c0
    void PostAutoArchiveCreate(GameCore::Player::Instance * owner);
    FAutoArchive & GetAutoArchive();
    bool IsReligionComplete() const;
    void SetFavoredReligion(GameCore::ReligionTypes rel);
};

} // namespace GameCore::AI
