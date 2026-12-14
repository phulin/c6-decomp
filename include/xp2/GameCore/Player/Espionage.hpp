#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Espionage {
public:
    // XP2 declaration 0x2af0df0
    ~Espionage();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Espionage>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x98
    xp2::Type<"FAutoVariable<int, GameCore::Player::Espionage>"> m_iGlobalOffenseBonus;  // 0xa0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Espionage>"> m_iGlobalDefenseBonus;  // 0xb8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Espionage>"> m_iExtraStealTechBoosts;  // 0xd0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Espionage>"> m_iSpyCapacity;  // 0xe8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::CapturedSpy, eastl::allocator>, GameCore::Player::Espionage>"> m_CapturedSpies;  // 0x100
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::OffMapSpy, eastl::allocator>, GameCore::Player::Espionage>"> m_OffMapSpies;  // 0x130
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::CityWithSources, eastl::allocator>, GameCore::Player::Espionage>"> m_CitiesWithSources;  // 0x160
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::MissionHistoryRecord, eastl::allocator>, GameCore::Player::Espionage>"> m_MissionHistories;  // 0x190
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::CounterSpyYieldAward, eastl::allocator>, GameCore::Player::Espionage>"> m_aCounterSpyYieldAward;  // 0x1c0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::TargetCitySpyYieldPercent, eastl::allocator>, GameCore::Player::Espionage>"> m_aTargetCitySpyYieldPercent;  // 0x1f0
    xp2::Type<"GameCore::Message::Handle"> m_cityOccupiedHandle;  // 0x220
    xp2::Type<"GameCore::Message::Handle"> m_playerDefeatedHandle;  // 0x230
    xp2::Type<"GameCore::Message::Handle"> m_spyDisruptRocketryHandle;  // 0x240
    xp2::Type<"GameCore::Message::Handle"> m_spyGreatWorkHeistHandle;  // 0x250
    xp2::Type<"GameCore::Message::Handle"> m_spyRecruitPartisansHandle;  // 0x260
    xp2::Type<"GameCore::Message::Handle"> m_spySabotageProductionHandle;  // 0x270
    xp2::Type<"GameCore::Message::Handle"> m_spySiphonFundsHandle;  // 0x280
    xp2::Type<"GameCore::Message::Handle"> m_spyStealTechBoostHandle;  // 0x290
    xp2::Type<"GameCore::Message::Handle"> m_spyFabricateScandalHandle;  // 0x2a0
    xp2::Type<"GameCore::Message::Handle"> m_spyFomentUnrestHandle;  // 0x2b0
    xp2::Type<"GameCore::Message::Handle"> m_spyNeutralizeGovernorHandle;  // 0x2c0
    xp2::Type<"GameCore::Message::Handle"> m_spyBreachDamHandle;  // 0x2d0
};

} // namespace xp2::GameCore::Player
