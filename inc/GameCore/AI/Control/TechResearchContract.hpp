#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class Research; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoVariable.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TechTypes.hpp"

namespace GameCore::AI::Control {

class TechResearchContract : public GameCore::AI::Control::Contract {
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> m_goalTech;
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> m_nextTech;
    FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract> m_bestController;
public:
    // XP2 declaration 0x200c310
    TechResearchContract();
    // XP2 declaration 0x200c460
    GameCore::AI::Control::Handle Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner);
    // XP2 declaration 0x200c4e0
    virtual bool Execute(GameCore::AI::Research & controller);
    // XP2 declaration 0x200c520
    virtual bool Update(const GameCore::AI::Research & controller);
    // XP2 declaration 0x200c740
    virtual bool Validate(const GameCore::AI::Research & controller) const;
    // XP2 declaration 0x26d1680
    GameCore::TechTypes GetTech() const;
    void SetNextTech(GameCore::TechTypes);
    GameCore::TechTypes GetNextTech() const;
    // XP2 declaration 0x200c7a0
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const;
protected:
    // XP2 declaration 0x200c860
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x200c950
    virtual void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::Control
