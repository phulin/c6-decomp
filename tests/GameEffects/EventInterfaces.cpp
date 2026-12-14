#include "GameEffects/EventInterfaces.hpp"

#include <stdexcept>

using namespace Simulation::Modifiers::Events;

int main() {
    auto check = [](Simulation::Modifiers::ObjectTypeId id, const char* bytes) {
        for (unsigned i = 0; i < 16; ++i)
            if (id.bytes[i] != static_cast<unsigned char>(bytes[i]))
                throw std::runtime_error("interface GUID in Linux byte order");
    };
    check(GameEffects::IRandomInterface::GetInterfaceTypeId(), "\xb5\x0e\x88\x98\x16\x33\x78\x4b\xbe\x1b\x6a\x8e\xeb\x48\x39\x64");
    check(GameEffects::IUnitDeathInterface::GetInterfaceTypeId(), "\x24\xca\x36\x8d\xa7\xb5\x34\x41\xaf\xef\x01\xe2\xcd\xd8\x59\xcf");
    check(GameEffects::IAllianceInterface::GetInterfaceTypeId(), "\xbb\x42\x52\x9e\x5d\x89\x30\x43\x94\x49\x31\xe4\xd9\xad\x69\xfe");
    check(GameEffects::IBeliefInterface::GetInterfaceTypeId(), "\x60\xee\x58\xdc\x48\x2b\x7d\x44\xb9\xdf\xe6\x23\xa6\x7c\xa1\x69");
    check(GameEffects::ICityInterface::GetInterfaceTypeId(), "\x84\xb7\x7b\xde\x7f\x1e\x45\x42\x95\xd5\x51\x72\x02\xf0\xcb\x64");
    check(GameEffects::ICombatResultsInterface::GetInterfaceTypeId(), "\x6f\x68\x58\x62\x65\x69\x6d\x48\x86\x55\xb2\x9c\xb7\x90\x63\x26");
    check(GameEffects::IDistrictInterface::GetInterfaceTypeId(), "\x9e\x08\x72\x35\x69\xa2\x1e\x46\xbd\x1b\x80\x3e\xf6\xcd\x04\x4b");
    check(GameEffects::IEmergencyInterface::GetInterfaceTypeId(), "\x4d\x2f\xca\x4b\xe8\xde\x20\x4b\xaa\xd9\xaa\x67\x2c\x19\x6d\xa5");
    check(GameEffects::IGameInterface::GetInterfaceTypeId(), "\xf4\x89\x5f\x8c\xf8\x5c\xed\x4d\xa5\xc4\xdc\xbc\x1c\x2f\x51\x4b");
    check(GameEffects::IGovernorInterface::GetInterfaceTypeId(), "\x36\xd8\x8e\xc5\x0a\x37\x08\x4e\x8a\x5b\x03\x23\xb6\x31\xb4\xb6");
    check(GameEffects::IPlayerInterface::GetInterfaceTypeId(), "\x49\x4c\xca\x3b\x22\xf4\xae\x44\x8a\x10\x85\x7b\x3e\xce\xfd\x3a");
    check(GameEffects::IPlotInterface::GetInterfaceTypeId(), "\x8b\xa8\x53\xb6\x1d\x12\xaf\x43\x89\x17\x2e\xad\xa2\xd3\x9f\x84");
    check(GameEffects::IPlotYieldsInterface::GetInterfaceTypeId(), "\x11\x6a\x63\x0f\x75\xf0\xf6\x48\x8b\x64\x54\xce\x81\x10\x91\x9c");
    check(GameEffects::IProposedCombatInterface::GetInterfaceTypeId(), "\x73\x5f\x0e\x27\x4b\xe9\x0e\x4a\xba\x2e\x9c\x97\x52\x36\x8f\xb9");
    check(GameEffects::IReligionInterface::GetInterfaceTypeId(), "\xc4\x63\xc3\x5f\x94\xe3\xa4\x45\xa4\x3f\xed\x3d\x35\x08\xa2\x98");
    check(GameEffects::ITeamInterface::GetInterfaceTypeId(), "\x46\xbd\x1e\x21\xba\x7d\x44\x4f\x83\xd8\x2c\xe4\xc7\x00\xd5\x69");
    check(GameEffects::ITradeRouteInterface::GetInterfaceTypeId(), "\x2a\x3c\xa8\x80\x7f\x9b\xc8\x4a\xa7\xaa\x80\xe1\xe3\x57\x35\x2a");
    check(GameEffects::IUnitInterface::GetInterfaceTypeId(), "\x54\x73\xdf\xb3\x54\x00\xa5\x4f\x94\x23\x32\x4c\x77\x04\xda\x9f");
}

// XP2 test 0x242fb80 IAllianceInterface::IAllianceInterface

// XP2 test 0x242fbc0 IBeliefInterface::IBeliefInterface

// XP2 test 0x242fc20 ICityInterface::ICityInterface

// XP2 test 0x2424a70 ICombatResultsInterface::ICombatResultsInterface

// XP2 test 0x242fcb0 IDistrictInterface::IDistrictInterface

// XP2 test 0x242fd10 IEmergencyInterface::IEmergencyInterface

// XP2 test 0x2424970 IGameInterface::IGameInterface

// XP2 test 0x242fd80 IGovernorInterface::IGovernorInterface

// XP2 test 0x242fc30 IPlayerInterface::IPlayerInterface

// XP2 test 0x2424980 IPlotInterface::IPlotInterface

// XP2 test 0x242fed0 IPlotYieldsInterface::IPlotYieldsInterface

// XP2 test 0x242ff50 IProposedCombatInterface::IProposedCombatInterface

// XP2 test 0x2424990 IRandomInterface::IRandomInterface

// XP2 test 0x242fbd0 IReligionInterface::IReligionInterface

// XP2 test 0x242fc40 ITeamInterface::ITeamInterface

// XP2 test 0x242fee0 ITradeRouteInterface::ITradeRouteInterface

// XP2 test 0x2424a80 IUnitDeathInterface::IUnitDeathInterface

// XP2 test 0x24300f0 IUnitInterface::IUnitInterface
