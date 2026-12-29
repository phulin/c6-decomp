#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI { class GovernorAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::GovernorAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::GovernorAnalysis &);
}

namespace GameCore::AI {

class GovernorAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::GovernorAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::GovernorAnalysis &);
    const GameCore::Player::Instance * m_player;
    GameCore::GovernorTypes m_governor;
    ::Types::Vector<GameCore::Player::CityID, ::Types::LinearAlloc::Default<1, 0> > m_cityIds;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_values;
public:
    // XP2 declaration 0x2116270
    GovernorAnalysis();
    // XP2 declaration 0x21162c0
    void Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21162e0
    void Evaluate();
    // XP2 declaration 0x21167b0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2116850
    GameCore::FixedPoint Value(GameCore::Player::CityID cityId) const;
    // XP2 declaration 0x2116130
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI { class GovernorPromotionAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::GovernorPromotionAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::GovernorPromotionAnalysis &);
}

namespace GameCore::AI {

class GovernorPromotionAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::GovernorPromotionAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::GovernorPromotionAnalysis &);
    const GameCore::Player::Instance * m_player;
    GameCore::GovernorPromotionTypes m_promotion;
    eastl::vector<GameCore::GovernorTypes, eastl::allocator> m_forGovernors;
    GameCore::FixedPoint m_value;
public:
    // XP2 declaration 0x21168f0
    GovernorPromotionAnalysis();
    // XP2 declaration 0x2116940
    void Initialize(GameCore::GovernorPromotionTypes promotion, const GameCore::Player::Instance * player);
    // XP2 declaration 0x21169f0
    void Evaluate();
    // XP2 declaration 0x2119370
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2118030
    bool HasGovernor(GameCore::GovernorTypes eGovernor) const;
    // XP2 declaration 0x2116210
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

namespace GameCore::Definition { class Governor; }
namespace GameCore::Definition { class GovernorPromotion; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetGovernorDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetGovernorPromotionDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI {

class GovernorAnalyzer : public ::Platform::Job {
    GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void> * m_analyses;
    GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> * m_promotionAnalyses;
    bool m_canUseGovernors;
    bool m_isUpdated;
public:
    // XP2 declaration 0x2116ad0
    GovernorAnalyzer();
    // XP2 declaration 0x2116b00
    void Initialize(GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void> & analyzers, GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> & promotionAnalyzers, bool canUseGovs);
    // XP2 declaration 0x2116b10
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x211dd70
    void ResetTurn();
    bool IsUpdated() const;
};

} // namespace GameCore::AI

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::Definition { class Governor; }
namespace GameCore::Definition { class GovernorPromotion; }
namespace GameCore::Player { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Core/Common/AI_PlayerComponent.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/AI_PlayerComponentAccessor.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    virtual ~Governors();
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

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

namespace GameCore::AI {
inline GameCore::FixedPoint GovernorAnalysis::Value() const {
    const auto bestValue = std::max_element(m_values.begin(), m_values.end());
    return bestValue ? *bestValue : FixedPoint{-1};
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint GovernorAnalysis::Value(GameCore::Player::CityID cityId) const {
    if (m_cityIds.size() != m_values.size()) return FixedPoint{-1};
    for (std::size_t i = 0; i < m_cityIds.size(); ++i) {
        if (m_cityIds[i] == cityId) return m_values[i];
    }
    return FixedPoint{-1};
}
}
namespace GameCore::AI {
inline GovernorAnalysis::GovernorAnalysis()
    : m_player(nullptr), m_governor(static_cast<GameCore::GovernorTypes>(-1)) {}
}

namespace GameCore::AI {
inline GameCore::FixedPoint GovernorPromotionAnalysis::Value() const {
    return m_value;
}
}
namespace GameCore::AI {
inline GovernorPromotionAnalysis::GovernorPromotionAnalysis()
    : m_player(nullptr),
      m_promotion(static_cast<GameCore::GovernorPromotionTypes>(-1)),
      m_forGovernors(),
      m_value(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
inline void GameCore::AI::GovernorAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
namespace GameCore::AI {
inline const GameCore::AI::Governors & Governors::Get(const GameCore::Player::IInstance * player) {
    return static_cast<const Governors &>(*player->GetAIComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::AI {
inline GameCore::AI::Governors & Governors::Edit(GameCore::PlayerTypes player) {
    auto & instance = GameCore::Player::Manager::GetInstance().GetPlayer(player);
    return static_cast<Governors &>(*instance.EditAIComponentByIndex(ms_uiComponentIndex));
}
}
