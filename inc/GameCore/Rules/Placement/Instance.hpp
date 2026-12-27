#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/ObjectPairing/IDArray.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Rules/Placement/Shared/Instance.hpp"
#include "GameCore/UnitTypes.hpp"
#include "uint.hpp"

namespace GameCore::Rules::Placement {

class Instance : public GameCore::Rules::Placement::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bef120
    Instance();
    // XP2 declaration 0x2bef0f0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bef110
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bf10c0
    virtual uint GetID() const;
    // XP2 declaration 0x2bef1a0
    virtual void Initialize();
    // XP2 declaration 0x2bef1b0
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bef330
    virtual void Uninitialize();
    // XP2 declaration 0x2bef360
    virtual uint GetDefaultMapLayer(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2bef3a0
    virtual uint GetDefaultMapLayer(GameCore::UnitTypes eType);
    // XP2 declaration 0x2bef410
    virtual void AwardPostMoveBonuses(GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kWhere);
    // XP2 declaration 0x2bef4b0
    virtual void NotifyBarbarianApproach(GameCore::Unit::Instance * pkInstance, const GameCore::PlotCoord & kWhere);
    // XP2 declaration 0x2bef6d0
    virtual void EmbarkedStateChange(GameCore::Unit::Instance * pkInstance, bool bNewState, bool bWasMove);
    // XP2 declaration 0x2bef9a0
    virtual void ExecuteForcedUnitRebase(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2bef760
    virtual void ExecuteForcedUnitRebase(const GameCore::ObjectPairing::IDArray & kChildArray, const GameCore::PlotCoord kParentLocation);
    // XP2 declaration 0x2bef910
    virtual void ExecuteForcedUnitRebase(const GameCore::Player::ComponentID kID, const GameCore::PlotCoord kParentLocation);
    // XP2 declaration 0x2befea0
    virtual void ExpelFromPlot(const GameCore::PlotCoord kLocation, GameCore::Rules::Placement::ExpelOptions * pkOptions);
    // XP2 declaration 0x2bf0620
    virtual void ExpelFromCity(GameCore::Rules::Placement::ExpelOptions * pkOptions);
    // XP2 declaration 0x2bf0750
    virtual void ExpelFromCity(const GameCore::Player::CityID kCityID, GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2befd40
    virtual void InitializeToDefault(GameCore::Rules::Placement::ExpelOptions * pkOptions, GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2befcd0
    virtual GameCore::Rules::Placement::ExpelOptions::ExpelFailedHandlerFunc GetExpelFailedFunction(GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2befcf0
    virtual void GetExpelFailedFunction(GameCore::Rules::Placement::ExpelOptions * pkOptions);
    // XP2 declaration 0x2befd80
    virtual GameCore::Rules::Placement::ExpelOptions::ExpelTerrioryCheckFunction GetExpelPlayerTerritoryCheckFunction(GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2befdc0
    virtual void GetExpelPlayerTerritoryCheckFunction(GameCore::Rules::Placement::ExpelOptions * pkOptions);
    // XP2 declaration 0x2befe10
    virtual GameCore::Rules::Placement::ExpelOptions::ExpelTerrioryCheckFunction GetExpelCityTerritoryCheckFunction(GameCore::Player::Diplomacy::ExpelReason eReason);
    // XP2 declaration 0x2befe50
    virtual void GetExpelCityTerritoryCheckFunction(GameCore::Rules::Placement::ExpelOptions * pkOptions);
    // XP2 declaration 0x2bef150
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bef160
    virtual void Write(::Serialization::OStream & stream);
};

} // namespace GameCore::Rules::Placement
