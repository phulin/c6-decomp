#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/Contract.hpp"

namespace xp2::GameCore::AI::Control {

class CivicResearchContract : public GameCore::AI::Control::Contract {
public:
    // XP2 declaration 0x200c9d0
    CivicResearchContract();
    // XP2 declaration 0x200cac0
    GameCore::AI::Control::Handle Initialize(GameCore::CivicTypes goalCivic, int priority, int presentValue, GameCore::PlayerTypes owner);
    // XP2 declaration 0x200cb50
    virtual bool Execute(GameCore::AI::CultureAi & controller);
    // XP2 declaration 0x200cb90
    virtual bool Update(const GameCore::AI::CultureAi & controller);
    // XP2 declaration 0x200cc30
    virtual bool Validate(const GameCore::AI::CultureAi & controller) const;
protected:
    // XP2 declaration 0x200cc90
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x200cd10
    virtual void Write(Serialization::OStream & stream) const;
public:
    // XP2 declaration 0x200e760
    // XP2 declaration 0x200e7a0
    virtual ~CivicResearchContract();
    // XP2 declaration 0x26d16a0
    GameCore::CivicTypes GetCivic() const;
private:
    xp2::Type<"FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>"> m_goalCivic;  // 0x170
    xp2::Type<"FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract>"> m_nextCivic;  // 0x188
};

} // namespace xp2::GameCore::AI::Control
