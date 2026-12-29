#pragma once
namespace GameCore::Cache::Lua::XP1 { class IPlayerDiplomacy; }

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerDiplomacy::EventStream { class Entry; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { struct CapturedSpy; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Diplomacy; }
namespace GameCore::Player { struct MissionHistoryRecord; }
namespace GameCore::Player { struct OffMapSpy; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerDiplomacy_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Player {

class Diplomacy {
    friend class ::GameCore::Cache::Lua::XP1::IPlayerDiplomacy;
public:
    using Values = GameCore::PlayerDiplomacy::Reflection::Variants1;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::Cache::Player::Diplomacy::Values m_kValues;
    int m_iSpyMissionIndex;
public:
    // XP2 declaration 0x27cde40
    Diplomacy(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27cde50
    ~Diplomacy();
    // XP2 declaration 0x27cde60
    void Initialize(const GameCore::Player::Diplomacy * pkDiplomacy, bool bInitailizeChildObjects);
    // XP2 declaration 0x27cdee0
    void Uninitialize();
    // XP2 declaration 0x27cde70
    void Update(const GameCore::Player::Diplomacy * pkDiplomacy, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27ce620
    void Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27ce640
    bool IsAtWarWithHumans() const;
    // XP2 declaration 0x27ce6e0
    bool IsAtWarWith(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce7e0
    bool IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce820
    bool IsDiplomaticActionValid(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x27ce720
    bool CanDeclareWarOn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce760
    bool CanLiberateCityTo(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce7a0
    bool CanMakePeaceWith(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce9a0
    int GetAtWarChangeTurn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce9e0
    int GetDenounceTurn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cea10
    int GetDeclaredFriendshipTurn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cea40
    bool HasMet(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cea80
    int GetMetTurn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ceac0
    int GetNumPlayersMet() const;
    // XP2 declaration 0x27ceb50
    int GetAllianceLevel(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ceb90
    int GetAllianceType(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cebd0
    int GetAllianceTurnsToNextLevel(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cec10
    int GetAllianceTurnsThisLevel(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ced30
    int GetAllianceTurnsUntilExpiration(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cec50
    int GetAlliancePointsPerTurn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cec90
    ::String::Basic GetAlliancePointsTooltip(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cecf0
    int GetGrievancesWithPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce870
    bool HasDelegationAt(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce8a0
    bool HasEmbassyAt(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce970
    bool HasOpenBordersFrom(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce8d0
    bool HasDefensivePact(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27ce900
    bool IsFightingJointWarAgainst(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes ePartner) const;
    // XP2 declaration 0x27ce940
    bool IsFightingAnyJointWarWith(GameCore::PlayerTypes ePartner) const;
    // XP2 declaration 0x27ced70
    GameCore::DiplomaticVisibilityTypes GetVisibilityOn(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27cedb0
    bool IsVisibilitySourceActive(GameCore::PlayerTypes eTargetPlayer, GameCore::DiplomaticVisibilitySources eSource);
    // XP2 declaration 0x27cede0
    uint GetNextEscapingSpyID();
    // XP2 declaration 0x27cee10
    uint GetNextPursuedSpyID();
    // XP2 declaration 0x27cee40
    int GetNumSpiesCaptured() const;
    // XP2 declaration 0x27cee70
    const GameCore::Player::CapturedSpy * GetNthCapturedSpy(int iIndex);
    // XP2 declaration 0x27ceea0
    int GetNumSpiesOffMap() const;
    // XP2 declaration 0x27ceed0
    const GameCore::Player::OffMapSpy * GetNthOffMapSpy(int iIndex);
    // XP2 declaration 0x27cef00
    int GetSourceTurnsRemaining(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x27cef30
    int GetSpyCapacity() const;
    // XP2 declaration 0x27cef40
    int GetCountSpyMissions() const;
    // XP2 declaration 0x27cef70
    const GameCore::Player::MissionHistoryRecord * GetNthSpyMission(int iIndex) const;
    // XP2 declaration 0x27cefc0
    GameCore::TechTypes GetResearchAgreementTech(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27ceff0
    int ComputeResearchAgreementTurns(GameCore::PlayerTypes eOtherPlayer, GameCore::TechTypes eTech);
    // XP2 declaration 0x27cf0b0
    int ComputeDOWWarmongerPoints(GameCore::PlayerTypes eWarRecipient, GameCore::WarTypes warType);
    // XP2 declaration 0x27cf020
    int ComputeCityWarmongerPoints(GameCore::Player::ComponentID kCityID, GameCore::PlayerTypes ePreviousOwner, bool bRazeCity);
    // XP2 declaration 0x27cf080
    int CalcFavorPerTurnFromAlliances() const;
    // XP2 declaration 0x27cf0e0
    bool IsPromiseMade(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType);
    // XP2 declaration 0x27ce210
    static void Fill(const GameCore::Player::Diplomacy * pkDiplomacy, GameCore::PlayerDiplomacy::Reflection::Variants1 * pkVariants);
    // XP2 declaration 0x27ce630
    static void Fill(const GameCore::Player::Diplomacy * pkDiplomacy, GameCore::Cache::Player::Diplomacy::Values & kValues);
};

} // namespace GameCore::Cache::Player
