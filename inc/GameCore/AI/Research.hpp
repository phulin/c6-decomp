#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { struct ModifierAnalyzer; }
namespace GameCore::AI { class TechTreeAnalysis; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/BoostManager.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/OffTurnProcessingStatus.hpp"
#include "GameCore/AI/ShouldContinueFunction.hpp"
#include "GameCore/AI/TechAnalyzer.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetTechnologyDefinitions.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class Research; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Research &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Research &);
}

namespace GameCore::AI {

class Research {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Research &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Research &);
    static const int NUM_TECH_CONTRACTS = 15;
    static const uint AI_TECH_RESEARCH = 2757883973;
    FAutoArchiveClassContainer<GameCore::AI::Research> m_syncArchive;
    bool m_Initialized;
    GameCore::Player::Instance * m_pPlayer;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research> m_priority;
    GameCore::Message::Handle m_techAddedSignal;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_turnDeactivatedSignal;
    GameCore::Message::Handle m_startNewTurnSignal;
    GameCore::Message::Handle m_offTurnProcessingSignal;
    GameCore::Message::Handle m_receivedContractSignal;
    GameCore::Message::Handle m_getEfficiencySignal;
    FAutoVariable<bool, GameCore::AI::Research> m_doneOffTurn;
    GameCore::AI::TechAnalyzer m_treeAnalyzer;
    FAutoVariable<::Types::Vector<GameCore::AI::Control::Handle, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research> m_managedContracts;
    FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research> m_boostManager;
    FAutoVariable<::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research> m_treeAnalysis;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research> m_turnsToResearchUnit;
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Research> m_researchTarget;
    FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research> m_favoredTechs;
    FAutoVariable<int, GameCore::AI::Research> m_turnsRemainingOnCurrentResearch;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_techModifiers;
public:
    // XP2 declaration 0x2184a60
    Research();
    // XP2 declaration 0x2184fa0
    ~Research() = default;
    // XP2 declaration 0x2185090
    bool Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x21871b0
    void InitializePostLoad();
    // XP2 declaration 0x2187200
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2185920
    bool IsInitialized() const;
    // XP2 declaration 0x2185930
    void Uninitialize();
    // XP2 declaration 0x2186b40
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2186b50
    void OnResearchCompleted(GameCore::TechTypes completedTech);
    // XP2 declaration 0x2186d70
    GameCore::TechTypes GetCurrentResearch() const;
    GameCore::TechTypes GetResearchTarget() const;
    // XP2 declaration 0x2186d90
    void SetResearchTarget(GameCore::TechTypes tech);
    // XP2 declaration 0x2186db0
    bool HasTech(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2186dd0
    GameCore::TechTypes GetBestResearchAgreementTech(GameCore::PlayerTypes partner) const;
    const int * GetUnitResearchTimes() const;
    // XP2 declaration 0x2186f60
    int EstimatedTurnsToResearch(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2187000
    GameCore::FixedPoint TechValue(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2187060
    void IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount);
    // XP2 declaration 0x1fe50b0
    bool HasAnalyzedTechTree() const;
    // XP2 declaration 0x2187040
    bool HasTechBoostFor(GameCore::TechTypes tech) const;
    // XP2 declaration 0x210ce40
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & EditFavoredTechs();
    // XP2 declaration 0x2187100
    void AddFavoredTech(GameCore::TechTypes tech, bool favored);
    // XP2 declaration 0x21d6250
    bool IsFavoredTech(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2185a70
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2186670
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2189660
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetTechModifierAnalyzers() const;
    // XP2 declaration 0x21867e0
    void GetBestTechsToResearch(uint numTechs, GameCore::FixedPoint minScore, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & techs, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & scores) const;
private:
    // XP2 declaration 0x21851b0
    void InitializeLists(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2186110
    void QueueNextTech(GameCore::TechTypes completedTech);
    // XP2 declaration 0x2186aa0
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x2186f00
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2186af0
    void AnalyzeMilitaryTech();
    // XP2 declaration 0x21866c0
    void UpdateTreeSearchInfo();
    // XP2 declaration 0x2186410
    void LogTechScores();
    // XP2 declaration 0x2185100
    void InitArchive();
    // XP2 declaration 0x2183e40
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2183d20
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI
