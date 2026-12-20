#pragma once

#include "Simulation/Diplomacy/ActionValue.hpp"

#include <map>
#include <memory>
#include <optional>
#include <span>

namespace Localization { class String; }
namespace GameCore::Diplomacy { struct Manager; }
namespace GameCore::Diplomacy::Session { struct Instance; }

namespace GameCore::Diplomacy::Statement {

struct Instance {
    Simulation::Diplomacy::Int from, to;
    Simulation::Diplomacy::Id type;
    Simulation::Diplomacy::Id session = Simulation::Diplomacy::MakeID(from, to);
    Simulation::Diplomacy::Int initiator = -1;
    Simulation::Diplomacy::Id response = 0;
    Simulation::Diplomacy::Int ai_state = -1;
    Simulation::Diplomacy::Id reason = UINT32_MAX;
    Simulation::Diplomacy::Id subtype = 0xb6fa1284;
    Simulation::PlotCoord hospitality_city{-9999, -9999};
    Simulation::Diplomacy::Id from_mood = UINT32_MAX, to_mood = UINT32_MAX;

    Simulation::Diplomacy::DealFields terms{};
    Simulation::Diplomacy::Id deal_action = 0, responding_to = 0;
    // Destroy the primary before the counter action, as ProposeAction does.
    std::optional<Simulation::Diplomacy::ActionValue> second_action{}, proposed_action{};

    Simulation::Diplomacy::Id ai_auxiliary = UINT32_MAX; // Third word is absent from the variant map.

    // A direct FirstMeeting factory can produce a Greeting key. The class
    // survives in memory, then the receiving factory selects by key again.
    bool meeting_instance = false;

    // XP2 declaration 0x2918110
    // XP2 declaration 0x2918120
    virtual ~Instance();
    virtual bool GetNotificationText(Localization::String&, Localization::String&) const = 0;
    Instance(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, Simulation::Diplomacy::Id kind);
    Instance(Simulation::Diplomacy::Int sender, Simulation::Diplomacy::Int recipient, Simulation::Diplomacy::Id kind,
             Simulation::Diplomacy::Id id, Simulation::Diplomacy::Int actor = -1);
    Instance(const Instance&) = default;
    Instance(Instance&&) noexcept = default;
    Instance& operator=(const Instance&) = default;
    Instance& operator=(Instance&&) noexcept = default;

    virtual void ReadFields(const Simulation::Diplomacy::Fields& fields, std::span<const Simulation::Diplomacy::Id>);

    Instance();
    explicit Instance(Simulation::Diplomacy::Id type);
    Simulation::Diplomacy::Id GetType() const;
    Simulation::Diplomacy::Id GetSubType() const;
    Simulation::Diplomacy::Int GetFromPlayer() const;
    Simulation::Diplomacy::Int GetToPlayer() const;
    Simulation::Diplomacy::Id GetSessionID() const;
    void SetSessionID(Simulation::Diplomacy::Id);
    void ProcessResultAction() const;
    void SendNotification(const GameCore::Diplomacy::Session::Instance*, bool delivered, GameCore::Diplomacy::Manager&) const;
    void SetAiInformation(const Simulation::Diplomacy::AiStateInformation&);
    Simulation::Diplomacy::AiStateInformation GetAiInformation() const;
    Simulation::Diplomacy::Id GetResponseType() const;
    void SetResponseType(Simulation::Diplomacy::Id);
    void SetSubType(Simulation::Diplomacy::Id);
    void SetFromPlayer(Simulation::Diplomacy::Int);
    void SetToPlayer(Simulation::Diplomacy::Int);
    Simulation::Diplomacy::Int GetInitiator() const;
    void SetInitiator(Simulation::Diplomacy::Int);
    Simulation::Diplomacy::Int GetOtherPlayer(Simulation::Diplomacy::Int) const;
    Simulation::Diplomacy::Id GetInitiatorType(const GameCore::Diplomacy::Manager&) const;
    void DealToVariants(Simulation::Diplomacy::Fields&, const GameCore::Diplomacy::Session::Instance* = nullptr) const;
    void DealFromVariants(const Simulation::Diplomacy::Fields&);
    void ToVariants(Simulation::Diplomacy::Fields&, const GameCore::Diplomacy::Session::Instance* = nullptr) const;
    void FromVariants(const Simulation::Diplomacy::Fields&);
    void MeetingToVariants(Simulation::Diplomacy::Fields&, const GameCore::Diplomacy::Session::Instance* = nullptr) const;
    void MeetingFromVariants(const Simulation::Diplomacy::Fields&);
    std::unique_ptr<Instance> MakeResponse(Simulation::Diplomacy::Id reply) const;
    std::unique_ptr<Instance> MakeResponse(Simulation::Diplomacy::Id reply, Simulation::Diplomacy::Id sub) const;
    std::unique_ptr<Instance> MakeResponse(Simulation::Diplomacy::Id reply, Simulation::Diplomacy::Id sub, std::unique_ptr<Instance> target) const;
    std::unique_ptr<Instance> MeetingResponse(Simulation::Diplomacy::Id reply, Simulation::Diplomacy::Id sub, std::unique_ptr<Instance> target) const;
    // XP2 declaration 0x29187a0
    // DWARF: virtual bool GetDefaultNotificationText(const char * szKey, Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetDefaultNotificationText(const char * szKey, Localization::String & kMessage, Localization::String & kSummary) const;
    // XP2 declaration 0x2918960
    // DWARF: virtual bool GetDefaultNotificationText(const char * szKey, const char * szSuffix, Localization::String & kMessage, Localization::String & kSummary) const;
    bool GetDefaultNotificationText(const char * szKey, const char * szSuffix, Localization::String & kMessage, Localization::String & kSummary) const;
};

} // namespace GameCore::Diplomacy::Statement

namespace Simulation::Diplomacy {

using StatementFactory = std::unique_ptr<GameCore::Diplomacy::Statement::Instance> (*)(Id);
using StatementRegistry = std::map<Id, StatementFactory>;

} // namespace Simulation::Diplomacy
