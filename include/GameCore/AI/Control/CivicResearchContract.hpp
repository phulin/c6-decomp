#pragma once

#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/CityBuild.hpp"

namespace GameCore::AI::Control {

class CivicResearchContract : public GameCore::AI::Control::Contract {
public:
    CivicResearchContract();
    GameCore::AI::Control::Handle Initialize(GameCore::CivicTypes goalCivic, int priority, int presentValue, GameCore::PlayerTypes owner);
    bool Execute(GameCore::AI::CultureAi & controller) override;
    bool Update(const GameCore::AI::CultureAi & controller) override;
    bool Validate(const GameCore::AI::CultureAi & controller) const override;
protected:
    void loadArchiveFields(Serialization::IStream&) override;
    void readPayload(std::istream&);
    void Read(Serialization::IStream & stream) override;
    void Write(Serialization::OStream & stream) const override;
public:
    ~CivicResearchContract() override;
    GameCore::CivicTypes GetCivic() const;
private:
    ::FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> m_goalCivic;  // 0x170
    ::FAutoVariable<GameCore::CivicTypes, GameCore::AI::Control::CivicResearchContract> m_nextCivic;  // 0x188
};

} // namespace GameCore::AI::Control
