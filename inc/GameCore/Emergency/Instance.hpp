#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Emergency { class Manager; }
namespace GameCore::Congress { class Manager; }
namespace GameCore::Emergency { class Manager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Emergency { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Emergency::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Emergency::Instance &);
}

namespace GameCore::Emergency {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Emergency::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Emergency::Instance &);
    friend class GameCore::Cache::Emergency::Manager;
    friend class Manager;
    friend class GameCore::Congress::Manager;
public:
    enum DataTypes { NO_DATA = -1, CITY_ID = 0, PLAYER_TYPES = 1, NUM_DATATYPES = 2, };
private:
    GameCore::PlayerTypes eTarget;
    GameCore::EmergencyTypes eEmergencyType;
    int iStartingTurn;
    int iEndingTurn;
    bool bComplete;
    bool bExpired;
    bool bForceTargetWin;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_InviteesLooked;
    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > m_Members;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > m_Data;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_Success;
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > m_sStringData;
    GameCore::Emergency::Instance::DataTypes m_DataType;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_PlayerScores;
public:
    // XP2 declaration 0x206dd50
    GameCore::PlayerTypes GetTarget() const;
    // XP2 declaration 0x208e960
    GameCore::EmergencyTypes GetType() const;
    // XP2 declaration 0x2930a00
    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator GetMemberPlayers() const;
    // XP2 declaration 0x292e7d0
    uint GetNumMembers() const;
    // XP2 declaration 0x2427f30
    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator GetMemberPlayersEnd() const;
    // XP2 declaration 0x292f240
    bool HasPlayerExamined(GameCore::PlayerTypes playerID) const;
    // XP2 declaration 0x21d5ab0
    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator begin() const;
    // XP2 declaration 0x21d5ac0
    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator end() const;
    // XP2 declaration 0x2939630
    int GetStartingTurn() const;
    // XP2 declaration 0x2932980
    int GetTurnsRemaining() const;
    // XP2 declaration 0x272ece0
    uint GetNumGoals() const;
    // XP2 declaration 0x272ecf0
    bool GetStatus(uint uIndex) const;
    // XP2 declaration 0x206dd10
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator GetData(GameCore::Emergency::Instance::DataTypes eDataType) const;
    // XP2 declaration 0x206dd30
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator GetDataEnd() const;
    // XP2 declaration 0x292eca0
    bool ContainsPlayerID(GameCore::PlayerTypes playerID) const;
    // XP2 declaration 0x2930a10
    bool IsPlayerInFirstPlace(GameCore::PlayerTypes playerID) const;
    // XP2 declaration 0x2930ad0
    bool IsPlayerInTopScoreBracket(GameCore::PlayerTypes playerID) const;
    // XP2 declaration 0x2930c30
    bool IsPlayerInBottomScoreBracket(GameCore::PlayerTypes playerID) const;
    // XP2 declaration 0x2933880
    int GetPlayerTier(GameCore::PlayerTypes playerID) const;
    // XP2 declaration 0x292e7e0
    bool IsGoalCompleted() const;
    // XP2 declaration 0x208e950
    bool IsComplete() const;
    // XP2 declaration 0x272eb70
    ::String::Basic GetStringData(uint iIndex) const;
    // XP2 declaration 0x2430320
    int GetPlayerScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29338f0
    bool IsActive() const;
    // XP2 declaration 0x2c4f5c0
    bool IsExpired() const;
    // XP2 declaration 0x2c4f800
    int GetEndingTurn() const;
private:
    // XP2 declaration 0x2930da0
    void SetPlayerExamined(GameCore::PlayerTypes playerID, bool bNewValue);
};

} // namespace GameCore::Emergency
