#pragma once

#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/CityBuild.hpp"

namespace GameCore::AI::Control {

class TechResearchContract : public GameCore::AI::Control::Contract {
public:
    TechResearchContract();
    GameCore::AI::Control::Handle Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner);
    bool Execute(GameCore::AI::Research & controller) override;
    bool Update(const GameCore::AI::Research & controller) override;
    bool Validate(const GameCore::AI::Research & controller) const override;
    // XP2 declaration 0x200c7a0
    void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const override;
protected:
    void loadArchiveFields(Serialization::IStream&) override;
    void readPayload(std::istream&);
    void Read(Serialization::IStream & stream) override;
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
