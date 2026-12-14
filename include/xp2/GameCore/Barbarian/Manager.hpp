#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Barbarian {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x282ea30
    void AdjustForceNeeded(int tribe, unsigned int & numMelee, unsigned int & numRanged, unsigned int & numSiege, unsigned int & numSupport, GameCore::HandicapTypes handicap, bool raidingForce) const;
    // XP2 declaration 0x282eb00
    GameCore::Definition::BarbarianAttackForceReference GetAttackForceForTribe(int tribe, GameCore::HandicapTypes targetHandicap, bool raidingForce) const;
    // XP2 declaration 0x28332c0
    // XP2 declaration 0x28333e0
    virtual ~Manager();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const int"> BARBARIAN_TRIBEMANAGER_LOGGING;
    xp2::Type<"const int"> BARBARIAN_TRIBEMANAGER_STATS_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Barbarian::Manager>"> m_syncArchive;  // 0x18
    GameCore::Player::Instance * m_player;  // 0xb0
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Barbarian::Manager>"> m_desiredCamps;  // 0xb8
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Barbarian::Manager>"> m_numCamps;  // 0xd0
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Barbarian::Manager>"> m_totalCampsPlaced;  // 0xe8
    xp2::Type<"FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::Barbarian::Manager>"> m_priority;  // 0x100
    xp2::Type<"FAutoVariable<GameCore::ImprovementTypes, GameCore::Barbarian::Manager>"> m_campImprovement;  // 0x118
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Barbarian::Manager>"> m_defenderTypes;  // 0x130
    xp2::Type<"FAutoVariable<bool, GameCore::Barbarian::Manager>"> m_managingCampsDirectly;  // 0x158
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Barbarian::Instance, Types::LinearAlloc::Default<1, 0> >, GameCore::Barbarian::Manager>"> m_tribes;  // 0x170
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Barbarian::Manager>"> m_allowedRaidOnPlayerTurn;  // 0x198
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Barbarian::CampLocation, eastl::allocator>, GameCore::Barbarian::Manager>"> m_aCampLocations;  // 0x1c0
    xp2::Type<"FAutoVariable<GameCore::Barbarian::ClansManager, GameCore::Barbarian::Manager>"> m_kClansManager;  // 0x1f0
    xp2::Type<"Types::Vector<GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>, Types::LinearAlloc::Default<1, 0> >"> m_campEvaluators;  // 0x308
    xp2::Type<"GameCore::Message::Handle"> m_behaviorTreeHandle;  // 0x320
    xp2::Type<"GameCore::Message::Handle"> m_campLocationHandle;  // 0x330
    xp2::Type<"GameCore::Message::Handle"> m_combatOccurredHandle;  // 0x340
    xp2::Type<"GameCore::Message::Handle"> m_gameStartedHandle;  // 0x350
    xp2::Type<"GameCore::Message::Handle"> m_improvementCreatedHandle;  // 0x360
    xp2::Type<"GameCore::Message::Handle"> m_improvementDestroyedHandle;  // 0x370
    xp2::Type<"GameCore::Message::Handle"> m_plotVisibilityHandle;  // 0x380
    xp2::Type<"GameCore::Message::Handle"> m_turnActivatedHandle;  // 0x390
    xp2::Type<"GameCore::Message::Handle"> m_pillageHandle;  // 0x3a0
};

} // namespace xp2::GameCore::Barbarian
