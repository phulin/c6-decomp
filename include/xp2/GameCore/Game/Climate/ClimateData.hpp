#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

class ClimateData {
protected:
    // XP2 declaration 0x2967d70
    // DWARF: ClimateData(FAutoArchive & kParentArchive);
    ClimateData(xp2::Type<"FAutoArchive"> & kParentArchive);
public:
    // XP2 declaration 0x2968d10
    GameCore::FixedPoint GetCurrentAverageTemperature() const;
    // XP2 declaration 0x2969be0
    bool IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x296a5f0
    bool IsDroughtRevealed(const GameCore::DroughtID kID, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x296a8a0
    bool IsOneOffRevealed(const GameCore::OneOffID kID, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x296a8f0
    bool IsOneOffRevealed(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c87e50
    int GetCumulativeDeforestationPoints() const;
    // XP2 declaration 0x2c87e60
    GameCore::DeforestationTypes GetDeforestationType() const;
    // XP2 declaration 0x2c87e70
    int GetNextIceLossTurns() const;
    // XP2 declaration 0x2c87e80
    int GetNextSeaLevelRiseTurns() const;
private:
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Climate::ResourceConsumed, eastl::allocator>, GameCore::Game::Climate::ClimateData>"> m_aResourcesExpended;  // 0x0
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>"> m_aCO2ByUsageType;  // 0x30
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Climate::CarbonSequestered, eastl::allocator>, GameCore::Game::Climate::ClimateData>"> m_aCarbonSequestered;  // 0x60
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iClimateChangeForLastSeaLevelEvent;  // 0x90
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iSeverityForLastSeaLevelEvent;  // 0xa8
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iTilesFlooded;  // 0xc0
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iTilesSubmerged;  // 0xd8
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iTotalForestedTiles;  // 0xf0
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iTurnFirstResourceConsumed;  // 0x108
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iCumulativeDeforestationPoints;  // 0x120
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iCO2FootprintModifier;  // 0x138
    xp2::Type<"FAutoVariable<GameCore::DeforestationTypes, GameCore::Game::Climate::ClimateData>"> m_eDeforestationType;  // 0x150
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iNextIceLossTurns;  // 0x168
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iNextSeaLevelRiseTurns;  // 0x180
    xp2::Type<"FAutoVariable<bool, GameCore::Game::Climate::ClimateData>"> m_bHaltFloodFertility;  // 0x198
    xp2::Type<"FAutoVariable<bool, GameCore::Game::Climate::ClimateData>"> m_bHaltStormFertility;  // 0x1b0
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iFertilityRemovalChance;  // 0x1c8
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>"> m_aThisTurnCO2Footprint;  // 0x1e0
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Climate::ClimateData>"> m_aLastTurnCO2Footprint;  // 0x210
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iLastTurnWorstCO2Footprint;  // 0x240
    xp2::Type<"FAutoVariable<int, GameCore::Game::Climate::ClimateData>"> m_iLastTurnAverageCO2Footprint;  // 0x258
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Climate::Storm, eastl::allocator>, GameCore::Game::Climate::ClimateData>"> m_aStorms;  // 0x270
    GameCore::Game::Climate::StormIDList m_aActiveStorms;  // 0x2a0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Climate::Drought, eastl::allocator>, GameCore::Game::Climate::ClimateData>"> m_aDroughts;  // 0x2c0
    GameCore::Game::Climate::DroughtIDList m_aActiveDroughts;  // 0x2f0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::Climate::OneOff, eastl::allocator>, GameCore::Game::Climate::ClimateData>"> m_aOneOffs;  // 0x310
    GameCore::Game::Climate::OneOffIDList m_aActiveOneOffs;  // 0x340
    xp2::Type<"Types::Vector<GameCore::Game::Climate::NotificationData, Types::LinearAlloc::Default<1, 0> >"> m_aTemporaryNotifications;  // 0x360
};

} // namespace xp2::GameCore::Game::Climate
