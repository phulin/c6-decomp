#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int16.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Player {

class ComponentID {
public:
    using IDType = GameCore::IDType;
    enum Type { UNDEFINED = 0, UNIT = 1, CITY = 2, DISTRICT = 3, GAME = 4, GAME_CULTURE = 5, GAME_DIPLOMACY = 6, GAME_GREATPEOPLE = 7, GAME_QUESTMANAGER = 8, GAME_RELIGION = 9, GAME_STATS = 10, GAME_TRADEMANAGER = 11, GAME_TRADEGRAPH = 12, GAME_TRADEEDGE = 13, GAME_GOSSIP = 14, GAME_HISTORYMANAGER = 15, MAP_INSTANCE = 16, OBJECTPAIRING_MANAGER = 17, PLAYER = 18, PLAYER_BONUSES = 19, PLAYER_ERAS = 20, PLAYER_CITIES = 21, PLAYER_CITYNAMEMANAGER = 22, PLAYER_CULTURE = 23, PLAYER_DIPLOMACY = 24, PLAYER_DISTRICTS = 25, PLAYER_ESPIONAGE = 26, PLAYER_GOODYHUT = 27, PLAYER_GPPOINTS = 28, PLAYER_INFLUENCE = 29, PLAYER_QUESTS = 30, PLAYER_RELIGION = 31, PLAYER_RESOURCES = 32, PLAYER_STATS = 33, PLAYER_TECHS = 34, PLAYER_TRADE = 35, PLAYER_TREASURY = 36, PLAYER_VISIBILITY = 37, PLAYER_NOTIFICATION = 38, PLAYER_NOTIFICATION_LIST = 39, PLAYER_UNITS = 40, PLAYER_WMDS = 41, PLAYER_IMPROVEMENTS = 42, PLAYER_CULTURALIDENTITY = 43, FORMATION = 44, DIPLOMACY = 45, AI_GLOBALAI = 46, AI_CULTURE = 47, AI_DIPLOMACY = 48, AI_ECONOMIC = 49, AI_ESPIONAGE = 50, AI_FLAVORMANAGER = 51, AI_GOVERNORS = 52, AI_GRANDSTRATEGIC = 53, AI_HOMELAND = 54, AI_MILITARY = 55, AI_OPERATION = 56, AI_RELIGION = 57, AI_RESEARCH = 58, AI_TACTICAL = 59, AI_TARGETS = 60, AI_UNIT_PLANNING_MANAGER = 61, AI_BEHAVIORTREE_MANAGER = 62, AI_BEHAVIORTREE = 63, AI_CONTROL_MANAGER = 64, AI_INFLUENCEMAP = 65, AI_CONTRACT = 66, AI_CITYBUILD = 67, BARBARIAN_MANAGER = 68, MODIFIER_DYNAMIC = 69, IMPROVEMENT = 70, GAME_NAMEMANAGER = 71, GAME_NATIONALPARKS = 72, PLAYER_MANAGER = 73, GAME_CONFIGURATION = 74, MAP_CONFIGURATION = 75, PLAYER_CONFIGURATION = 76, GOVERNOR = 77, MAP_PLOT = 78, GAME_CLIMATE = 79, GAME_RANDOM_EVENTS = 80, GAME_TECHS = 81, GAME_STORM = 82, GAME_DROUGHT = 83, PLAYER_CONGRESS = 84, WORLD_CONGRESS = 85, GAME_ECONOMIC = 86, GAME_FIRE = 87, GAME_ONEOFF_EVENT = 88, GAME_SECRETSOCIETIESMANAGER = 89, GAME_HEROESMANAGER = 90, PLAYER_HEROES = 91, BARBARIAN_CLANSMANAGER = 92, };
protected:
    union {
        struct {
            int16 m_eOwner;
            int16 m_eType;
            GameCore::Player::ComponentID::IDType m_nID;
        };
        uint64 m_bits;
    };
public:
    static const GameCore::Player::ComponentID::IDType INVALID_ID = 4294967295;
    // XP2 declaration 0x1fe21f0
    ComponentID();
    // XP2 declaration 0x1fe4710
    ComponentID(GameCore::PlayerTypes playerID, uint objectID, GameCore::Player::ComponentID::Type eType)
        : m_eOwner(static_cast<int16>(playerID)), m_eType(static_cast<int16>(eType)), m_nID(objectID) {}
    // XP2 declaration 0x1ff8e80
    ComponentID(const GameCore::Player::ComponentID & rhs);
    // XP2 declaration 0x2697520
    ComponentID(const GameCore::Player::ComponentID * prhs);
    // XP2 declaration 0x1fd0e20
    ComponentID(uint64 newBits);
    // XP2 declaration 0x2006720
    bool operator==(const GameCore::Player::ComponentID & rhs) const;
    // XP2 declaration 0x1fe2480
    bool operator!=(const GameCore::Player::ComponentID & rhs) const;
    // XP2 declaration 0x242fef0
    bool operator<(const GameCore::Player::ComponentID & rhs) const;
    GameCore::Player::ComponentID & operator=(const GameCore::Player::ComponentID *);
    // XP2 declaration 0x1fcd6d0
    GameCore::Player::ComponentID & operator=(const GameCore::Player::ComponentID & rhs);
    // XP2 declaration 0x2724990
    void Set(GameCore::PlayerTypes ePlayer, uint uiID);
    // XP2 declaration 0x2c9b100
    void Set(GameCore::PlayerTypes ePlayer, uint uiID, GameCore::Player::ComponentID::Type eType);
    void Set(uint64);
    // XP2 declaration 0x2003840
    void Reset();
    // XP2 declaration 0x1fe6b70
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x1fd0e30
    GameCore::PlayerTypes GetPlayer() const;
    // XP2 declaration 0x1fd1080
    uint GetID() const;
    // XP2 declaration 0x2724930
    void SetID(uint nID);
    // XP2 declaration 0x2724910
    void SetOwner(GameCore::PlayerTypes eOwner);
    // XP2 declaration 0x277c7f0
    void SetPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x21a37d0
    bool IsInvalid() const;
    // XP2 declaration 0x208e9e0
    bool IsValid() const;
    // XP2 declaration 0x2166b20
    GameCore::Player::ComponentID::Type GetType() const;
    // XP2 declaration 0x2724940
    void SetType(GameCore::Player::ComponentID::Type eType);
    // XP2 declaration 0x1fe5c30
    uint64 GetBits() const;
    // XP2 declaration 0x2d56260
    AutoVariableString toString() const;
};

