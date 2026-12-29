#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class CityBuild; }
namespace GameCore::AI::Control { class Factory; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class Economic; }
namespace GameCore::AI { class Religious; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class Research; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI::Control {

class TechResearchContract : public GameCore::AI::Control::Contract {
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> m_goalTech;
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Control::TechResearchContract> m_nextTech;
    FAutoVariable<unsigned int, GameCore::AI::Control::TechResearchContract> m_bestController;
public:
    // XP2 declaration 0x200c310
    TechResearchContract();
    // XP2 declaration 0x200c460
    GameCore::AI::Control::Handle Initialize(GameCore::TechTypes goalTech, int priority, int presentValue, GameCore::PlayerTypes owner);
    // XP2 declaration 0x200c4e0
    virtual bool Execute(GameCore::AI::Research & controller);
    // XP2 declaration 0x200c520
    virtual bool Update(const GameCore::AI::Research & controller);
    // XP2 declaration 0x200c740
    virtual bool Validate(const GameCore::AI::Research & controller) const;
    // XP2 declaration 0x26d1680
    GameCore::TechTypes GetTech() const;
    void SetNextTech(GameCore::TechTypes);
    GameCore::TechTypes GetNextTech() const;
    // XP2 declaration 0x200c7a0
    virtual void LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const;
protected:
    // XP2 declaration 0x200c860
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x200c950
    virtual void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class CultureAi; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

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

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class Economic; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI::Control {

class PurchasePlotContract : public GameCore::AI::Control::Contract {
    FAutoVariable<GameCore::PlotCoord, GameCore::AI::Control::PurchasePlotContract> m_purchasePlot;
public:
    // XP2 declaration 0x200cd80
    PurchasePlotContract();
    // XP2 declaration 0x200ce00
    GameCore::AI::Control::Handle Initialize(const GameCore::PlotCoord & location, GameCore::PlayerTypes player, GameCore::IDType owner, int priority);
    // XP2 declaration 0x200ce50
    virtual bool Execute(GameCore::AI::Economic & controller);
    // XP2 declaration 0x200ce70
    virtual bool Update(const GameCore::AI::Economic & controller);
    // XP2 declaration 0x200cea0
    virtual bool Validate(const GameCore::AI::Economic & controller) const;
protected:
    // XP2 declaration 0x200cec0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x200cf00
    virtual void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { class Diplomatic; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI::Control {

class DiplomaticActionContract : public GameCore::AI::Control::Contract {
    FAutoVariable<GameCore::PlayerTypes, GameCore::AI::Control::DiplomaticActionContract> m_enemy;
    FAutoVariable<GameCore::AI::DiplomaticActions, GameCore::AI::Control::DiplomaticActionContract> m_action;
public:
    // XP2 declaration 0x200cf40
    DiplomaticActionContract();
    // XP2 declaration 0x200d030
    GameCore::AI::Control::Handle Initialize(GameCore::PlayerTypes player, GameCore::PlayerTypes enemy, GameCore::AI::DiplomaticActions action, GameCore::IDType owner, int priority);
    // XP2 declaration 0x200d0a0
    virtual bool Execute(GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200d0f0
    virtual bool Update(const GameCore::AI::Diplomatic & controller);
    // XP2 declaration 0x200d250
    virtual bool Validate(const GameCore::AI::Diplomatic & controller) const;
protected:
    // XP2 declaration 0x200d2a0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x200d330
    virtual void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::Control

inline GameCore::UnitTypes GameCore::AI::Control::UnitRequestContract::GetUnit() const { return m_desiredUnit.get(); }
inline GameCore::BuildingTypes GameCore::AI::Control::UnitRequestContract::GetBuilding() const { return m_desiredBuilding.get(); }
inline GameCore::DistrictTypes GameCore::AI::Control::UnitRequestContract::GetDistrict() const { return m_desiredDistrict.get(); }

inline GameCore::TechTypes GameCore::AI::Control::TechResearchContract::GetTech() const { return m_goalTech.get(); }

inline GameCore::CivicTypes GameCore::AI::Control::CivicResearchContract::GetCivic() const { return m_goalCivic.get(); }
