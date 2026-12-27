#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

#include "GameCore/BeliefTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "Types/GUID.hpp"

namespace GameCore::Interfaces {

class ICityReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c630
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::ReligionTypes GetMajorityReligion() const = 0;
    virtual GameCore::BeliefTypes GetActivePantheon() const = 0;
    virtual GameCore::FixedPoint GetPressureFromCity() const = 0;
    virtual GameCore::FixedPoint GetTotalPressureOnCity(GameCore::ReligionTypes) const = 0;
    virtual GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes, const GameCore::Player::ComponentID &) const = 0;
    virtual GameCore::ReligionTypes GetNextReligion() const = 0;
    virtual int GetTurnsToNextReligion() const = 0;
};

} // namespace GameCore::Interfaces
