#pragma once

#include "c6/diplomacy.hpp"
#include "c6/messages.hpp"

namespace c6::visibility { struct Manager; }

namespace c6::diplomacy {

inline constexpr Id close_command = 0x1baabc8b, restore_command = 0x476d2e1a;
inline constexpr Id statement_result = 0x6ecb4120;
inline constexpr Id initial = 0x7e9d1c4a, positive = 0x7332f7d6;

Id WarTypeHash(Int, std::span<const Id>);
Int GetPlayer1FromID(Id);
Int GetPlayer2FromID(Id);
bool IsValidStatementType(Id);
std::optional<Statement> CreateStatement(Id);
std::optional<Statement> CreateNoticeStatement(const Fields&, std::span<const Id> wars = {});
Int NoticeSender(const Fields&);
Int NoticeRecipient(const Fields&);
Int NoticeOtherPlayer(const Fields&, Int owner);
void ActivateStatement(const Fields&, messages::Manager&, Int local, std::span<const Id> wars = {});
void ActivateNotice(Notice&, const Fields&, const Manager&, messages::Manager&, bool paused);
std::optional<Statement> CreateStatement(Id, Int from, Int to);
std::optional<Action> CreateAction(const ActionFields&, std::span<const Id> wars = {});
std::optional<Action> CreateAction(Id);
std::optional<Action> CreateAction(Id, Int from, Int to);

void ProcessBase(const Statement&, const Session*, Manager&,
                 const std::function<void(Id, const Fields&)>& report);

// Bind this to Manager::meetings for first-contact gameplay. Capital lookup
// returns a plot index or no city. Other statement and action handlers stay
// with the caller, including the result of any other statement type.
struct MeetingEffects {
    const Map& map;
    visibility::Manager& visibility;
    std::map<Int, PlayerDiplomacy*> players;
    std::function<std::optional<Int>(Int)> capital;
    std::function<void(Id, const Fields&)> report{};
    std::function<void(const Statement&)> other_result{};

    void ProcessMeeting(const Statement&, const Session*, Manager&) const;
    void ProcessResult(const Action&) const;
    void ProcessMeetingResult(const Statement&) const;
    void SendResultAction(const Statement&, Manager&) const;
};

} // namespace c6::diplomacy

namespace c6::messages {

struct DiplomacyStatement {
    static constexpr Hash type = 0xa4172391;
    Id from = -1, to = -1;
    diplomacy::Fields fields{};

    DiplomacyStatement();
    DiplomacyStatement(Id, Id, const diplomacy::Fields&);
    explicit DiplomacyStatement(const diplomacy::Statement&);
    void Init(Id, Id, const diplomacy::Fields&);
    void Init(const diplomacy::Statement&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacyStatement> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(diplomacy::Manager&) const;
};

struct DiplomacyAction {
    static constexpr Hash type = 0xa797ad1c;
    Id from = -1, to = -1;
    diplomacy::ActionFields fields{};

    DiplomacyAction();
    DiplomacyAction(Id, Id, const diplomacy::ActionFields&);
    explicit DiplomacyAction(const diplomacy::Action&);
    void Init(Id, Id, const diplomacy::ActionFields&);
    void Init(const diplomacy::Action&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacyAction> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(diplomacy::Manager&, Processor&, TurnEffects&) const;
};

struct DiplomacySession {
    static constexpr Hash type = 0x08a6cf5f;
    Hash id = UINT32_MAX, command = 0x3dc84696;
    Id actor = -1;
    diplomacy::Fields parameters{}, statement{};

    DiplomacySession();
    explicit DiplomacySession(Hash);
    DiplomacySession(Hash, Hash, Id);
    DiplomacySession(Hash, const diplomacy::Statement&);
    void Init(Hash, Hash, Id);
    void Init(Hash, const diplomacy::Statement&);
    static std::string_view GetInstanceName();
    static std::unique_ptr<DiplomacySession> CreateMessage();
    bool GetUnreadiesTurn() const;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(diplomacy::Manager&, Processor&, TurnEffects&) const;
};

// Bind after Initialize. The queue and gameplay owners must outlive dispatch.
// Loopback connects outbound requests to the same queue for local simulation.
void BindDiplomacy(Manager&, diplomacy::Manager&, Processor&, TurnEffects&, bool loopback = true);

} // namespace c6::messages
