#pragma once

#include "Simulation/Initialization/Types.hpp"
#include "Simulation/PlotYield/PropertyMap.hpp"
#include "XP2/Types.hpp"

#include <iosfwd>
#include <optional>
#include <string>
#include <string_view>

namespace GameCore::Configuration::Game { struct Instance; }

namespace Simulation::Initialization {

struct SlotValues {
    Id status = 2;
    Hash civilization = 0, leader = 0, level = 0;
    Id team = -1;
    Hash handicap = none, era = 0;
    bool alive = false;
    PlotCoord position = invalid;

    // Unset names differ from empty strings in configuration lookups.
    std::optional<std::string> leader_name{}, civilization_name{}, leader_values{};
    std::string civilization_adjective{};
    Hash leader_pool = 0;
    bool hidden = false, human_required = false;

    std::string description, short_description, display_name, nickname, level_name;
    std::optional<std::string> agenda_name, starting_era_name;
    Hash agenda = 0, color = 0;
    PlotYield::PropertyMap variants{}; // Retain additional keys from the player record.
};

} // namespace Simulation::Initialization

namespace GameCore::Configuration::Player {

struct Instance : Simulation::Initialization::SlotValues {
    Instance();
    Instance(Simulation::Initialization::Id status, Simulation::Initialization::Hash civilization = 0, Simulation::Initialization::Hash leader = 0, Simulation::Initialization::Hash level = 0,
         Simulation::Initialization::Id team = -1, Simulation::Initialization::Hash handicap = Simulation::Initialization::none, Simulation::Initialization::Hash era = 0, bool alive = false,
         Simulation::PlotCoord position = Simulation::Initialization::invalid);
    Instance(const Instance&);
    Instance& operator=(const Instance&);
    static Instance& Initialize(GameCore::Configuration::Game::Instance& parent, Simulation::Initialization::Id id);
    [[nodiscard]] Simulation::Initialization::Id GetID() const noexcept;
    [[nodiscard]] const Simulation::Initialization::SlotValues& GetValues() const noexcept;
    [[nodiscard]] Simulation::Initialization::SlotValues& EditValues() noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetCivilizationTypeID() const noexcept;
    [[nodiscard]] const char* GetCivilizationTypeName(bool unresolved) const noexcept;
    [[nodiscard]] std::string_view GetCivilizationDescription() const noexcept;
    [[nodiscard]] std::string_view GetCivilizationShortDescription() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetCivilizationLevelTypeID() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetLeaderTypeID() const noexcept;
    [[nodiscard]] const char* GetLeaderTypeName(bool unresolved) const noexcept;
    [[nodiscard]] std::string_view GetLeaderName() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetLeaderRandomPoolID() const noexcept;
    [[nodiscard]] std::string_view GetNickName() const noexcept;
    [[nodiscard]] std::string_view GetSlotName() const noexcept;
    [[nodiscard]] std::string_view GetPlayerName(const GameCore::Configuration::Game::Instance&) const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetAgendaTypeID() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetHandicapTypeID() const noexcept;
    [[nodiscard]] Simulation::Initialization::Hash GetStartingEraTypeID() const;
    [[nodiscard]] Simulation::Initialization::Id GetSlotStatus() const noexcept;
    [[nodiscard]] bool IsHumanRequired() const noexcept;
    [[nodiscard]] Simulation::PlotCoord GetStartingPosition() const noexcept;
    void SetHidden(bool) noexcept;
    void SetAlive(bool) noexcept;
    void SetHumanRequired(bool) noexcept;
    void SetColor(Simulation::Initialization::Hash) noexcept;
    void SetStartingPosition(Simulation::PlotCoord) noexcept;
    void SetCivilizationDescription(const char*);
    void SetCivilizationShortDescription(const char*);
    void SetCivilizationAdjective(const char*);
    void SetCivilizationLevelTypeName(const char*);
    void SetAgendaTypeName(const char*);
    void SetLeaderName(const char*);
    bool SetCivilizationDefaults();
    bool SetLeaderDefaults();
    bool SetLeaderDefaults(const GameCore::Configuration::Game::Instance&);

    void SetLeaderTypeName(const char*);
    void SetCivilizationTypeName(const char*);
    void SetSlotStatus(Simulation::Initialization::Id, GameCore::Configuration::Game::Instance* owner);
    void SetHandicapTypeID(Simulation::Initialization::Hash, const GameCore::Configuration::Game::Instance&);
    [[nodiscard]] bool IsHidden() const noexcept;
    void SetTeam(Simulation::Initialization::Id) noexcept;
    [[nodiscard]] std::string_view GetCivilizationAdjective() const;
    [[nodiscard]] Simulation::Initialization::Id GetTeam() const noexcept;
    void SetAsAI() noexcept;
    void SetAsHuman() noexcept;
    [[nodiscard]] bool IsParticipant() const noexcept;
    [[nodiscard]] bool IsPossibleParticipant() const noexcept;
    [[nodiscard]] bool IsAvailable() const noexcept;
    [[nodiscard]] bool IsInUse() const noexcept;
    [[nodiscard]] bool IsObserver() const noexcept;
    [[nodiscard]] bool IsMinor() const noexcept;
    [[nodiscard]] bool IsHuman() const noexcept;
    [[nodiscard]] bool IsMajor() const noexcept;

private:
    Simulation::Initialization::Id id_ = -1;
    GameCore::Configuration::Game::Instance* m_pkParentManager = nullptr;

public:
    // XP2 declaration 0x28eae80
    void UnInitialize();
    const char * GetCivilizationLevelTypeName() const;
    // XP2 declaration 0x28ebf40
    const char * GetAgendaTypeName() const;
    void SetStartingEraTypeName(const char * pszTypeName);
    GameCore::PlayerColorTypes GetColor() const;
    const char * GetStartingEraTypeName(bool bReturnUnresolvedTypes) const;
    // XP2 declaration 0x28ec240
    bool IsAI() const;
    // XP2 declaration 0x28ec250
    bool IsClosed() const;
    // XP2 declaration 0x28ec260
    bool IsLocked() const;
    // XP2 declaration 0x28ec280
    void SetLocked(bool bState);
    // XP2 declaration 0x28ec310
    bool IsAlive() const;
    // XP2 declaration 0x28ec340
    bool IsBarbarian() const;
};

std::istream& operator>>(std::istream&, Instance&);

} // namespace GameCore::Configuration::Player
