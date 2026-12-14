#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/Control/Contract.hpp"

namespace xp2::GameCore::AI::Control {

class UnitRequestContract : public GameCore::AI::Control::Contract {
public:
    // XP2 declaration 0x1fe4c10
    GameCore::UnitTypes GetUnit() const;
    // XP2 declaration 0x1fe4c40
    GameCore::BuildingTypes GetBuilding() const;
    // XP2 declaration 0x1fe4c60
    GameCore::DistrictTypes GetDistrict() const;
private:
    // XP2 declaration 0x2009890
    UnitRequestContract();
public:
    // XP2 declaration 0x2009b70
    // XP2 declaration 0x2009cf0
    virtual ~UnitRequestContract();
    // XP2 declaration 0x2009d10
    virtual void InitializePostLoad();
private:
    // XP2 declaration 0x2009f70
    void BuildingCreated(GameCore::BuildingTypes building, GameCore::IDType cityId);
    // XP2 declaration 0x2009fb0
    void UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType cityId);
    // XP2 declaration 0x200a0a0
    void DistrictCreated(GameCore::DistrictTypes district, GameCore::IDType cityId);
public:
    // XP2 declaration 0x200a0e0
    GameCore::AI::Control::Handle Initialize(GameCore::UnitTypes unit, GameCore::PlayerTypes player, GameCore::IDType owner, GameCore::AI::Control::ControlPriority priority, int presentValue, GameCore::IDType requiredCity, bool keepControl);
    // XP2 declaration 0x200a210
    GameCore::AI::Control::Handle Initialize(GameCore::BuildingTypes building, GameCore::PlotCoord location, GameCore::PlayerTypes player, GameCore::IDType owner, GameCore::AI::Control::ControlPriority priority, int presentValue, GameCore::IDType requiredCity);
    // XP2 declaration 0x200a2e0
    GameCore::AI::Control::Handle Initialize(GameCore::DistrictTypes district, GameCore::PlotCoord location, GameCore::PlayerTypes player, GameCore::IDType owner, GameCore::AI::Control::ControlPriority priority, int presentValue, GameCore::IDType requiredCity);
    // XP2 declaration 0x200a3b0
    virtual bool Execute(GameCore::AI::CityBuild & controller);
    // XP2 declaration 0x200aa00
    virtual bool Update(const GameCore::AI::CityBuild & controller);
    // XP2 declaration 0x200ad20
    virtual bool Validate(const GameCore::AI::CityBuild & controller) const;
    // XP2 declaration 0x200b480
    virtual bool Execute(GameCore::AI::Economic & controller);
    // XP2 declaration 0x200b7f0
    virtual bool Update(const GameCore::AI::Economic & controller);
    // XP2 declaration 0x200b800
    virtual bool Validate(const GameCore::AI::Economic & controller) const;
    // XP2 declaration 0x200b8d0
    virtual bool Execute(GameCore::AI::Religious & controller);
    // XP2 declaration 0x200bd40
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
    xp2::Type<"FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract>"> m_desiredUnit;  // 0x170
    xp2::Type<"FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract>"> m_desiredBuilding;  // 0x188
    xp2::Type<"FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract>"> m_desiredDistrict;  // 0x1a0
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract>"> m_desiredLocation;  // 0x1b8
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract>"> m_requiredCity;  // 0x1d0
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract>"> m_keepControl;  // 0x1e8
    xp2::Type<"GameCore::Message::Handle"> m_unitCreatedHandle;  // 0x200
    xp2::Type<"GameCore::Message::Handle"> m_buildingCreatedHandle;  // 0x210
    xp2::Type<"GameCore::Message::Handle"> m_districtCreatedHandle;  // 0x220
};

} // namespace xp2::GameCore::AI::Control
