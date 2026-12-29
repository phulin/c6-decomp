#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

namespace GameCore::Cache::Player {

using PlayerID = GameCore::Player::ComponentID;

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Lua::XP2 { class ICityCulturalIdentity; }
namespace GameCore::Cache::Lua::XP1 { class IPlayerDiplomacy; }
namespace GameCore::Cache::Lua { class ICityCulturalIdentity; }
namespace GameCore::Cache::Lua { class IPlayer; }

namespace GameCore::Cache::AI { class Diplomatic; }
namespace GameCore::Cache::AI { class GrandStrategic; }
namespace GameCore::Cache::AI { class InfluenceMap; }
namespace GameCore::Cache::Player { class Cities; }
namespace GameCore::Cache::Player { class Culture; }
namespace GameCore::Cache::Player { class Diplomacy; }
namespace GameCore::Cache::Player { class Districts; }
namespace GameCore::Cache::Player::EventStream { class PlayerEntry; }
namespace GameCore::Cache::Player { class Governors; }
namespace GameCore::Cache::Player { class GreatPeoplePoints; }
namespace GameCore::Cache::Player { class Improvements; }
namespace GameCore::Cache::Player { class Influence; }
namespace GameCore::Cache::Player { class InstanceValues; }
namespace GameCore::Cache::Player { class Religion; }
namespace GameCore::Cache::Player { class Resources; }
namespace GameCore::Cache::Player { class Stats; }
namespace GameCore::Cache::Player { class Techs; }
namespace GameCore::Cache::Player { class Trade; }
namespace GameCore::Cache::Player { class Treasury; }
namespace GameCore::Cache::Player { class Units; }
namespace GameCore::Cache::Player { class WMDs; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Player {

class Instance {
    friend class ::GameCore::Cache::Lua::XP2::ICityCulturalIdentity;
    friend class ::GameCore::Cache::Lua::XP1::IPlayerDiplomacy;
    friend class ::GameCore::Cache::Lua::ICityCulturalIdentity;
    friend class ::GameCore::Cache::Lua::IPlayer;
protected:
    GameCore::Player::Reflection::Constants1 m_kConstant;
    GameCore::Player::Reflection::Variants1 m_kVariant;
    ::Data::TypedVariantMap m_kProperties;
    GameCore::Cache::Player::InstanceValues * m_pkValues;
public:
    // XP2 declaration 0x27e2300
    Instance(GameCore::PlayerTypes eID);
    Instance(const GameCore::Cache::Player::Instance &);
    Instance(GameCore::Cache::Player::Instance &&);
    // XP2 declaration 0x27e23f0
    ~Instance();
    // XP2 declaration 0x27e2430
    void Initialize(const GameCore::Player::Instance * pkPlayer, bool bInitializeChildObjects);
    // XP2 declaration 0x27e2a00
    void Uninitialize();
    // XP2 declaration 0x27e2b50
    void Update(const GameCore::Player::Instance * pkPlayer, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27e2f00
    void Update(const GameCore::Cache::Player::EventStream::PlayerEntry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27e2b40
    bool IsInitialized() const;
    // XP2 declaration 0x27063a0
    GameCore::PlayerTypes GetID() const;
    // XP2 declaration 0x279b930
    GameCore::Cache::Player::PlayerID GetComponentID() const;
    // XP2 declaration 0x279b5a0
    GameCore::TeamTypes GetTeam() const;
    // XP2 declaration 0x27796d0
    bool IsAlive() const;
    // XP2 declaration 0x2706370
    bool WasEverAlive() const;
    // XP2 declaration 0x278a410
    bool IsHuman() const;
    // XP2 declaration 0x279b980
    bool IsAI() const;
    // XP2 declaration 0x27e2f40
    bool IsBarbarian() const;
    // XP2 declaration 0x280edf0
    bool IsFreeCities() const;
    // XP2 declaration 0x278a400
    bool IsMajor() const;
    // XP2 declaration 0x279b970
    bool IsMinor() const;
    // XP2 declaration 0x271c960
    bool IsTurnActive() const;
    // XP2 declaration 0x27e3220
    bool IsTurnActiveComplete() const;
    // XP2 declaration 0x2c8d250
    bool NeedsTurnActiveUpdate() const;
    // XP2 declaration 0x27e3260
    bool CanUnreadyTurn() const;
    // XP2 declaration 0x2c8d240
    bool IsSimultaneousTurns() const;
    // XP2 declaration 0x279b950
    int GetScore() const;
    // XP2 declaration 0x27e2fe0
    int GetCategoryScore(int eCategory) const;
    // XP2 declaration 0x27e3040
    GameCore::FixedPoint GetCivilianLoyalty() const;
    // XP2 declaration 0x27e30a0
    int GetFavor() const;
    // XP2 declaration 0x27e30d0
    GameCore::FixedPoint GetFavorPerTurn() const;
    // XP2 declaration 0x27e3150
    std::string GetFavorPerTurnToolTip() const;
    // XP2 declaration 0x27e31f0
    int GetFavorEnteringCongress() const;
    // XP2 declaration 0x279b960
    GameCore::EraTypes GetEra() const;
    // XP2 declaration 0x2c8d230
    GameCore::CivilizationTypes GetCivilization() const;
    // XP2 declaration 0x27e2f80
    GameCore::FixedPoint GetYieldRate(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x27e32a0
    const GameCore::Cache::Player::Cities & GetCities() const;
    // XP2 declaration 0x27e32b0
    const GameCore::Cache::Player::Districts & GetDistricts() const;
    // XP2 declaration 0x27e32c0
    const GameCore::Cache::Player::Techs & GetTechs() const;
    // XP2 declaration 0x27e32d0
    const GameCore::Cache::Player::Resources & GetResources() const;
    // XP2 declaration 0x27e32e0
    const GameCore::Cache::Player::Culture & GetCulture() const;
    // XP2 declaration 0x27e32f0
    const GameCore::Cache::Player::Diplomacy & GetDiplomacy() const;
    // XP2 declaration 0x27e3300
    const GameCore::Cache::AI::Diplomatic & GetDiplomaticAI() const;
    // XP2 declaration 0x27e3310
    const GameCore::Cache::AI::GrandStrategic & GetGrandStrategicAI() const;
    // XP2 declaration 0x27e3320
    const GameCore::Cache::Player::Religion & GetReligion() const;
    // XP2 declaration 0x27e3330
    const GameCore::Cache::Player::Trade & GetTrade() const;
    // XP2 declaration 0x27e3340
    const GameCore::Cache::Player::Treasury & GetTreasury() const;
    // XP2 declaration 0x27e3350
    const GameCore::Cache::Player::Units & GetUnits() const;
    // XP2 declaration 0x27e3360
    const GameCore::Cache::Player::WMDs & GetWMDs() const;
    // XP2 declaration 0x27e3370
    const GameCore::Cache::Player::Improvements & GetImprovements() const;
    // XP2 declaration 0x27e3380
    const GameCore::Cache::Player::Stats & GetStats() const;
    // XP2 declaration 0x27e3390
    const GameCore::Cache::Player::GreatPeoplePoints & GetGreatPeoplePoints() const;
    // XP2 declaration 0x27e33a0
    const GameCore::Cache::Player::Influence & GetInfluence() const;
    // XP2 declaration 0x27e33b0
    const GameCore::Cache::AI::InfluenceMap & GetInfluenceMap() const;
    // XP2 declaration 0x27e33c0
    const GameCore::Cache::Player::Governors & GetGovernors() const;
    // XP2 declaration 0x27e28d0
    GameCore::Cache::Player::Cities & EditCities();
    // XP2 declaration 0x27e28e0
    GameCore::Cache::Player::Districts & EditDistricts();
    // XP2 declaration 0x27e2900
    GameCore::Cache::Player::Techs & EditTechs();
    // XP2 declaration 0x27e2960
    GameCore::Cache::Player::Resources & EditResources();
    // XP2 declaration 0x27e2910
    GameCore::Cache::Player::Culture & EditCulture();
    // XP2 declaration 0x27e2920
    GameCore::Cache::Player::Diplomacy & EditDiplomacy();
    // XP2 declaration 0x27e2930
    GameCore::Cache::AI::Diplomatic & EditDiplomaticAI();
    // XP2 declaration 0x27e2940
    GameCore::Cache::AI::GrandStrategic & EditGrandStrategicAI();
    // XP2 declaration 0x27e2950
    GameCore::Cache::Player::Religion & EditReligion();
    // XP2 declaration 0x27e2970
    GameCore::Cache::Player::Trade & EditTrade();
    // XP2 declaration 0x27e2980
    GameCore::Cache::Player::Treasury & EditTreasury();
    // XP2 declaration 0x27e28f0
    GameCore::Cache::Player::Units & EditUnits();
    // XP2 declaration 0x27e2990
    GameCore::Cache::Player::WMDs & EditWMDs();
    // XP2 declaration 0x27e29a0
    GameCore::Cache::Player::Improvements & EditImprovements();
    // XP2 declaration 0x27e29b0
    GameCore::Cache::Player::Stats & EditStats();
    // XP2 declaration 0x27e29c0
    GameCore::Cache::Player::GreatPeoplePoints & EditGreatPeoplePoints();
    // XP2 declaration 0x27e29d0
    GameCore::Cache::Player::Influence & EditInfluence();
    // XP2 declaration 0x27e29e0
    GameCore::Cache::AI::InfluenceMap & EditInfluenceMap();
    // XP2 declaration 0x27e29f0
    GameCore::Cache::Player::Governors & EditGovernors();
    ::Data::TypedVariantMap & EditProperties();
    // XP2 declaration 0x279e630
    const ::Data::TypedVariantMap & GetProperties() const;
    // XP2 declaration 0x279e580
    const ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0> > & GetAgendas() const;
    // XP2 declaration 0x28134a0
    const ::Types::Vector<GameCore::DiplomaticVisibilityTypes, ::Types::LinearAlloc::Default<1, 0> > & GetAgendaVisibilities() const;
    // XP2 declaration 0x27e2750
    static void Fill(const GameCore::Player::Instance * pkPlayer, GameCore::Player::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27e2790
    static void Fill(const GameCore::Player::Instance * pkPlayer, GameCore::Player::Reflection::Variants1 * pkData, bool bOnlyChanged);
};

} // namespace GameCore::Cache::Player

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Cache::Player {
inline bool Instance::WasEverAlive() const {
    return m_kConstant.m_bWasEverAlive;
}
}
namespace GameCore::Cache::Player {
inline GameCore::PlayerTypes Instance::GetID() const {
    return m_kConstant.m_id;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsTurnActive() const {
    return m_kVariant.m_bIsTurnActive;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsAlive() const {
    return m_kVariant.m_bIsAlive;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsMajor() const {
    return m_kVariant.m_bIsMajor;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsHuman() const {
    return m_kVariant.m_bIsHuman;
}
}

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.h"
namespace GameCore::Cache::Player {
inline GameCore::TeamTypes Instance::GetTeam() const {
    return m_kConstant.m_team;
}
}
namespace GameCore::Cache::Player {
inline GameCore::Cache::Player::PlayerID Instance::GetComponentID() const {
    return {GameCore::PlayerTypes(m_kConstant.m_id), 0, GameCore::Player::ComponentID::PLAYER};
}
}
namespace GameCore::Cache::Player {
inline int Instance::GetScore() const {
    return m_kVariant.m_iScore;
}
}
namespace GameCore::Cache::Player {
inline GameCore::EraTypes Instance::GetEra() const {
    return m_kVariant.m_eEra;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsMinor() const {
    return m_kVariant.m_bIsMinor;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsAI() const {
    return WasEverAlive() && !IsHuman();
}
}
namespace GameCore::Cache::Player {
inline const ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0> > & Instance::GetAgendas() const {
    return m_kVariant.m_aeAgendas;
}
}
namespace GameCore::Cache::Player {
inline const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}
}

namespace GameCore::Cache::Player {
inline bool Instance::IsFreeCities() const {
    return m_kVariant.m_bIsFreeCities;
}
}
namespace GameCore::Cache::Player {
inline const ::Types::Vector<GameCore::DiplomaticVisibilityTypes, ::Types::LinearAlloc::Default<1, 0> > & Instance::GetAgendaVisibilities() const {
    return m_kVariant.m_aeAgendaVisibilities;
}
}
namespace GameCore::Cache::Player {
inline GameCore::CivilizationTypes Instance::GetCivilization() const {
    return m_kConstant.m_eCivilization;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::IsSimultaneousTurns() const {
    return m_kVariant.m_bIsSimultaneousTurns;
}
}
namespace GameCore::Cache::Player {
inline bool Instance::NeedsTurnActiveUpdate() const {
    return m_kVariant.m_bNeedsTurnActiveUpdate;
}
}
