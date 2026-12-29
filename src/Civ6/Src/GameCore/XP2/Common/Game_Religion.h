#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game {

using BeliefList = eastl::vector<GameCore::BeliefTypes, eastl::allocator>;

using ReligiousBuildingList = eastl::vector<GameCore::BuildingTypes, eastl::allocator>;

using ReligiousUnitList = eastl::vector<GameCore::UnitTypes, eastl::allocator>;

} // namespace GameCore::Game

class AutoVariableString;

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Game {

class ReligionData {
public:
    GameCore::ReligionTypes m_eReligion;
    GameCore::PlayerTypes m_eFounder;
    int m_iTurnFounded;
    GameCore::PlotCoord m_kHolyCityCoord;
    ::String::Basic m_szCustomName;
    GameCore::Game::BeliefList m_Beliefs;
    GameCore::Game::ReligiousBuildingList m_BuildingsEnabled;
    GameCore::Game::ReligiousUnitList m_UnitsEnabled;
    int m_iAnyoneCondemnsFavor;
    bool m_bCondemnProhibited;
    bool m_bAutoSpreadsToNewCities;
    bool m_bAwardsEnvoy;
    int m_iAwardsEnvoyReligiousPressure;
    // XP2 declaration 0x2a15870
    ReligionData();
    // XP2 declaration 0x2a15920
    ReligionData(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes eFounder, bool bPantheon);
    // XP2 declaration 0x2a159f0
    ::String::Basic GetName() const;
    // XP2 declaration 0x2645840
    int GetNumBeliefs() const;
    // XP2 declaration 0x2a15aa0
    int HasBelief(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2a15a90
    void SetCustomName(::String::Basic szName);
    // XP2 declaration 0x2d9e7b0
    bool IsAutoSpreadsToNewCities() const;
    // XP2 declaration 0x2422250
    void SetAutoSpreadsToNewCities(bool bNewValue);
    // XP2 declaration 0x2d930b0
    bool IsAnyoneCondemns() const;
    // XP2 declaration 0x2d930d0
    int GetAnyoneCondemnsFavor() const;
    // XP2 declaration 0x242afd0
    void ChangeAnyoneCondemnsFavor(int iDelta);
    // XP2 declaration 0x2d930c0
    bool IsCondemnProhibited() const;
    // XP2 declaration 0x242b5e0
    void SetCondemnProhibited(bool bNewValue);
    // XP2 declaration 0x28c5460
    bool IsAwardsEnvoy() const;
    // XP2 declaration 0x2422200
    void SetAwardsEnvoy(bool bNewValue);
    // XP2 declaration 0x2b25b20
    int GetAwardsEnvoyReligiousPressure() const;
    // XP2 declaration 0x2428e70
    void SetAwardsEnvoyReligiousPressure(int iNewValue);
    // XP2 declaration 0x2a15b00
    AutoVariableString toString() const;
};

} // namespace GameCore::Game

namespace GameCore::Game { class ReligionData; }

namespace GameCore::Game {

using ReligionList = eastl::vector<GameCore::Game::ReligionData, eastl::allocator>;

} // namespace GameCore::Game

namespace GameCore::Cache::Game { class Religion; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game { class Religion; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Religion &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Religion &);
}

namespace GameCore::Game {

class Religion : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Religion &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Religion &);
    friend class GameCore::Cache::Game::Religion;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    static const uint GAME_RELIGION = 3763565670;
    FAutoArchiveClassContainer<GameCore::Game::Religion> m_syncArchive;
    FAutoVariable<eastl::vector<GameCore::Game::ReligionData, eastl::allocator>, GameCore::Game::Religion> m_kReligions;
    FAutoVariable<int, GameCore::Game::Religion> m_iMinimumFaithForNextPantheon;
    FAutoVariable<int, GameCore::Game::Religion> m_nextPantheonFounder;
public:
    // XP2 declaration 0x2a15c30
    static const GameCore::Game::Religion & Get();
    // XP2 declaration 0x2a15c50
    static GameCore::Game::Religion & Edit();
    // XP2 declaration 0x2a15c70
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a15cf0
    static GameCore::Game::Religion * CreateComponent();
    const GameCore::Game::Instance & GetParent() const;
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2a15d60
    Religion();
    // XP2 declaration 0x2a15f30
    // XP2 declaration 0x2a15f80
    virtual ~Religion();
    Religion(const GameCore::Game::Religion &);
    GameCore::Game::Religion & operator=(const GameCore::Game::Religion &);
    // XP2 declaration 0x2a15fa0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2a16060
    virtual void Uninitialize();
    // XP2 declaration 0x2a15ff0
    virtual void Reset();
    // XP2 declaration 0x2a160c0
    virtual void DoTurn();
    // XP2 declaration 0x2a16230
    void FoundPantheon(GameCore::PlayerTypes ePlayer, GameCore::BeliefTypes eBelief);
    // XP2 declaration 0x2a16650
    void FoundReligion(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion, const char * szCustomName);
    // XP2 declaration 0x2a16910
    void AddBelief(GameCore::PlayerTypes ePlayer, GameCore::BeliefTypes eBelief);
    // XP2 declaration 0x2a16cc0
    void AddBuilding(GameCore::ReligionTypes eReligion, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2a16d60
    void AddUnit(GameCore::ReligionTypes eReligion, GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2b627b0
    bool CanFoundPantheonThisTurn(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2a16ab0
    GameCore::Game::ReligionData * GetReligionCreatedByPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a16cf0
    GameCore::Game::ReligionData * GetReligion(GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x2a16e00
    const GameCore::Game::ReligionData * GetReligionCreatedByPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a16d90
    const GameCore::Game::ReligionData * GetReligion(GameCore::ReligionTypes eReligion) const;
    void SetMinimumFaithNextPantheon(int);
    // XP2 declaration 0x2767400
    int GetMinimumFaithNextPantheon() const;
    // XP2 declaration 0x2a16e70
    bool HasBeenFounded(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2a16ed0
    bool HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a16480
    bool IsInSomePantheon(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2a16f10
    bool IsInSomeReligion(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2a16fa0
    bool IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2a170a0
    bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x20a0df0
    const GameCore::Game::ReligionList & GetReligions() const;
    // XP2 declaration 0x2a171f0
    bool IsEnabledByThisReligion(GameCore::ReligionTypes eReligion, GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2a17290
    bool IsEnabledByThisReligion(GameCore::ReligionTypes eReligion, GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2a164f0
    void UpdatePlayerCities(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a16b20
    void UpdateCitiesInReligion(GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x2a17330
    void UpdateNextReligionForCities();
    // XP2 declaration 0x2a173f0
    void MarkNearbyCitiesDirty(GameCore::PlotCoord kLocation);
private:
    // XP2 declaration 0x2a16fe0
    bool HasBeliefOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2a17120
    int GetNumBeliefsOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const;
};

// Linux XP2 RVA 0x2d9e7b0
inline bool ReligionData::IsAutoSpreadsToNewCities() const {
    return m_bAutoSpreadsToNewCities;
}

} // namespace GameCore::Game

#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Game {
inline int ReligionData::GetNumBeliefs() const {
    return static_cast<int>(m_Beliefs.size());
}
}

namespace GameCore::Game {
inline void ReligionData::SetAutoSpreadsToNewCities(bool bNewValue) {
    m_bAutoSpreadsToNewCities = bNewValue;
}
}
namespace GameCore::Game {
inline bool ReligionData::IsAnyoneCondemns() const {
    return m_iAnyoneCondemnsFavor > 0;
}
}
namespace GameCore::Game {
inline void ReligionData::ChangeAnyoneCondemnsFavor(int iDelta) {
    m_iAnyoneCondemnsFavor = static_cast<int>(static_cast<uint>(m_iAnyoneCondemnsFavor) + iDelta);
}
}
namespace GameCore::Game {
inline bool ReligionData::IsCondemnProhibited() const {
    return m_bCondemnProhibited;
}
}
namespace GameCore::Game {
inline void ReligionData::SetCondemnProhibited(bool bNewValue) {
    m_bCondemnProhibited = bNewValue;
}
}
namespace GameCore::Game {
inline bool ReligionData::IsAwardsEnvoy() const {
    return m_bAwardsEnvoy;
}
}
namespace GameCore::Game {
inline void ReligionData::SetAwardsEnvoy(bool bNewValue) {
    m_bAwardsEnvoy = bNewValue;
}
}
namespace GameCore::Game {
inline int ReligionData::GetAwardsEnvoyReligiousPressure() const {
    return m_iAwardsEnvoyReligiousPressure;
}
}
namespace GameCore::Game {
inline void ReligionData::SetAwardsEnvoyReligiousPressure(int iNewValue) {
    m_iAwardsEnvoyReligiousPressure = static_cast<int>(static_cast<uint>(m_iAwardsEnvoyReligiousPressure) + iNewValue);
}
}
namespace GameCore::Game {
inline ReligionData::ReligionData(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes eFounder, bool bPantheon) : m_eReligion(eReligion), m_eFounder(eFounder),
      m_iAnyoneCondemnsFavor(0), m_bCondemnProhibited(false), m_bAutoSpreadsToNewCities(false),
      m_bAwardsEnvoy(false), m_iAwardsEnvoyReligiousPressure(0) {
    m_iTurnFounded = Context::Globals::GetGame()->GetCurrentGameTurn();
}
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2d930d0
inline int ReligionData::GetAnyoneCondemnsFavor() const {
    return m_iAnyoneCondemnsFavor;
}

} // namespace GameCore::Game

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
namespace GameCore::Game {
inline bool Religion::CanFoundPantheonThisTurn(PlayerTypes player) const {
    return m_nextPantheonFounder == static_cast<int>(player);
}
}
namespace GameCore::Game {
inline const GameCore::Game::ReligionList & Religion::GetReligions() const {
    return m_kReligions.get();
}
}
inline int GameCore::Game::Religion::GetMinimumFaithNextPantheon() const { return m_iMinimumFaithForNextPantheon.get(); }