class UnitID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x21a7450
    UnitID();
    // XP2 declaration 0x20bcfc0
    UnitID(GameCore::PlayerTypes playerID, uint objectID)
        : ComponentID(playerID, objectID, UNIT) {}
    // XP2 declaration 0x2d48240
    void Set(const GameCore::Player::ComponentID & kSource);
};

class CityID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2002820
    CityID();
    // XP2 declaration 0x1fe6b20
    CityID(GameCore::PlayerTypes playerID, uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

class DistrictID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x242fcc0
    DistrictID();
    // XP2 declaration 0x206f2f0
    DistrictID(GameCore::PlayerTypes playerID, uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

class NotificationID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x2ab70f0
    NotificationID();
    // XP2 declaration 0x2cd10c0
    NotificationID(GameCore::PlayerTypes playerID, uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

class GovernorID : public GameCore::Player::ComponentID {
public:
    // XP2 declaration 0x242fdb0
    GovernorID();
    // XP2 declaration 0x243d320
    GovernorID(GameCore::PlayerTypes playerID, uint objectID);
    void Set(const GameCore::Player::ComponentID &);
};

} // namespace GameCore::Player

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline ComponentID::ComponentID(uint64 newBits) : m_bits(newBits) {}
inline uint64 ComponentID::GetBits() const {
    return m_bits;
}
}
namespace GameCore::Player {
inline void ComponentID::SetOwner(GameCore::PlayerTypes player) { m_eOwner = static_cast<std::int16_t>(player); }
}
namespace GameCore::Player {
inline void ComponentID::SetType(GameCore::Player::ComponentID::Type kind) { m_eType = static_cast<std::int16_t>(kind); }
}
namespace GameCore::Player {
inline void ComponentID::Set(GameCore::PlayerTypes player, uint value) {
    m_eOwner = static_cast<std::int16_t>(player);
    m_nID = value;
}
}
namespace GameCore::Player {
inline void ComponentID::Set(GameCore::PlayerTypes player, uint value, GameCore::Player::ComponentID::Type kind) {
    m_eOwner = static_cast<std::int16_t>(player);
    m_eType = static_cast<std::int16_t>(kind);
    m_nID = value;
}
}
namespace GameCore::Player {
inline bool ComponentID::operator<(const GameCore::Player::ComponentID & rhs) const {
    return m_bits < rhs.m_bits;
}
}
namespace GameCore::Player {
inline AutoVariableString ComponentID::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("%i:%i:%i", m_eType, m_eOwner, m_nID);
    return text;
}
}
namespace GameCore::Player {
inline ComponentID::ComponentID()
    : m_eOwner(-1), m_eType(UNDEFINED), m_nID(INVALID_ID) {}
}

