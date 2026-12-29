#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::Control {

class UnitEvaluator {
public:
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > &) = 0;
    // XP2 declaration 0x213d5d0
    virtual bool IsDoneRecruiting() const;
};

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control { class Callbacks; }
namespace GameCore::AI::Control { class Contract; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI::Control { class Instance; }
namespace GameCore::AI::Control { class UnitEvaluator; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::AI::Control { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Control::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Control::Manager &);
}

namespace GameCore::AI::Control {

class Manager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Control::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Control::Manager &);
    using ControllerList = RecycledIDContainer<GameCore::AI::Control::Instance, 8, 16>;
    FAutoArchiveClassContainer<GameCore::AI::Control::Manager> m_syncArchive;
    GameCore::Player::Instance * m_player;
    FAutoVariable<bool, GameCore::AI::Control::Manager> m_hasOutOfTurnProcessing;
    FAutoVariable<bool, GameCore::AI::Control::Manager> m_bInitialized;
    FAutoVariable<bool, GameCore::AI::Control::Manager> m_bSyncTurns;
    FAutoVariable<bool, GameCore::AI::Control::Manager> m_bRunningAsHuman;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager> m_currentPriority;
    GameCore::AI::Control::Manager::ControllerList m_controllers;
    FAutoVariable<unsigned int, GameCore::AI::Control::Manager> m_destroying;
    ::Types::Vector<GameCore::AI::Control::Contract *, ::Types::LinearAlloc::Default<1, 0> > m_managedContracts;
    GameCore::Message::Handle m_unitCreatedHandle;
    GameCore::Message::Handle m_connectionSignal;
    GameCore::Message::Handle m_disconnectionSignal;
    ::Types::Vector<std::function<void (GameCore::AI::Control::ControlPriority, bool)>, ::Types::LinearAlloc::Default<1, 0> > m_activationFunctions;
    ::Types::Vector<std::function<bool (GameCore::AI::Control::ControlPriority)>, ::Types::LinearAlloc::Default<1, 0> > m_turnFunctions;
    ::Types::Vector<std::function<void (GameCore::AI::Control::ControlPriority)>, ::Types::LinearAlloc::Default<1, 0> > m_deactivationFunctions;
public:
    // XP2 declaration 0x201d2b0
    Manager();
    // XP2 declaration 0x201d690
    ~Manager();
    // XP2 declaration 0x201d9a0
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x201dde0
    void InitializePostLoad();
    // XP2 declaration 0x201d810
    void Uninitialize();
    // XP2 declaration 0x2018e10
    bool IsInitialized() const;
    // XP2 declaration 0x201e410
    GameCore::AI::Control::Instance * CreateController(GameCore::AI::Control::Callbacks * functionoid);
    // XP2 declaration 0x201e590
    void DestroyController(GameCore::AI::Control::Instance * controller);
    // XP2 declaration 0x201e480
    void DestroyController(GameCore::IDType controlId);
    // XP2 declaration 0x201e5e0
    GameCore::AI::Control::Instance * Find(GameCore::IDType controlId);
    // XP2 declaration 0x201e620
    const GameCore::AI::Control::Instance * Find(GameCore::IDType controlId) const;
    // XP2 declaration 0x201e660
    void BeginTurn();
    // XP2 declaration 0x201e880
    void DoTurnActivate(bool isFirstActivation);
    // XP2 declaration 0x201eb70
    void DoTurn();
    // XP2 declaration 0x201edb0
    void DoTurnDeactivate(bool finishProcessingFirst);
    // XP2 declaration 0x2a0d560
    bool HasOutOfTurnProcessing() const;
    // XP2 declaration 0x201f020
    bool IsDoneTurn() const;
    // XP2 declaration 0x201f040
    void SubmitContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x201f0e0
    void DirectlyAddContract(GameCore::AI::Control::Contract * contract);
    // XP2 declaration 0x201f100
    void RemoveContract(GameCore::IDType id);
    // XP2 declaration 0x201f1e0
    GameCore::AI::Control::Contract * FindContract(GameCore::IDType id);
    // XP2 declaration 0x201f250
    bool CheckContract(GameCore::IDType id) const;
    // XP2 declaration 0x201dc60
    void OnUnitCreated(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x201dd70
    void OnPlayerConnectionChange(GameCore::PlayerTypes player);
    // XP2 declaration 0x201f2b0
    GameCore::PlayerTypes GetPlayer() const;
    // XP2 declaration 0x201f2c0
    void GetMyUnits(GameCore::IDType id, GameCore::IdList & unitList) const;
    // XP2 declaration 0x201f3a0
    void GetMyCities(GameCore::IDType id, GameCore::IdList & cityList) const;
    // XP2 declaration 0x201f470
    void RecruitUnits(GameCore::AI::Control::ControlPriority priority, GameCore::IDType id, GameCore::AI::Control::UnitEvaluator * evaluator, int value, bool overrideLocks) const;
    // XP2 declaration 0x201f930
    void AssignCity(GameCore::IDType cityId, GameCore::IDType controlId) const;
private:
    // XP2 declaration 0x201dbd0
    void InitArchive();
    // XP2 declaration 0x201e4d0
    void FreeUnits(GameCore::IDType controlId);
    // XP2 declaration 0x201d0c0
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x201cf80
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::Control

inline bool GameCore::AI::Control::Manager::IsInitialized() const { return m_bInitialized.get(); }
inline bool GameCore::AI::Control::Manager::HasOutOfTurnProcessing() const { return m_hasOutOfTurnProcessing.get(); }
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

namespace GameCore::AI::Control {
inline void Manager::DestroyController(GameCore::AI::Control::Instance * controller) {
    GameCore::IDType controlId = controller->GetID();
    if (m_destroying != controlId) {
        FreeUnits(controlId);
        m_controllers.Remove(controlId);
    }
}
}
