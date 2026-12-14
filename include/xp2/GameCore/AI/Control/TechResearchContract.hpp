#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/Contract.hpp"

namespace xp2::GameCore::AI::Control {

class TechResearchContract : public GameCore::AI::Control::Contract {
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
    // XP2 declaration 0x200c7a0
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const;
protected:
    // XP2 declaration 0x200c860
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x200c950
    virtual void Write(Serialization::OStream & stream) const;
public:
    // XP2 declaration 0x200e660
    // XP2 declaration 0x200e6a0
    virtual ~TechResearchContract();
    // XP2 declaration 0x26d1680
    GameCore::TechTypes GetTech() const;
private:
    xp2::Type<"FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>"> m_goalTech;  // 0x170
    xp2::Type<"FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract>"> m_nextTech;  // 0x188
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract>"> m_bestController;  // 0x1a0
};

} // namespace xp2::GameCore::AI::Control
