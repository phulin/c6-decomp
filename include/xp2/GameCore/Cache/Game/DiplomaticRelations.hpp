#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game {

class DiplomaticRelations {
public:
    class Values;
    // XP2 declaration 0x2747170
    DiplomaticRelations();
    // XP2 declaration 0x2747180
    ~DiplomaticRelations();
    // XP2 declaration 0x2747190
    void Initialize(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, bool bInitailizeChildObjects);
    // XP2 declaration 0x27471a0
    // DWARF: static void Fill(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, xp2::Type<"GameCore::Cache::Game::DiplomaticRelations::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27472b0
    void Uninitialize();
    // XP2 declaration 0x27472c0
    void Update(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27472f0
    // DWARF: static void Check(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, const GameCore::Cache::Game::DiplomaticRelations::Values & kValues);
    static void Check(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, const xp2::Type<"GameCore::Cache::Game::DiplomaticRelations::Values"> & kValues);
    // XP2 declaration 0x2747340
    String::Basic GetAllianceBenefitsString(GameCore::AllianceTypes eAlliance, int iLevel, bool bIncludePrevious) const;
    // XP2 declaration 0x27473d0
    int GetMinPeaceDuration();
    // XP2 declaration 0x27473e0
    int GetDenounceTimeLimit();
    // XP2 declaration 0x27473f0
    const GameCore::Cache::Game::GrievanceLogItem * GetGrievanceLogEntryByIndex(int iIndex) const;
    // XP2 declaration 0x2747410
    int GetNumGrievanceLogEntries() const;
    // XP2 declaration 0x2747420
    int GetGrievanceChangePerTurn(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator);
    // XP2 declaration 0x2747440
    String::Basic GetGrievanceChangeTooltip(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator);
private:
    xp2::Type<"GameCore::Cache::Game::DiplomaticRelations::Values"> m_kValues;  // 0x0
};

class DiplomaticRelations::Values {
public:
    // XP2 declaration 0x2747470
    Values();
    // XP2 declaration 0x2747480
    ~Values();
private:
    xp2::Type<"GameCore::Cache::Game::DiplomaticRelations::AlliancesList"> m_vkCurrentCache;  // 0x0
    xp2::Type<"GameCore::Cache::Game::DiplomaticRelations::GameSpeeds"> m_vkGameSpeedCache;  // 0x20
};

} // namespace xp2::GameCore::Cache::Game
