#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class GreatPeople : public GameCore::Game::Component::IInstance {
public:
    class GuaranteeEntry;
    class RejectionEntry;
    class TimelineEntry;
    // XP2 declaration 0x29ce810
    // XP2 declaration 0x29ce8a0
    virtual ~GreatPeople();
private:
    // XP2 declaration 0x29ceaa0
    void InitializeLogging() const;
public:
    // XP2 declaration 0x29d0d70
    void GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const;
    // XP2 declaration 0x29d0e10
    void GetActionNameText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d0fb0
    void GetActionUsageText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d1c90
    void GetActionEffectText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText, bool bIncludePastGreatWorks) const;
    // XP2 declaration 0x29d20e0
    void GetPassiveNameText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const;
    // XP2 declaration 0x29d2240
    void GetPassiveEffectText(GameCore::GreatPersonIndividualTypes eIndividual, String::Basic & sText) const;
private:
    // XP2 declaration 0x29d2e40
    // DWARF: void LogPersonAddedToPresentTimeline(const GameCore::Game::GreatPeople::TimelineEntry & kEntry) const;
    void LogPersonAddedToPresentTimeline(const xp2::Type<"GameCore::Game::GreatPeople::TimelineEntry"> & kEntry) const;
    // XP2 declaration 0x29d3040
    // DWARF: void LogPersonGrantedToPlayer(const GameCore::Game::GreatPeople::TimelineEntry & kEntry) const;
    void LogPersonGrantedToPlayer(const xp2::Type<"GameCore::Game::GreatPeople::TimelineEntry"> & kEntry) const;
    // XP2 declaration 0x29d32c0
    // DWARF: void LogEvent(const char * sEvent, const GameCore::Game::GreatPeople::TimelineEntry & kEntry) const;
    void LogEvent(const char * sEvent, const xp2::Type<"GameCore::Game::GreatPeople::TimelineEntry"> & kEntry) const;
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const int"> GAME_GREATPEOPLE_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::GreatPeople>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<bool, GameCore::Game::GreatPeople>"> m_bTimelineInitialized;  // 0xb0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>, GameCore::Game::GreatPeople>"> m_vPastTimeline;  // 0xc8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::TimelineEntry, eastl::allocator>, GameCore::Game::GreatPeople>"> m_vPresentTimeline;  // 0xf8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::RejectionEntry, eastl::allocator>, GameCore::Game::GreatPeople>"> m_vRejectionList;  // 0x128
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Game::GreatPeople::GuaranteeEntry, eastl::allocator>, GameCore::Game::GreatPeople>"> m_vGuaranteeList;  // 0x158
    xp2::Type<"GameCore::Message::Handle"> m_onGreatPersonPointsChanged;  // 0x188
    xp2::Type<"GameCore::Message::Handle"> m_onGameEraChanged;  // 0x198
    xp2::Type<"GameCore::Message::Handle"> m_onPlayerChangeEra;  // 0x1a8
};

class GreatPeople::GuaranteeEntry {
public:
    // XP2 declaration 0x29ce4d0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::GreatPersonClassTypes m_eClass;  // 0x0
    GameCore::PlayerTypes m_ePlayer;  // 0x4
    GameCore::EraTypes m_eEra;  // 0x8
};

class GreatPeople::RejectionEntry {
public:
    // XP2 declaration 0x29ce450
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // 0x0
    GameCore::PlayerTypes m_eRejectingPlayer;  // 0x4
};

class GreatPeople::TimelineEntry {
public:
    // XP2 declaration 0x29ce2d0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x29ce340
    String::Basic toLogString() const;
private:
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // 0x0
    GameCore::GreatPersonClassTypes m_eClass;  // 0x4
    GameCore::EraTypes m_eEra;  // 0x8
    int m_iCost;  // 0xc
    GameCore::PlayerTypes m_eClaimant;  // 0x10
    int m_iTurnGranted;  // 0x14
};

} // namespace xp2::GameCore::Game
