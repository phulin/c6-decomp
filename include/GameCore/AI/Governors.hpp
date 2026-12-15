#pragma once
#include "Serialization/EconomicAIStream.hpp"
#include "Simulation/Component.hpp"

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/AI/GovernorAnalyzer.hpp"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/AI/PlayerComponent.hpp"

namespace GameCore::AI {

class Governors : public PlayerComponent {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Governors&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Governors&);
    void writeAnalyses(Serialization::OStream&) const;
    void readAnalyses(Serialization::IStream&);
    friend struct GovernorsTest;
    friend class GovernorPromotionAnalysis;
    static const Player::Governors* Titles(const Player::Instance&);
    void Bind(Player::Instance& player);
    void InitArchive();
    void InitializeLists();
public:
    static const GameCore::AI::Governors & Get(GameCore::PlayerTypes ePlayer);
    static const GameCore::AI::Governors & Get(const GameCore::Player::IInstance * pkPlayer);
    static const GameCore::AI::Governors & Get(const GameCore::Player::IInstance & kPlayer);
    static GameCore::AI::Governors & Edit(GameCore::PlayerTypes ePlayer);
    static GameCore::AI::Governors & Edit(GameCore::Player::IInstance * pkPlayer);
    static GameCore::AI::Governors & Edit(GameCore::Player::IInstance & kPlayer);
    static void Register(Simulation::Components::PlayerManager&, const char* id, GameCore::Player::CreateAIComponentFunc create);
    static GameCore::AI::Governors * Create();
    Governors();
    ~Governors() override;
    void Initialize(Player::IInstance* player) override;
    static void Attach(Player::Instance& player);
    static const Governors* Find(const Player::Instance& player);
    static Governors* Find(Player::Instance& player);
    bool boundTo(const Player::Instance& player) const;
    void Uninitialize() override;
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
private:
    // XP2 declaration 0x2117660
    void LogGovernorAnalysis() const;
    // XP2 declaration 0x21178e0
    void DoKnapsackAssignments();
public:
    // XP2 declaration 0x2117eb0
    GameCore::FixedPoint BestGovernorValue() const;
private:
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    static const unsigned int AI_GOVERNOR_LOGGING = 3225979038U;
    ::FAutoArchiveClassContainer<GameCore::AI::Governors> m_syncArchive{*this, "AI::Governors"};  // 0x8
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;  // 0xa0
    GameCore::Message::Handle m_offTurnSignal;  // 0xa8
    GameCore::Message::Handle m_receivedContractSignal;  // 0xb8
    GameCore::Message::Handle m_startTurnSignal;  // 0xc8
    GovernorAnalyzer m_governorAnalyzer;  // 0xd8
    ::FAutoVariable<bool, GameCore::AI::Governors> m_doneOffTurn;  // 0x118
    FAutoVariable<GovernorIndexList<GovernorAnalysis>, Governors> m_governorAnalyzers;  // 0x130
    FAutoVariable<GovernorPromotionIndexList<GovernorPromotionAnalysis>, Governors> m_governorPromotionAnalyzers;  // 0x198
};

} // namespace GameCore::AI
