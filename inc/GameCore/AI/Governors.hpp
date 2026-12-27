#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::Definition { class Governor; }
namespace GameCore::Definition { class GovernorPromotion; }
namespace GameCore::Player { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/AI/GovernorAnalyzer.hpp"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/AI/OffTurnProcessingStatus.hpp"
#include "GameCore/AI/PlayerComponent.hpp"
#include "GameCore/AI/ShouldContinueFunction.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetGovernorDefinitions.hpp"
#include "GameCore/Definitions/GetGovernorPromotionDefinitions.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/Player/CreateAIComponentFunc.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::AI { class Governors; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Governors &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Governors &);
}

namespace GameCore::AI {

class Governors : public GameCore::AI::PlayerComponent {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Governors &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Governors &);
protected:
    static uint ms_uiComponentIndex;
private:
    static const uint AI_GOVERNOR_LOGGING = 3225979038;
    FAutoArchiveClassContainer<GameCore::AI::Governors> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;
    GameCore::Message::Handle m_offTurnSignal;
    GameCore::Message::Handle m_receivedContractSignal;
    GameCore::Message::Handle m_startTurnSignal;
    GameCore::AI::GovernorAnalyzer m_governorAnalyzer;
    FAutoVariable<bool, GameCore::AI::Governors> m_doneOffTurn;
    FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>, GameCore::AI::Governors> m_governorAnalyzers;
    FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>, GameCore::AI::Governors> m_governorPromotionAnalyzers;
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
    virtual ~Governors() = default;
    Governors(const GameCore::AI::Governors &);
    GameCore::AI::Governors & operator=(const GameCore::AI::Governors &);
    // XP2 declaration 0x2117060
    virtual void Initialize(GameCore::Player::IInstance * player);
    // XP2 declaration 0x21170b0
    virtual void Uninitialize();
    // XP2 declaration 0x2117120
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2117eb0
    GameCore::FixedPoint BestGovernorValue() const;
private:
    // XP2 declaration 0x2115d40
    void InitArchive();
    // XP2 declaration 0x2115e10
    void InitializeLists();
    // XP2 declaration 0x2117660
    void LogGovernorAnalysis() const;
    // XP2 declaration 0x2118080
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x2118170
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x21178e0
    void DoKnapsackAssignments();
};

} // namespace GameCore::AI
