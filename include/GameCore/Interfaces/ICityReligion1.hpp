#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class ICityReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    ICityReligion1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::ReligionTypes GetMajorityReligion() const = 0;
    virtual GameCore::BeliefTypes GetActivePantheon() const = 0;
    virtual GameCore::FixedPoint GetPressureFromCity() const = 0;
    virtual GameCore::FixedPoint GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const = 0;
    virtual GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const = 0;
    virtual GameCore::ReligionTypes GetNextReligion() const = 0;
    virtual int GetTurnsToNextReligion() const = 0;
};

} // namespace GameCore::Interfaces
