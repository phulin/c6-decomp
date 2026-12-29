#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { struct GrievanceLogItem; }

namespace GameCore::Cache::Game {

using GrievanceLogItem = GameCore::Game::GrievanceLogItem;

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Lua::XP2 { class IGameDiplomacy; }
namespace GameCore::Cache::Lua::XP1 { class IGameDiplomacy; }

namespace GameCore::Game { class DiplomaticRelations; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameDiplomacy_Reflection.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Cache::Game {

class DiplomaticRelations {
    friend class ::GameCore::Cache::Lua::XP2::IGameDiplomacy;
    friend class ::GameCore::Cache::Lua::XP1::IGameDiplomacy;
    struct Values;
    using AlliancesList = eastl::vector<GameCore::DiplomaticRelations::Reflection::Constants1, eastl::allocator>;
    using GameSpeeds = GameCore::DiplomaticRelations::Reflection::GameSpeed_Constants1;
    struct Values {
        GameCore::Cache::Game::DiplomaticRelations::AlliancesList m_vkCurrentCache;
        GameCore::Cache::Game::DiplomaticRelations::GameSpeeds m_vkGameSpeedCache;
    };
protected:
    GameCore::Cache::Game::DiplomaticRelations::Values m_kValues;
public:
    // XP2 declaration 0x2747170
    DiplomaticRelations();
    // XP2 declaration 0x2747180
    ~DiplomaticRelations();
    // XP2 declaration 0x2747190
    void Initialize(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, bool bInitailizeChildObjects);
    // XP2 declaration 0x27472b0
    void Uninitialize();
    // XP2 declaration 0x27472c0
    void Update(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2747340
    ::String::Basic GetAllianceBenefitsString(GameCore::AllianceTypes eAlliance, int iLevel, bool bIncludePrevious) const;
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
    ::String::Basic GetGrievanceChangeTooltip(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator);
    // XP2 declaration 0x27471a0
    static void Fill(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27472f0
    static void Check(const GameCore::Game::DiplomaticRelations * pkGameDiplomacy, const GameCore::Cache::Game::DiplomaticRelations::Values & kValues);
};

} // namespace GameCore::Cache::Game
