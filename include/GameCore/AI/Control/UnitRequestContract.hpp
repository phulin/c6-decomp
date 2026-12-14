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
    virtual ~UnitRequestContract();
    // XP2 declaration 0x2009d10
    virtual void InitializePostLoad();
private:
    void BuildingCreated(GameCore::BuildingTypes building, unsigned cityId);

    void UnitCreated(GameCore::Unit::Instance * unit, unsigned cityId);
    void DistrictCreated(GameCore::DistrictTypes district, unsigned cityId);
public:

    GameCore::AI::Control::Handle Initialize(GameCore::UnitTypes unit, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity, bool keepControl);
    GameCore::AI::Control::Handle Initialize(GameCore::BuildingTypes building, Simulation::PlotCoord location, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity);
    GameCore::AI::Control::Handle Initialize(GameCore::DistrictTypes district, Simulation::PlotCoord location, GameCore::Player::Instance& player, unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity);
    virtual bool Execute(GameCore::AI::CityBuild & controller);
    virtual bool Update(const GameCore::AI::CityBuild & controller);
    virtual bool Validate(const GameCore::AI::CityBuild & controller) const;
    // XP2 declaration 0x200b480
    virtual bool Execute(GameCore::AI::Economic & controller);
    virtual bool Update(const GameCore::AI::Economic & controller);
    // XP2 declaration 0x200b800
    virtual bool Validate(const GameCore::AI::Economic & controller) const;
    // XP2 declaration 0x200b8d0
    virtual bool Execute(GameCore::AI::Religious & controller);
    virtual bool Update(const GameCore::AI::Religious & controller);
    // XP2 declaration 0x200bd50
    virtual bool Validate(const GameCore::AI::Religious & controller) const;
    // XP2 declaration 0x200bf70
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const;
protected:
    // XP2 declaration 0x200c1a0
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x200c260
    virtual void Write(Serialization::OStream & stream) const;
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
