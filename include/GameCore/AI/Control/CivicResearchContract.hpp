#pragma once

#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/CityBuild.hpp"

namespace GameCore::AI::Control {

class CivicResearchContract : public GameCore::AI::Control::Contract {
public:
    CivicResearchContract();
    // XP2 declaration 0x200cac0
    GameCore::AI::Control::Handle Initialize(GameCore::CivicTypes goalCivic, int priority, int presentValue, GameCore::PlayerTypes owner);
    // XP2 declaration 0x200cb50
    bool Execute(GameCore::AI::CultureAi & controller) override;
    // XP2 declaration 0x200cb90
    bool Update(const GameCore::AI::CultureAi & controller) override;
    // XP2 declaration 0x200cc30
    bool Validate(const GameCore::AI::CultureAi & controller) const override;
protected:
    // XP2 declaration 0x200cc90
    void Read(Serialization::IStream & stream) override;
    // XP2 declaration 0x200cd10
    void Write(Serialization::OStream & stream) const override;
public:
    ~CivicResearchContract() override;
    GameCore::CivicTypes GetCivic() const;
private:
    ::FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> m_goalCivic;  // 0x170
    ::FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> m_nextCivic;  // 0x188
};

} // namespace GameCore::AI::Control
