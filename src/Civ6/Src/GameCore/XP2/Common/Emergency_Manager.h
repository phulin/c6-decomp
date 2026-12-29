#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Emergency {

enum FailureTypes { NO_FAILURE = -1, CITY_ORIGINAL_OWNER = 0, CITY_PREVIOUS_OWNER = 1, CITY_GIFTED = 2, CITY_DESTROYED = 3, TARGET_DEFEATED = 4, NUM_FAILURETYPES = 5, };

} // namespace GameCore::Emergency

namespace GameCore::Cache::Emergency { class Manager; }
namespace GameCore::Congress { class Manager; }
namespace GameCore::Emergency { class Manager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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

namespace GameCore::Emergency { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"

namespace GameCore::Emergency {

class EmergencySignal {
public:
    GameCore::PlayerTypes eTarget;
    GameCore::EmergencyTypes eEmergency;
    int iStartingTurn;
    GameCore::PlayerTypes ePlayer;
    GameCore::Events::EventTypes eEvent;
    // XP2 declaration 0x293a520
    EmergencySignal() = default;
    // XP2 declaration 0x2939020
    EmergencySignal(const GameCore::PlayerTypes ePlayer, const GameCore::Emergency::Instance * pInstance, const GameCore::Events::EventTypes eEvent);
};

} // namespace GameCore::Emergency

namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace GameCore::Emergency { class EmergencySignal; }
namespace GameCore::Emergency { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameCore::Emergency { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Emergency::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Emergency::Manager &);
}

namespace GameCore::Emergency {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Emergency::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Emergency::Manager &);
    using EmergencyItemConstReferences = ::Types::Vector<const GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> >;
    using EmergencyItemReferences = ::Types::Vector<GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> >;
    using EmergencyItems = eastl::list<GameCore::Emergency::Instance, eastl::allocator>;
    using EmergencySignals = eastl::list<GameCore::Emergency::EmergencySignal, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    static const uint GAME_EMERGENCY_LOGGING = 319007059;
    ::Types::Vector<GameCore::Message::Handle, ::Types::LinearAlloc::Default<1, 0> > m_scoreHandles;
    GameCore::Message::Handle m_OnPlayerDestroyed;
    GameCore::Message::Handle m_OnPlayerTurnStart;
    ::Types::Vector<GameCore::Message::Handle, ::Types::LinearAlloc::Default<1, 0> > m_handles;
    GameCore::Emergency::Manager::EmergencyItems m_Emergencies;
    GameCore::Emergency::Manager::EmergencyItems m_tempEmergencies;
    GameCore::Emergency::Manager::EmergencySignals m_EmergencySignals;
public:
    // XP2 declaration 0x292a390
    static const GameCore::Emergency::Manager & Get();
    // XP2 declaration 0x292a3b0
    static GameCore::Emergency::Manager & Edit();
    // XP2 declaration 0x292a3d0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x292a450
    static GameCore::Emergency::Manager * CreateComponent();
    // XP2 declaration 0x292a4c0
    Manager();
    // XP2 declaration 0x292a620
    // XP2 declaration 0x292a680
    virtual ~Manager();
    // XP2 declaration 0x292a6a0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x292c000
    virtual void Uninitialize();
    // XP2 declaration 0x292c440
    virtual void Reset();
    // XP2 declaration 0x292c470
    virtual void DoTurn();
    // XP2 declaration 0x292e830
    GameCore::Emergency::Instance * EditEmergency(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType);
    // XP2 declaration 0x292ea20
    const GameCore::Emergency::Instance * GetEmergency(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType) const;
    // XP2 declaration 0x292ebe0
    void GetPlayersEmergencies(::Types::Vector<const GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> > & arrayToFill, GameCore::PlayerTypes eMember) const;
    // XP2 declaration 0x292ecf0
    ::Types::Vector<const GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> > GetPlayersEmergencies(GameCore::PlayerTypes eMember, GameCore::EmergencyTypes eEmergency) const;
    // XP2 declaration 0x292edf0
    ::Types::Vector<const GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> > GetPlayersCompletedEmergencies(GameCore::PlayerTypes eMember, GameCore::EmergencyTypes eEmergency) const;
    // XP2 declaration 0x292e950
    GameCore::Emergency::Instance * EditEmergency(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType, int iStartingTurn);
    // XP2 declaration 0x292eb20
    const GameCore::Emergency::Instance * GetEmergency(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType, int iStartingTurn) const;
    // XP2 declaration 0x292ea00
    GameCore::Emergency::Instance * EditEmergency(const GameEffects::EmergencyReference emergency);
    // XP2 declaration 0x292ebc0
    const GameCore::Emergency::Instance * GetEmergency(const GameEffects::EmergencyReference emergency) const;
    // XP2 declaration 0x2933560
    void PrepareEmergencyForCongress(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType);
    // XP2 declaration 0x2930920
    void RejectEmergency(GameCore::PlayerTypes eRejectee, GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType);
    // XP2 declaration 0x292efa0
    void GetCurrentEmergencies(GameCore::Emergency::Manager::EmergencyItemConstReferences & arrayToFill) const;
    // XP2 declaration 0x292f080
    void GetPendingEmergencies(GameCore::Emergency::Manager::EmergencyItemConstReferences & arrayToFill) const;
    // XP2 declaration 0x292d0d0
    GameCore::Emergency::FailureTypes ConfirmEmergency(GameCore::Emergency::Instance * pEmergency, bool bOngoing) const;
    // XP2 declaration 0x292f160
    bool GetNextEmergencyThatNeedsPlayerAttention(GameCore::PlayerTypes currentPlayer, GameCore::PlayerTypes & eTarget, GameCore::EmergencyTypes & eEmergencyType) const;
    // XP2 declaration 0x292d0c0
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x292b2c0
    GameCore::Game::Instance * EditParent();
private:
    // XP2 declaration 0x292b4b0
    void AttachScoreListeners();
    // XP2 declaration 0x292c1b0
    void DetachScoreListeners();
    // XP2 declaration 0x2931de0
    void ChangePlayerScore(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergency, int amount);
    // XP2 declaration 0x2931ee0
    void ChangePlayerScore(GameCore::PlayerTypes ePlayer, GameCore::EmergencyTypes eEmergency, int amount);
    // XP2 declaration 0x2933580
    void ExpandEmergencyInvitees(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x292f2c0
    void FillEmergency(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x292f5c0
    void StartEmergency(GameCore::PlayerTypes eTarget, const GameCore::Definition::EmergencyAllianceReference & kEmergency, std::function<void (GameCore::Emergency::Instance *)> FUNC);
    // XP2 declaration 0x292d280
    void ApplyEmergency(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x292db40
    void RemoveEmergency(GameCore::Emergency::Instance * pEmergency, bool bSuccess);
    // XP2 declaration 0x292fcb0
    void ApplyBuffs(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x2930480
    void ApplyRewards(GameCore::Emergency::Instance * pEmergency, bool bSuccess);
    // XP2 declaration 0x2930290
    void RemoveBuffs(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x292fe20
    void ApplyPeace(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x2930050
    void ApplyNotDeclaredFriends(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x292fed0
    void ApplyWar(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x2930190
    void ApplySharedVis(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x2930810
    void RemoveSharedVis(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x29300e0
    void ApplyOpenBorders(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x2930760
    void RemoveOpenBorders(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x29308a0
    void MembersNeedToLookAtEmergency(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x2930220
    void TargetNeedsToLookAtEmergency(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x29309e0
    void PlayerGlancedAtEmergency(GameCore::PlayerTypes playerID, GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x2930e40
    void ApplyFunctionToMatchingEmergencies(const GameCore::Definition::EmergencyAllianceReference & kEmergencyDef, std::function<void (GameCore::Emergency::Instance *)> FUNC);
    // XP2 declaration 0x292eee0
    void EditPlayersEmergencies(::Types::Vector<GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> > & arrayToFill, GameCore::PlayerTypes eMember);
    // XP2 declaration 0x2930f20
    void CheckMilitaryAllianceStart(GameCore::PlayerTypes ePreviousOwner, GameCore::PlayerTypes eTarget, const GameCore::City::Instance * city, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931060
    void CheckSettlementAllianceStart(const GameCore::City::Instance * city, bool bCopiedCity, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x29310f0
    void CheckCityStateStart(GameCore::PlayerTypes ePreviousOwner, const GameCore::City::Instance * city, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x29311c0
    void CheckReligiousStart(GameCore::City::Instance * city, GameCore::ReligionTypes rOld, GameCore::ReligionTypes rNew, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931380
    void CheckSpyingStart(const GameCore::Player::Instance * pTarget, const GameCore::Player::Instance * pDefender, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931400
    void CheckNuclearStart(const GameCore::Player::Instance * pTarget, const GameCore::PlotCoord &, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931470
    void CheckBackstabStart(GameCore::Player::Instance * pTarget, GameCore::Player::Instance * pDefender, const GameCore::Definition::EmergencyAllianceReference & kEmergency, GameCore::WarTypes eWar);
    // XP2 declaration 0x2931520
    void CheckAidRequestStart(GameCore::PlayerTypes eDamagedPlayer, uint numTiles, uint numPop, uint numUnits, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931710
    void CheckInjectionStart(const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931630
    void CheckMilitaryAidStart(GameCore::Player::Instance * pTarget, GameCore::Player::Instance * pDefender, const GameCore::Definition::EmergencyAllianceReference & kEmergency, GameCore::WarTypes eWar);
    // XP2 declaration 0x2931780
    void CheckMilitaryAllianceGoal(GameCore::PlayerTypes eTarget, const GameCore::City::Instance * city, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931800
    void CheckCityStateGoal(const GameCore::City::Instance * city, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931880
    void CheckReligiousGoal(const GameCore::City::Instance * city, GameCore::ReligionTypes rOld, GameCore::ReligionTypes rNew, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931930
    void CheckNewReligiousGoal(const GameCore::Definition::EmergencyAllianceReference & kEmergency, uint iTurn);
    // XP2 declaration 0x2931fe0
    void ScoreOnProjectComplete(GameCore::City::Instance * pCity, GameCore::ProjectTypes eProject, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29320b0
    void ScoreOnMilitaryInEnemyTerritory(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932290
    void ScoreOnAttackedEnemyCity(const GameCore::Combat::Results & kResults, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932330
    void ScoreOnKilledEnemy(const GameCore::Combat::Results & kResults, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29323f0
    void ScoreOnReligionAttack(const GameCore::Combat::Results & kResults, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932490
    void ScoreOnReligionInEnemyTerritory(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932790
    void ScoreOnGoldPerTurn(GameCore::PlayerTypes eSender, GameCore::PlayerTypes eTarget, const GameCore::Diplomacy::Deal::Instance & pDeal, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29329a0
    void ScoreOnGoldPerTurnReneged(GameCore::PlayerTypes eSender, GameCore::PlayerTypes eTarget, const GameCore::Diplomacy::Deal::Item::Instance & dealItem, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932b20
    void ScoreOnGoldFromDeal(GameCore::PlayerTypes eSender, GameCore::PlayerTypes eTarget, const GameCore::Diplomacy::Deal::Instance & pDeal, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2933150
    void ScoreOnGreatPersonPoints(GameCore::Player::Instance * pPlayer, GameCore::GreatPersonClassTypes eGreatPerson, int iAmount, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29331f0
    void ScoreFromBuilding(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29333a0
    void ScoreFromDistrict(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932c10
    void ScoreOnFavorPerTurn(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932ce0
    void ScoreOnCO2PerTurn(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932dd0
    void ScoreOnBadCO2PerTurn(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932ee0
    void ScoreOnAtWarPerTurn(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29330f0
    void ScoreOnSacrificedUnit(const GameCore::Unit::Instance * pUnit, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29319a0
    void GetLowestLoyaltyCities(::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & sortedCities, uint numCities, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2931b70
    void OnPlayerTurnStarted(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2931cb0
    void OnPlayerDestroyed(GameCore::Player::Instance * pDestroyedPlayer);
};

} // namespace GameCore::Emergency

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
inline int GameCore::Emergency::Instance::GetStartingTurn() const { return iStartingTurn; }
namespace GameCore::Emergency {
inline ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::begin() const {
    return m_Members.begin();
}
}
namespace GameCore::Emergency {
inline ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::end() const {
    return m_Members.end();
}
}
namespace GameCore::Emergency {
inline ::Types::Vector<PlayerTypes, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetMemberPlayersEnd() const {
    return m_Members.end();
}
}

namespace GameCore::Emergency {

// Linux XP2 RVA 0x206dd50
inline GameCore::PlayerTypes Instance::GetTarget() const {
    return eTarget;
}

// Linux XP2 RVA 0x208e960
inline GameCore::EmergencyTypes Instance::GetType() const { return eEmergencyType; }

// Linux XP2 RVA 0x206dd10
inline ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetData(Instance::DataTypes eDataType) const {
    return m_DataType == eDataType ? m_Data.get_iterator_const(0) : m_Data.end();
}

// Linux XP2 RVA 0x206dd30
inline ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Instance::GetDataEnd() const {
    return m_Data.end();
}

// Linux XP2 RVA 0x2430320
inline int Instance::GetPlayerScore(PlayerTypes ePlayer) const {
    return unsigned(ePlayer) < m_PlayerScores.size() ? m_PlayerScores[static_cast<std::int64_t>(ePlayer)] : 0;
}

// Linux XP2 RVA 0x272eb70
inline ::String::Basic Instance::GetStringData(uint iIndex) const {
    return iIndex < m_sStringData.size() ? m_sStringData[iIndex] : ::String::Basic("");
}

// Linux XP2 RVA 0x272ece0
inline uint Instance::GetNumGoals() const {
    return m_Success.size();
}

// Linux XP2 RVA 0x272ecf0
inline bool Instance::GetStatus(uint uIndex) const { return uIndex < m_Success.size() ? m_Success[uIndex] : false; }

// Linux XP2 RVA 0x208e950
inline bool Instance::IsComplete() const {
    return bComplete;
}

// Linux XP2 RVA 0x2c4f5c0
inline bool Instance::IsExpired() const {
    return bExpired;
}

// Linux XP2 RVA 0x2c4f800
inline int Instance::GetEndingTurn() const { return iEndingTurn; }

} // namespace GameCore::Emergency

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
namespace GameCore::Emergency {
inline EmergencySignal::EmergencySignal(const PlayerTypes ePlayer, const Instance * pInstance, const Events::EventTypes eEvent) {
    this->ePlayer = ePlayer;
    eEmergency = pInstance->GetType();
    iStartingTurn = pInstance->GetStartingTurn();
    eTarget = pInstance->GetTarget();
    this->eEvent = eEvent;
}
}

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"

namespace GameCore::Emergency {
inline Instance * Manager::EditEmergency(PlayerTypes eTarget, EmergencyTypes eEmergencyType, int iStartingTurn) {
    for (auto& entry : m_Emergencies)
        if (entry.eTarget == eTarget && (int(eEmergencyType) == -1 || entry.eEmergencyType == eEmergencyType) &&
            entry.iStartingTurn == iStartingTurn) return &entry;
    return nullptr;
}
}
