#pragma once

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "GameCore/AI/PlayerComponent.hpp"

namespace GameCore::AI {

class Governors : public GameCore::AI::PlayerComponent {
    // XP2 declaration 0x2115d40
    void InitArchive();
    // XP2 declaration 0x2115e10
    void InitializeLists();
public:
    // XP2 declaration 0x2116bb0
    static const GameCore::AI::Governors & Get(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2116be0
    static const GameCore::AI::Governors & Get(const GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2116c00
    static const GameCore::AI::Governors & Get(const GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2116c20
    static GameCore::AI::Governors & Edit(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2116c50
    static GameCore::AI::Governors & Edit(GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2116c70
    static GameCore::AI::Governors & Edit(GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2116c90
    static void Register(const char * pszComponentID, GameCore::Player::CreateAIComponentFunc kFunc);
    // XP2 declaration 0x2116d00
    static GameCore::AI::Governors * Create();
    // XP2 declaration 0x2116d70
    Governors();
    // XP2 declaration 0x2116fb0
    // XP2 declaration 0x2117040
    virtual ~Governors();
    // XP2 declaration 0x2117060
    virtual void Initialize(GameCore::Player::IInstance * player);
    // XP2 declaration 0x21170b0
    virtual void Uninitialize();
    // XP2 declaration 0x2117120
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
    // XP2 declaration 0x2118080
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x2118170
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    unsigned int ms_uiComponentIndex;
    static const unsigned int AI_GOVERNOR_LOGGING = 3225979038U;
    ::c6::FAutoArchiveClassContainer<GameCore::AI::Governors> m_syncArchive{*this, "AI::Governors"};  // 0x8
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_player;  // 0xa0
    GameCore::Message::Handle m_offTurnSignal;  // 0xa8
    GameCore::Message::Handle m_receivedContractSignal;  // 0xb8
    GameCore::Message::Handle m_startTurnSignal;  // 0xc8
    xp2::Type<"GameCore::AI::GovernorAnalyzer"> m_governorAnalyzer;  // 0xd8
    ::c6::FAutoVariable<bool, GameCore::AI::Governors> m_doneOffTurn;  // 0x118
    xp2::Type<"FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>, GameCore::AI::Governors>"> m_governorAnalyzers;  // 0x130
    xp2::Type<"FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>, GameCore::AI::Governors>"> m_governorPromotionAnalyzers;  // 0x198
};

} // namespace GameCore::AI
