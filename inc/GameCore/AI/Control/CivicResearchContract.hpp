#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class CultureAi; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoVariable.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::AI::Control {

class CivicResearchContract : public GameCore::AI::Control::Contract {
    FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> m_goalCivic;
    FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> m_nextCivic;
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
    // XP2 declaration 0x26d16a0
    GameCore::CivicTypes GetCivic() const;
    void SetNextCivic(GameCore::CivicTypes);
    GameCore::CivicTypes GetNextCivic() const;
protected:
    // XP2 declaration 0x200cc90
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x200cd10
    virtual void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::Control
