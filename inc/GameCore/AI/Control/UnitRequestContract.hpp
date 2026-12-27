#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class CityBuild; }
namespace GameCore::AI::Control { class Factory; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class Economic; }
namespace GameCore::AI { class Religious; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoVariable.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::AI::Control {

class UnitRequestContract : public GameCore::AI::Control::Contract {
    friend class Factory;
    FAutoVariable<GameCore::UnitTypes, GameCore::AI::Control::UnitRequestContract> m_desiredUnit;
    FAutoVariable<GameCore::BuildingTypes, GameCore::AI::Control::UnitRequestContract> m_desiredBuilding;
    FAutoVariable<GameCore::DistrictTypes, GameCore::AI::Control::UnitRequestContract> m_desiredDistrict;
    FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::UnitRequestContract> m_desiredLocation;
    FAutoVariable<unsigned int, GameCore::AI::Control::UnitRequestContract> m_requiredCity;
    FAutoVariable<bool, GameCore::AI::Control::UnitRequestContract> m_keepControl;
    GameCore::Message::Handle m_unitCreatedHandle;
    GameCore::Message::Handle m_buildingCreatedHandle;
    GameCore::Message::Handle m_districtCreatedHandle;
public:
    // XP2 declaration 0x2009b70
    // XP2 declaration 0x2009cf0
    virtual ~UnitRequestContract();
    // XP2 declaration 0x2009d10
    virtual void InitializePostLoad();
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
    // XP2 declaration 0x1fe4c10
    GameCore::UnitTypes GetUnit() const;
    // XP2 declaration 0x1fe4c40
    GameCore::BuildingTypes GetBuilding() const;
    // XP2 declaration 0x1fe4c60
    GameCore::DistrictTypes GetDistrict() const;
protected:
    // XP2 declaration 0x200c1a0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x200c260
    virtual void Write(::Serialization::OStream & stream) const;
private:
    // XP2 declaration 0x2009fb0
    void UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType cityId);
    // XP2 declaration 0x2009f70
    void BuildingCreated(GameCore::BuildingTypes building, GameCore::IDType cityId);
    // XP2 declaration 0x200a0a0
    void DistrictCreated(GameCore::DistrictTypes district, GameCore::IDType cityId);
    // XP2 declaration 0x2009890
    UnitRequestContract();
};

} // namespace GameCore::AI::Control
