#pragma once

#include "GameCore/Messages/BaseMessage.hpp"
#include "Simulation/Diplomacy/Fields.hpp"
#include "Simulation/Messages/Types.hpp"

#include <iosfwd>

namespace GameCore::Diplomacy { struct Manager; }
namespace Simulation { class TurnEffects; }
namespace GameCore::Phase { class Processor; }
namespace Simulation::Diplomacy { struct ActionValue; }

namespace GameCore::Messages {

struct DiplomacyAction : BaseMessage {
    static constexpr Simulation::Messages::Hash type = 0xa797ad1c;
    Simulation::Messages::Id from = -1, to = -1;
    Simulation::Diplomacy::ActionFields fields{};

    DiplomacyAction();
    DiplomacyAction(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::ActionFields&);
    explicit DiplomacyAction(const Simulation::Diplomacy::ActionValue&);
    void Init(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::ActionFields&);
    void Init(const Simulation::Diplomacy::ActionValue&);
    static const char* GetInstanceName();
    [[nodiscard]] BaseMessage* CreateMessage() override;
    bool GetUnreadiesTurn() const override;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Diplomacy::Manager&, GameCore::Phase::Processor&, Simulation::TurnEffects&) const;

public:
    ~DiplomacyAction() override;
    // XP2 declaration 0x2d22440
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages
