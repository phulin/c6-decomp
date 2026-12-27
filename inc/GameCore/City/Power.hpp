#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/City/FreePowerSource.hpp"
#include "GameCore/City/FreePowerSourceList.hpp"
#include "GameCore/City/GeneratedPowerSource.hpp"
#include "GameCore/City/GeneratedPowerSourceList.hpp"
#include "GameCore/City/RequiredPowerSource.hpp"
#include "GameCore/City/RequiredPowerSourceList.hpp"
#include "GameCore/City/TemporaryPowerSource.hpp"
#include "GameCore/City/TemporaryPowerSourceList.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/FreePowerSourceTypes.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/ResourceTypes.hpp"

namespace GameCore::City { class Power; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Power &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Power &);
}

namespace GameCore::City {

class Power {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Power &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Power &);
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    GameCore::FixedPoint m_xFreePower;
    GameCore::City::FreePowerSourceList m_vFreePowerSources;
    GameCore::FixedPoint m_xTemporaryPower;
    GameCore::City::TemporaryPowerSourceList m_vTemporaryPowerSources;
    GameCore::FixedPoint m_xRequiredPowerTotal;
    GameCore::FixedPoint m_xRequiredPowerFromModifiers;
    GameCore::City::RequiredPowerSourceList m_vRequiredPowerSources;
    GameCore::City::GeneratedPowerSourceList m_vGeneratedPowerSources;
    bool m_bEverGeneratedPower;
    int m_iTurnLastNotifiedNeedPower;
    int m_iModifiedFreePower;
public:
    // XP2 declaration 0x28be590
    Power();
    // XP2 declaration 0x28be660
    ~Power() = default;
    // XP2 declaration 0x28be6a0
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x28be540
    void InitializeLists();
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28c0130
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x28be6e0
    void DoTurnActivate();
    // XP2 declaration 0x28bea80
    void CheckNotifications();
    // XP2 declaration 0x28bec90
    GameCore::FixedPoint GetFreePower() const;
    // XP2 declaration 0x28bed00
    GameCore::FixedPoint GetFreePowerAtPlot(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x271d3a0
    const GameCore::City::FreePowerSourceList & GetFreePowerSources() const;
    // XP2 declaration 0x28bee50
    void ChangeFreePower(GameCore::FixedPoint xFreePower, GameCore::FreePowerSourceTypes eSource, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x28c0140
    int GetModifiedFreePower() const;
    // XP2 declaration 0x28bf090
    void ChangeModifiedFreePower(int iChange);
    // XP2 declaration 0x21d6920
    GameCore::FixedPoint GetTemporaryPower() const;
    // XP2 declaration 0x271d440
    const GameCore::City::TemporaryPowerSourceList & GetTemporaryPowerSources() const;
    // XP2 declaration 0x28bf0a0
    void ChangeTemporaryPower(GameCore::FixedPoint xTemporaryPower, GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed, GameCore::Player::CityID kFromCity, GameCore::PlotCoord kFromLocation);
    // XP2 declaration 0x28bf570
    void ResetTemporaryPower();
    // XP2 declaration 0x28bec70
    GameCore::FixedPoint GetRequiredPower() const;
    // XP2 declaration 0x271d4e0
    const GameCore::City::RequiredPowerSourceList & GetRequiredPowerSources() const;
    // XP2 declaration 0x28bf620
    void ChangeRequiredPowerFromModifiers(GameCore::FixedPoint xRequiredPower);
    // XP2 declaration 0x21d5390
    GameCore::FixedPoint GetMissingPower() const;
    // XP2 declaration 0x271d570
    const GameCore::City::GeneratedPowerSourceList & GetGeneratedPowerSources() const;
    // XP2 declaration 0x28bec20
    bool IsFullyPowered() const;
    // XP2 declaration 0x28bf6a0
    bool IsFullyPoweredByActiveProject() const;
    // XP2 declaration 0x28bf750
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x28be6f0
    void RecalculatePower();
    // XP2 declaration 0x28bf870
    void ResetRequiredPower();
    // XP2 declaration 0x28bf890
    void ChangeRequiredPower(GameCore::FixedPoint xRequiredPower, GameCore::BuildingTypes eBuilding, GameCore::ProjectTypes eProject);
    // XP2 declaration 0x28bf380
    void ChangeGeneratedPower(GameCore::FixedPoint xGeneratedPower, GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed, GameCore::Player::CityID kToCity, GameCore::PlotCoord kFromLocation);
};

} // namespace GameCore::City
