#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Cache::Game { class GreatPeople; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Lua { class IGameGreatPeople; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Game { class GreatPeople; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::GreatPeople &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::GreatPeople &);
}

namespace GameCore::Game {

class GreatPeople : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::GreatPeople &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::GreatPeople &);
    friend class GameCore::Lua::IGameGreatPeople;
    friend class GameCore::Cache::Game::GreatPeople;
public:
    struct TimelineEntry;
    struct RejectionEntry;
    struct GuaranteeEntry;
private:
    struct NewPersonInitializationParameters;
    using Timeline = eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>;
    using GuaranteeList = eastl::vector<GameCore::Game::GreatPeople::GuaranteeEntry, eastl::allocator>;
    using CandidateList = GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    struct TimelineEntry {
        GameCore::GreatPersonIndividualTypes m_eIndividual;
        GameCore::GreatPersonClassTypes m_eClass;
        GameCore::EraTypes m_eEra;
        int m_iCost;
        GameCore::PlayerTypes m_eClaimant;
        int m_iTurnGranted;
        // XP2 declaration 0x29ce270
        TimelineEntry();
        // XP2 declaration 0x29ce290
        TimelineEntry(GameCore::GreatPersonIndividualTypes eIndividual, GameCore::GreatPersonClassTypes eClass, GameCore::EraTypes eEra, int iCost);
        // XP2 declaration 0x29ce2b0
        bool IsValid() const;
        // XP2 declaration 0x29ce2d0
        AutoVariableString toString() const;
        // XP2 declaration 0x29ce340
        ::String::Basic toLogString() const;
    };
    struct RejectionEntry {
        GameCore::GreatPersonIndividualTypes m_eIndividual;
        GameCore::PlayerTypes m_eRejectingPlayer;
        // XP2 declaration 0x29ce430
        RejectionEntry();
        // XP2 declaration 0x29ce440
        RejectionEntry(GameCore::GreatPersonIndividualTypes eIndividual, GameCore::PlayerTypes eRejectingPlayer);
        // XP2 declaration 0x29ce450
        AutoVariableString toString() const;
    };
    struct GuaranteeEntry {
        GameCore::GreatPersonClassTypes m_eClass;
        GameCore::PlayerTypes m_ePlayer;
        GameCore::EraTypes m_eEra;
        // XP2 declaration 0x29ce4b0
        GuaranteeEntry();
        // XP2 declaration 0x29ce4c0
        GuaranteeEntry(GameCore::GreatPersonClassTypes eClass, GameCore::PlayerTypes ePlayer, GameCore::EraTypes eEra);
        // XP2 declaration 0x29ce4d0
        AutoVariableString toString() const;
    };
    static const int GAME_GREATPEOPLE_LOGGING = -810936080;
private:
    struct NewPersonInitializationParameters {
        bool bDepleteMovement;
        bool bBypassPresentTimeline;
        GameCore::YieldTypes ePatronageYield;
        int iPatronagePercent;
        // XP2 declaration 0x29d3b60
        NewPersonInitializationParameters();
    };
    FAutoArchiveClassContainer<GameCore::Game::GreatPeople> m_syncArchive;
    FAutoVariable<bool, GameCore::Game::GreatPeople> m_bTimelineInitialized;
    FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>, GameCore::Game::GreatPeople> m_vPastTimeline;
    FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>, GameCore::Game::GreatPeople> m_vPresentTimeline;
    FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::RejectionEntry, eastl::allocator>, GameCore::Game::GreatPeople> m_vRejectionList;
    FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::GuaranteeEntry, eastl::allocator>, GameCore::Game::GreatPeople> m_vGuaranteeList;
    GameCore::Message::Handle m_onGreatPersonPointsChanged;
    GameCore::Message::Handle m_onGameEraChanged;
    GameCore::Message::Handle m_onPlayerChangeEra;
