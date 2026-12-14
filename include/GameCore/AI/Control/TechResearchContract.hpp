#pragma once

#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/CityBuild.hpp"

namespace GameCore::AI::Control {

class TechResearchContract : public GameCore::AI::Control::Contract {
public:
    TechResearchContract();
    // XP2 declaration 0x200c460
    GameCore::AI::Control::Handle Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner);
    // XP2 declaration 0x200c4e0
    bool Execute(GameCore::AI::Research & controller) override;
    // XP2 declaration 0x200c520
    bool Update(const GameCore::AI::Research & controller) override;
    // XP2 declaration 0x200c740
    bool Validate(const GameCore::AI::Research & controller) const override;
    // XP2 declaration 0x200c7a0
    void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const override;
protected:
    // XP2 declaration 0x200c860
    void Read(Serialization::IStream & stream) override;
    // XP2 declaration 0x200c950
    void Write(Serialization::OStream & stream) const override;
public:
    ~TechResearchContract() override;
    GameCore::TechTypes GetTech() const;
private:
    ::FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> m_goalTech;  // 0x170
    ::FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> m_nextTech;  // 0x188
    ::FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract> m_bestController;  // 0x1a0
};

} // namespace GameCore::AI::Control
