#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Control {

class Manager {
public:
    // XP2 declaration 0x2018e10
    bool IsInitialized() const;
private:
    // XP2 declaration 0x201cf80
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x201d0c0
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x201d2b0
    Manager();
    // XP2 declaration 0x201d690
    ~Manager();
    // XP2 declaration 0x201d810
    void Uninitialize();
    // XP2 declaration 0x201d9a0
    void Initialize(GameCore::Player::Instance * player);
private:
    // XP2 declaration 0x201dbd0
    void InitArchive();
public:
    // XP2 declaration 0x201dc60
    void OnUnitCreated(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x201dd70
    void OnPlayerConnectionChange(GameCore::PlayerTypes player);
    // XP2 declaration 0x201dde0
    void InitializePostLoad();
    // XP2 declaration 0x201e410
    GameCore::AI::Control::Instance * CreateController(GameCore::AI::Control::Callbacks * functionoid);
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
    // XP2 declaration 0x201f3a0
    void GetMyCities(GameCore::IDType id, GameCore::IdList & cityList) const;
    // XP2 declaration 0x201f470
    void RecruitUnits(GameCore::AI::Control::ControlPriority priority, GameCore::IDType id, GameCore::AI::Control::UnitEvaluator * evaluator, int value, bool overrideLocks) const;
    // XP2 declaration 0x201f930
    void AssignCity(GameCore::IDType cityId, GameCore::IDType controlId) const;
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::AI::Control::Manager>"> m_syncArchive;  // 0x0
    GameCore::Player::Instance * m_player;  // 0x98
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Control::Manager>"> m_hasOutOfTurnProcessing;  // 0xa0
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Control::Manager>"> m_bInitialized;  // 0xb8
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Control::Manager>"> m_bSyncTurns;  // 0xd0
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Control::Manager>"> m_bRunningAsHuman;  // 0xe8
    xp2::Type<"FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Control::Manager>"> m_currentPriority;  // 0x100
    xp2::Type<"GameCore::AI::Control::Manager::ControllerList"> m_controllers;  // 0x118
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::Control::Manager>"> m_destroying;  // 0x160
    xp2::Type<"Types::Vector<GameCore::AI::Control::Contract *, Types::LinearAlloc::Default<1, 0> >"> m_managedContracts;  // 0x178
    xp2::Type<"GameCore::Message::Handle"> m_unitCreatedHandle;  // 0x190
    xp2::Type<"GameCore::Message::Handle"> m_connectionSignal;  // 0x1a0
    xp2::Type<"GameCore::Message::Handle"> m_disconnectionSignal;  // 0x1b0
    xp2::Type<"Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>, Types::LinearAlloc::Default<1, 0> >"> m_activationFunctions;  // 0x1c0
    xp2::Type<"Types::Vector<std::__1::function<bool (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1, 0> >"> m_turnFunctions;  // 0x1d8
    xp2::Type<"Types::Vector<std::__1::function<void (GameCore::AI::Control::ControlPriority)>, Types::LinearAlloc::Default<1, 0> >"> m_deactivationFunctions;  // 0x1f0
};

} // namespace xp2::GameCore::AI::Control