public:
    // XP2 declaration 0x29ce140
    static const GameCore::Game::GreatPeople & Get();
    // XP2 declaration 0x29ce160
    static GameCore::Game::GreatPeople & Edit();
    // XP2 declaration 0x29ce180
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x29ce200
    static GameCore::Game::GreatPeople * CreateComponent();
    // XP2 declaration 0x29ce530
    GreatPeople();
    // XP2 declaration 0x29ce810
    // XP2 declaration 0x29ce8a0
    virtual ~GreatPeople();
    GreatPeople(const GameCore::Game::GreatPeople &);
    GameCore::Game::GreatPeople & operator=(const GameCore::Game::GreatPeople &);
    // XP2 declaration 0x29ce8c0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x29ceb30
    virtual void Uninitialize();
    // XP2 declaration 0x29d2d50
    virtual void Reset();
    // XP2 declaration 0x29ceb80
    bool IsClassAvailable(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x29cebe0
    GameCore::GreatPersonIndividualTypes GetAvailablePersonByClass(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x29cec10
    GameCore::EraTypes GetAvailablePersonEraByClass(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x29cec40
    int GetNumPeopleReceived(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29cecb0
    int GetNumActiveClaims(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29ced00
    bool CanClaimPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x29cee30
    int GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x29cedb0
    bool CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x29cf080
    int GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x29cf0e0
    bool CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x29cf190
    int GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x29cf310
    bool CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x29cee80
    bool CanEverEarnIndividual(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, ::String::Basic * pText) const;
    // XP2 declaration 0x29d05c0
    bool CanEverEarnClass(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonClassTypes eClass, bool bCheckSpawnLocations, ::String::Basic * pText) const;
    // XP2 declaration 0x29d0d70
    void GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, ::String::Basic & sText) const;
    // XP2 declaration 0x29cec50
    int CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes eClassFilter, GameCore::PlayerTypes eRecipient) const;
    // XP2 declaration 0x29d0db0
    int CountPeopleReceivedByPlayer(GameCore::EraTypes eEraFilter, GameCore::PlayerTypes eRecipient) const;
    // XP2 declaration 0x29d0e10
    void GetActionNameText(GameCore::GreatPersonIndividualTypes eIndividual, ::String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d0fb0
    void GetActionUsageText(GameCore::GreatPersonIndividualTypes eIndividual, ::String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d1c90
    void GetActionEffectText(GameCore::GreatPersonIndividualTypes eIndividual, ::String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d2040
    bool HasPassiveEffect(GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x29d20e0
    void GetPassiveNameText(GameCore::GreatPersonIndividualTypes eIndividual, ::String::Basic & sText) const;
    // XP2 declaration 0x29d2240
    void GetPassiveEffectText(GameCore::GreatPersonIndividualTypes eIndividual, ::String::Basic & sText) const;
    // XP2 declaration 0x29d0a00
    GameCore::PlotCoord GetBestSpawnLocation(GameCore::GreatPersonClassTypes eClass, GameCore::PlayerTypes eRecipient) const;
    // XP2 declaration 0x29d2450
    GameCore::GreatPersonClassTypes GreatPersonClassTypeForUnitHash(uint32 unitHash) const;
    // XP2 declaration 0x29d24b0
    GameCore::PlayerTypes GetPersonBeenRecruitedBy(GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x29cf480
    virtual void DoTurn();
    // XP2 declaration 0x29cf8f0
    void ClaimPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);
    // XP2 declaration 0x29cf9f0
    void RecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);
    // XP2 declaration 0x29cfe60
    void RejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);
    // XP2 declaration 0x29d0240
    void PatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield);
    // XP2 declaration 0x29d04c0
    bool AwardFreePersonByClass(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonClassTypes eClass);
    // XP2 declaration 0x29d0570
    void AddGuarantee(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonClassTypes eClass, GameCore::EraTypes eEra);
    // XP2 declaration 0x29d3060
    bool CreatePerson(GameCore::PlayerTypes eRecipient, GameCore::GreatPersonIndividualTypes eIndividual, const GameCore::PlotCoord & kLocation);
private:
    // XP2 declaration 0x29ced60
    const GameCore::Game::GreatPeople::TimelineEntry * GetAvailablePerson(GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x29ceba0
    const GameCore::Game::GreatPeople::TimelineEntry * GetAvailablePerson(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x29cf9a0
    GameCore::Game::GreatPeople::TimelineEntry * EditAvailablePerson(GameCore::GreatPersonIndividualTypes eIndividual);
    // XP2 declaration 0x29d0530
    GameCore::Game::GreatPeople::TimelineEntry * EditAvailablePerson(GameCore::GreatPersonClassTypes eClass);
    // XP2 declaration 0x29cf040
    GameCore::GreatPersonClassTypes GetClassOfIndividual(GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x29d2500
    bool IsPersonAnywhereInTimeline(GameCore::GreatPersonIndividualTypes eIndividual) const;
    // XP2 declaration 0x29d2580
    bool IsPersonClaimedAnywhereInTimeline(GameCore::GreatPersonIndividualTypes eIndividual, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29d2620
    int CountPeopleAnywhereInTimeline(GameCore::GreatPersonClassTypes eClassFilter) const;
    // XP2 declaration 0x29d26f0
    int GetMaximumPeopleAllowedInTimeline(GameCore::GreatPersonClassTypes eClass, bool bIgnoreClassMaximums) const;
    // XP2 declaration 0x29d28d0
    void FindNewPeopleCandidates(GameCore::GreatPersonClassTypes eClass, GameCore::EraTypes eEra, bool bIgnoreClassMaximums, GameCore::PlayerTypes eIntendedRecipient, GameCore::Game::GreatPeople::CandidateList & vCandidates) const;
    // XP2 declaration 0x29d2a30
    const GameCore::Game::GreatPeople::TimelineEntry RollNewPerson(GameCore::GreatPersonClassTypes eClass, GameCore::EraTypes eMinimumEra, bool bIgnoreClassMaximums, GameCore::PlayerTypes eIntendedRecipient);
    // XP2 declaration 0x29d2bb0
    int CalculatePersonCost(GameCore::GreatPersonClassTypes eClass, GameCore::EraTypes eEra) const;
    // XP2 declaration 0x29d2d30
    GameCore::EraTypes CalculateNewPersonEra() const;
    // XP2 declaration 0x29cf4e0
    void InitializeTimeline();
    // XP2 declaration 0x29d2e60
    void OnGreatPersonPointsChanged(GameCore::Player::Instance * pPlayer, GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xNewPointsValue, GameCore::FixedPoint xDeltaPointsValue);
    // XP2 declaration 0x29d2fc0
    void OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra);
    // XP2 declaration 0x29d2fe0
    void OnPlayerEraChanged(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra);
    // XP2 declaration 0x29d00f0
    bool RemoveAndReplacePerson(GameCore::Game::GreatPeople::TimelineEntry & kPersonEntry);
    // XP2 declaration 0x29cfb30
    bool GrantPerson(GameCore::Game::GreatPeople::TimelineEntry & kPersonEntry, GameCore::PlayerTypes eRecipient, const GameCore::Game::GreatPeople::NewPersonInitializationParameters kParams);
    // XP2 declaration 0x29cf630
    void CheckGuarantees(GameCore::EraTypes eNewEra, GameCore::PlayerTypes ePlayerFilter);
    // XP2 declaration 0x29cf880
    void CheckLapsedClaims();
    // XP2 declaration 0x29ce8e0
    void SubscribeToSignals();
    // XP2 declaration 0x29ceb50
    void UnsubscribeFromSignals();
    // XP2 declaration 0x29ceaa0
    void InitializeLogging() const;
    // XP2 declaration 0x29d3040
    void LogPersonGrantedToPlayer(const GameCore::Game::GreatPeople::TimelineEntry & kEntry) const;
    // XP2 declaration 0x29d2e40
    void LogPersonAddedToPresentTimeline(const GameCore::Game::GreatPeople::TimelineEntry & kEntry) const;
    // XP2 declaration 0x29d32c0
    void LogEvent(const char * sEvent, const GameCore::Game::GreatPeople::TimelineEntry & kEntry) const;
};

} // namespace GameCore::Game

namespace Serialization {

// XP2 declaration 0x29cdd50
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::GreatPeople::TimelineEntry & kReadFrom);
// XP2 declaration 0x29cded0
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::GreatPeople::GuaranteeEntry & kReadFrom);
// XP2 declaration 0x29cde50
::Serialization::OStream & operator<<(::Serialization::OStream & kSaveTo, const GameCore::Game::GreatPeople::RejectionEntry & kReadFrom);
// XP2 declaration 0x29cddc0
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::GreatPeople::TimelineEntry & kWriteTo);
// XP2 declaration 0x29cdf20
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::GreatPeople::GuaranteeEntry & kWriteTo);
// XP2 declaration 0x29cde90
::Serialization::IStream & operator>>(::Serialization::IStream & kLoadFrom, GameCore::Game::GreatPeople::RejectionEntry & kWriteTo);

} // namespace Serialization

namespace GameCore::Game {

// Linux XP2 RVA 0x29d3b60
inline GreatPeople::NewPersonInitializationParameters::NewPersonInitializationParameters()
    : bDepleteMovement(false), bBypassPresentTimeline(false),
      ePatronageYield(GameCore::YieldTypes::NO_YIELD), iPatronagePercent(0) {}

} // namespace GameCore::Game

namespace GameCore::Game {
inline GreatPeople::TimelineEntry * GreatPeople::EditAvailablePerson(GameCore::GreatPersonIndividualTypes eIndividual) {
    for (TimelineEntry & kTimelineEntry : m_vPresentTimeline.edit()) {
        if (kTimelineEntry.m_eIndividual == eIndividual) return &kTimelineEntry;
    }
    return nullptr;
}
}
namespace GameCore::Game {
inline int GreatPeople::CountPeopleReceivedByPlayer(GameCore::EraTypes eEraFilter,
                                             GameCore::PlayerTypes eRecipient) const {
    int iCount = 0;
    for (const TimelineEntry & kTimelineEntry : m_vPastTimeline.get()) {
        if ((eEraFilter == GameCore::EraTypes::NO_ERA || kTimelineEntry.m_eEra == eEraFilter) &&
            kTimelineEntry.m_eClaimant == eRecipient)
            ++iCount;
    }
    return iCount;
}
}
