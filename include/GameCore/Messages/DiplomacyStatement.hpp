#pragma once

#include "GameCore/Messages/BaseMessage.hpp"
#include "Simulation/Diplomacy/Fields.hpp"
#include "Simulation/Messages/Types.hpp"

#include <iosfwd>

namespace GameCore::Diplomacy { struct Manager; }
namespace GameCore::Diplomacy::Statement { struct Instance; }

namespace GameCore::Messages {

struct DiplomacyStatement : BaseMessage {
    static constexpr Simulation::Messages::Hash type = 0xa4172391;
    Simulation::Messages::Id from = -1, to = -1;
    Simulation::Diplomacy::Fields fields{};

    DiplomacyStatement();
    DiplomacyStatement(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::Fields&);
    explicit DiplomacyStatement(const GameCore::Diplomacy::Statement::Instance&);
    void Init(Simulation::Messages::Id, Simulation::Messages::Id, const Simulation::Diplomacy::Fields&);
    void Init(const GameCore::Diplomacy::Statement::Instance&);
    static const char* GetInstanceName();
    [[nodiscard]] BaseMessage* CreateMessage() override;
    bool GetUnreadiesTurn() const override;
    void PutInBufferBody(std::ostream&) const;
    void SetFromBufferBody(std::istream&);
    void Execute(GameCore::Diplomacy::Manager&) const;

public:
    ~DiplomacyStatement() override;
    // XP2 declaration 0x2d22fb0
    void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
};

} // namespace GameCore::Messages
