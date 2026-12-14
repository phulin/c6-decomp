#pragma once

#include "FAutoVariable.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/CityBuild.hpp"

namespace GameCore::AI::Control {

class UnitRequestContract : public GameCore::AI::Control::Contract {
public:
    GameCore::UnitTypes GetUnit() const;
    GameCore::BuildingTypes GetBuilding() const;
    GameCore::DistrictTypes GetDistrict() const;
private:
    friend class Factory;
    UnitRequestContract();
public:
    ~UnitRequestContract() override;
    // XP2 declaration 0x2009d10
    void InitializePostLoad() override;
private:
    void BuildingCreated(GameCore::BuildingTypes building, unsigned cityId);

    void UnitCreated(GameCore::Unit::Instance * unit, unsigned cityId);
    void DistrictCreated(GameCore::DistrictTypes district, unsigned cityId);
public:

    GameCore::AI::Control::Handle Initialize(GameCore::UnitTypes unit, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity, bool keepControl);
    GameCore::AI::Control::Handle Initialize(GameCore::BuildingTypes building, Simulation::PlotCoord location, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity);
    GameCore::AI::Control::Handle Initialize(GameCore::DistrictTypes district, Simulation::PlotCoord location, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity);
    bool Execute(GameCore::AI::CityBuild & controller) override;
    bool Update(const GameCore::AI::CityBuild & controller) override;
    bool Validate(const GameCore::AI::CityBuild & controller) const override;
    // XP2 declaration 0x200b480
    bool Execute(GameCore::AI::Economic & controller) override;
    bool Update(const GameCore::AI::Economic & controller) override;
    // XP2 declaration 0x200b800
    bool Validate(const GameCore::AI::Economic & controller) const override;
    // XP2 declaration 0x200b8d0
    bool Execute(GameCore::AI::Religious & controller) override;
    bool Update(const GameCore::AI::Religious & controller) override;
    // XP2 declaration 0x200bd50
    bool Validate(const GameCore::AI::Religious & controller) const override;
    // XP2 declaration 0x200bf70
    void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const override;
protected:
    // XP2 declaration 0x200c1a0
    void Read(Serialization::IStream & stream) override;
    // XP2 declaration 0x200c260
    void Write(Serialization::OStream & stream) const override;
private:
    FAutoVariable<UnitTypes, UnitRequestContract> m_desiredUnit;
    FAutoVariable<BuildingTypes, UnitRequestContract> m_desiredBuilding;
    FAutoVariable<DistrictTypes, UnitRequestContract> m_desiredDistrict;
    FAutoVariable<PlotCoord, UnitRequestContract> m_desiredLocation;
    FAutoVariable<unsigned, UnitRequestContract> m_requiredCity;
    FAutoVariable<bool, UnitRequestContract> m_keepControl;
    Message::Handle m_unitCreatedHandle, m_buildingCreatedHandle, m_districtCreatedHandle;
};

} // namespace GameCore::AI::Control
