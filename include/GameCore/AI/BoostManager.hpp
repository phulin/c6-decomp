#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class BoostManager {
public:
    // XP2 declaration 0x1fc9700
    void Initialize(GameCore::Player::Instance * player, unsigned int allowedActiveBoosts);
    // XP2 declaration 0x1fc9820
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x1fc98a0
    BoostManager();
    // XP2 declaration 0x1fc9940
    void Uninitialize();
    // XP2 declaration 0x1fc9970
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x1fc99c0
    // DWARF: void ManageBoosts(const Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1, 0> > & desiredCivics, const char * systemName);
    void ManageBoosts(const xp2::Type<"Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1, 0> >"> & desiredCivics, const char * systemName);
private:
    // XP2 declaration 0x1fc9ba0
    const GameCore::Definition::Boost * GetBoostPtr(GameCore::CivicTypes civic);
    // XP2 declaration 0x1fc9be0
    // DWARF: void ManageBoosts(const Types::Vector<const GameCore::Definition::Boost *, Types::LinearAlloc::Default<1, 0> > & desiredBoosts, GameCore::AI::BoostManager::BoostPresentValue valueFcn, GameCore::AI::BoostManager::TreeSystemName nameFcn);
    void ManageBoosts(const xp2::Type<"Types::Vector<const GameCore::Definition::Boost *, Types::LinearAlloc::Default<1, 0> >"> & desiredBoosts, xp2::Type<"GameCore::AI::BoostManager::BoostPresentValue"> valueFcn, xp2::Type<"GameCore::AI::BoostManager::TreeSystemName"> nameFcn);
public:
    // XP2 declaration 0x1fca2b0
    // DWARF: void ManageBoosts(const Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1, 0> > & desiredTechs, const char * systemName);
    void ManageBoosts(const xp2::Type<"Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1, 0> >"> & desiredTechs, const char * systemName);
private:
    // XP2 declaration 0x1fca490
    const GameCore::Definition::Boost * GetBoostPtr(GameCore::TechTypes tech);
public:
    // XP2 declaration 0x2043a50
    ~BoostManager();
    // XP2 declaration 0x2043ab0
    GameCore::AI::BoostManager & operator=(GameCore::AI::BoostManager &&);
private:
    GameCore::Player::Instance * m_player;  // 0x0
    xp2::Type<"Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1, 0> >"> m_managedBoosts;  // 0x8
    xp2::Type<"Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> >"> m_supportFunctions;  // 0x20
    unsigned int m_allowedActiveBoosts;  // 0x38
};

} // namespace GameCore::AI
