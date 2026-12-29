#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class FAutoArchive;
class FAutoArchiveHeader;
namespace GameCore::AI { class CityBuild; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::AI {

class CityManager {
protected:
    GameCore::Player::Instance * m_pkPlayer;
    GameCore::AI::InitializationState m_eState;
    GameCore::Message::Handle m_startTurnSignal;
    GameCore::Message::Handle m_offTurnSignal;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_turnSignal;
    GameCore::Message::Handle m_turnDeactivatedSignal;
    RecycledIDContainer<GameCore::AI::CityBuild, 8, 16> m_cityAis;
private:
    bool m_cityYieldsCalculated;
public:
    // XP2 declaration 0x1fcf640
    CityManager(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x1fcf700
    ~CityManager();
    // XP2 declaration 0x1fcf740
    void Initialize(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x1fcfe00
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x1fcfe90
    void Uninitialize();
    GameCore::AI::InitializationState GetState() const;
    // XP2 declaration 0x1fd0700
    bool IsInitialized() const;
    // XP2 declaration 0x1fcff20
    GameCore::AI::CityBuild * Create();
    // XP2 declaration 0x1fcff70
    GameCore::AI::CityBuild * Find(GameCore::IDType id);
    // XP2 declaration 0x1fcff80
    void Destroy(GameCore::AI::CityBuild * ai);
    // XP2 declaration 0x1fcf9f0
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x1fcfa90
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x1fcfb20
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x1fcffa0
    bool IsDoneOffTurn() const;
    // XP2 declaration 0x1fcf5a0
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x1fcf530
    void Write(::Serialization::OStream & stream) const;
    // XP2 declaration 0x1fd0030
    static FAutoArchive * CreateCityBuildAi(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x1fd00c0
    static bool DestroyCityBuildAi(FAutoArchiveHeader & destroyArchive);
private:
    // XP2 declaration 0x1fcfbb0
    bool StartTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x1fcfc60
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
};

} // namespace GameCore::AI