namespace GameCore::Player {

// Linux XP2 RVA 0x1ff8e80
inline ComponentID::ComponentID(const ComponentID& rhs)
    : m_eOwner(rhs.m_eOwner), m_eType(rhs.m_eType), m_nID(rhs.m_nID) {}

// Linux XP2 RVA 0x2003840
inline void ComponentID::Reset() {
    m_eOwner = -1;
    m_nID = INVALID_ID;
}

// Linux XP2 RVA 0x2697520
inline ComponentID::ComponentID(const GameCore::Player::ComponentID * prhs)
    : m_eOwner(-1), m_eType(UNDEFINED), m_nID(INVALID_ID) {
    if (prhs) {
        m_eOwner = prhs->m_eOwner;
        m_eType = prhs->m_eType;
        m_nID = prhs->m_nID;
    }
}

// Linux XP2 RVA 0x2006720
inline bool ComponentID::operator==(const GameCore::Player::ComponentID & rhs) const {
    return m_eOwner == rhs.m_eOwner && m_nID == rhs.m_nID && m_eType == rhs.m_eType;
}

// Linux XP2 RVA 0x1fe2480
inline bool ComponentID::operator!=(const GameCore::Player::ComponentID & rhs) const {
    return m_eOwner != rhs.m_eOwner || m_nID != rhs.m_nID || m_eType != rhs.m_eType;
}

// Linux XP2 RVA 0x1fcd6d0
inline GameCore::Player::ComponentID & ComponentID::operator=(const GameCore::Player::ComponentID & rhs) {
    m_eOwner = rhs.m_eOwner;
    m_nID = rhs.m_nID;
    m_eType = rhs.m_eType;
    return *this;
}

// Linux XP2 RVA 0x1fd1080
inline uint ComponentID::GetID() const { return m_nID; }

// Linux XP2 RVA 0x1fe6b70
inline GameCore::PlayerTypes ComponentID::GetOwner() const { return static_cast<PlayerTypes>(m_eOwner); }

// Linux XP2 RVA 0x208e9e0
inline bool ComponentID::IsValid() const {
    return m_eOwner != -1 && m_nID != INVALID_ID;
}

// Linux XP2 RVA 0x2166b20
inline GameCore::Player::ComponentID::Type ComponentID::GetType() const {
    return static_cast<Type>(m_eType);
}

// Linux XP2 RVA 0x1fd0e30
inline GameCore::PlayerTypes ComponentID::GetPlayer() const { return static_cast<PlayerTypes>(m_eOwner); }

// Linux XP2 RVA 0x2724930
inline void ComponentID::SetID(uint value) { m_nID = value; }

// Linux XP2 RVA 0x277c7f0
inline void ComponentID::SetPlayer(GameCore::PlayerTypes player) { m_eOwner = static_cast<std::int16_t>(player); }

// Linux XP2 RVA 0x21a37d0
inline bool ComponentID::IsInvalid() const {
    return m_eOwner == -1 && m_nID == INVALID_ID;
}

inline UnitID::UnitID() {
    m_eType = UNIT;
}
}
namespace GameCore::Player {
inline void UnitID::Set(const GameCore::Player::ComponentID & source) {
    m_eOwner = static_cast<int16>(source.GetOwner());
    m_nID = source.GetID();
}
}

namespace GameCore::Player {
inline CityID::CityID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, CITY) {}
}
namespace GameCore::Player {
inline CityID::CityID() {
    m_eType = CITY;
}
}

namespace GameCore::Player {
inline DistrictID::DistrictID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, DISTRICT) {}
}
namespace GameCore::Player {
inline DistrictID::DistrictID() {
    m_eType = DISTRICT;
}
}

namespace GameCore::Player {
inline NotificationID::NotificationID() {
    m_eType = PLAYER_NOTIFICATION;
}
}
namespace GameCore::Player {
inline NotificationID::NotificationID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, PLAYER_NOTIFICATION) {}
}

namespace GameCore::Player {
inline GovernorID::GovernorID() {
    m_eType = GOVERNOR;
}
}
namespace GameCore::Player {
inline GovernorID::GovernorID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, GOVERNOR) {}
}
