#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::DiplomaticRelations
namespace GameCore::Cache::Game {
class DiplomaticRelations {
public:
    // XP2 declaration 0x2747170
    DiplomaticRelations();
    // XP2 declaration 0x2747180
    ~DiplomaticRelations();
private:
    using AlliancesList = eastl::vector<GameCore::DiplomaticRelations::Reflection::Constants1, eastl::allocator>;
    using GameSpeeds = GameCore::DiplomaticRelations::Reflection::GameSpeed_Constants1;
public:
    // XP2 declaration 0x2747190
    void Initialize(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, bool bInitailizeChildObjects);
    // XP2 declaration 0x27472b0
    void Uninitialize();
    // XP2 declaration 0x27472c0
    void Update(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, bool bUpdateChildObjects, bool bSyncCheck);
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
    struct Values;
public:
    // XP2 declaration 0x27471a0
    static void Fill(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27472f0
    static void Check(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, const GameCore::Cache::Game::DiplomaticRelations::Values & kValues);
protected:
    GameCore::Cache::Game::DiplomaticRelations::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::DiplomaticRelations::Values
namespace GameCore::Cache::Game {
struct DiplomaticRelations::Values {
public:
    // XP2 declaration 0x2747470
    Values();
    // XP2 declaration 0x2747480
    ~Values();
    GameCore::Cache::Game::DiplomaticRelations::AlliancesList m_vkCurrentCache;  // offset 0x0
    GameCore::Cache::Game::DiplomaticRelations::GameSpeeds m_vkGameSpeedCache;  // offset 0x20
};
}
#endif // XP2 scaffold
