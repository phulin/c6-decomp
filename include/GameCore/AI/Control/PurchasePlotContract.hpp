#pragma once

#include "XP2/Types.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/CityBuild.hpp"

namespace GameCore::AI::Control {

class PurchasePlotContract : public GameCore::AI::Control::Contract {
public:
    PurchasePlotContract();
    GameCore::AI::Control::Handle Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority);
    bool Execute(GameCore::AI::Economic & controller) override;
    bool Update(const GameCore::AI::Economic & controller) override;
    bool Validate(const GameCore::AI::Economic & controller) const override;
protected:
    void loadArchiveFields(Serialization::IStream&) override;
    void readPayload(std::istream&);
    void Read(Serialization::IStream & stream) override;
    void Write(Serialization::OStream & stream) const override;
public:
    ~PurchasePlotContract() override;
private:
    FAutoVariable<GameCore::PlotCoord, PurchasePlotContract> m_purchasePlot;  // 0x170
};

} // namespace GameCore::AI::Control
