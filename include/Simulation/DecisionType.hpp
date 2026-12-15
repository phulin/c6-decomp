#pragma once

#include <cstdint>

namespace Simulation {

enum class DecisionType : std::uint32_t {
    DiplomacySession = 0xe661da67,
    AcknowledgeEmergency = 0x7dc3b971,
    ChooseArtifactPlayer = 0x6819cf98,
    ChooseBelief = 0x276cf66c,
    ChooseDragnetPriority = 0x652183a2,
    ChooseEscapeRoute = 0x23d49db5,
    ChoosePantheon = 0x9456ed4a,
    ChooseReligion = 0xa6fdd52e,
    ClaimGreatPerson = 0xeb9cfe56,
    CommemorationAvailable = 0x403ba153,
    CongressInSession = 0x3b627e38,
    CongressResults = 0x05c859e1,
    ConsiderCongress = 0x35600c64,
    ConsiderDisloyalCity = 0x291bf084,
    ForeignCityBecameFreeCity = 0x01084acd,
    GiveInfluenceToken = 0x579b28d1,
    GovernorAppointment = 0x77af5297,
    GovernorIdleNotification = 0x22508f03,
    GovernorOpportunity = 0x66b458a0,
    GovernorPromotionNotification = 0xe713cfb6,
    PlayerDefeated = 0x85ace716,
    PromoteUnit = 0x2ba6e111,
    ChooseCityProduction = 0x40fb81ed,
    ChooseCivic = 0xe1d3d3ac,
    ChooseTech = 0x592df4c8,
    CommandUnits = 0xfe4d413d,
    ConsiderRazeCity = 0xdac0133b,
    CityRangeAttack = 0xb9985c59,
    ConsiderGovernmentChange = 0xb6bfb191,
    FillCivicSlot = 0x6331a2b6,
};

} // namespace Simulation
