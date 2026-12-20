#pragma once

#include "GameCore/Messages/BaseMessage.hpp"
#include "Simulation/Diplomacy/Fields.hpp"
#include "Simulation/Messages/Types.hpp"

#include <iosfwd>

namespace GameCore::Diplomacy { struct Manager; }
namespace Simulation { class TurnEffects; }
namespace GameCore::Phase { class Processor; }
namespace GameCore::Diplomacy::Statement { struct Instance; }
namespace Simulation::Messages { class Manager; }

namespace GameCore::Messages {

struct DiplomacySession : BaseMessage {
    static constexpr Simulation::Messages::Hash type = 0x08a6cf5f;
    Simulation::Messages::Hash id = UINT32_MAX, command = 0x3dc84696;
    Simulation::Messages::Id actor = -1;
    Simulation::Diplomacy::Fields parameters{}, statement{};

    DiplomacySession();
    explicit DiplomacySession(Simulation::Messages::Hash);
    DiplomacySession(Simulation::Messages::Hash, Simulation::Messages::Hash, Simulation::Messages::Id);
    DiplomacySession(Simulation::Messages::Hash, const GameCore::Diplomacy::Statement::Instance&);
    void Init(Simulation::Messages::Hash, Simulation::Messages::Hash, Simulation::Messages::Id);
    void Init(Simulation::Messages::Hash, const GameCore::Diplomacy::Statement::Instance&);
    static const char* GetInstanceName();
    [[nodiscard]] BaseMessage* CreateMessage() override;
    bool GetUnreadiesTurn() const override;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Diplomacy::Manager&, GameCore::Phase::Processor&, Simulation::TurnEffects&) const;

public:
    ~DiplomacySession() override;
    // XP2 declaration 0x2d22c30
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages

namespace Simulation::Messages {

// Bind after Initialize. The queue and gameplay owners must outlive dispatch.
// Loopback connects outbound requests to the same queue for local simulation.
void BindDiplomacy(Manager&, GameCore::Diplomacy::Manager&, GameCore::Phase::Processor&, TurnEffects&, bool loopback = true);

} // namespace Simulation::Messages
