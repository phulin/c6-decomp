#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IDistrictInterface.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IRandomInterface.hpp"
#include "GameEffects/IReligionInterface.hpp"
#include "GameEffects/ITradeRouteInterface.hpp"
#include "GameEffects/IUnitDeathInterface.hpp"
#include "Types/guid_t.hpp"

#include <cassert>
#include <cstdint>
#include <cstring>

namespace {

// Check the complete GUID representation returned to XP2 callers on x86-64.
void check(Types::guid_t id, std::uint64_t low, std::uint64_t high) {
    const std::uint64_t expected[] = {low, high};
    static_assert(sizeof(id) == sizeof(expected));
    assert(std::memcmp(&id, expected, sizeof(id)) == 0);
}

} // namespace

int main() {
    using namespace GameEffects;
    check(IDistrictInterface::GetInterfaceTypeId(), 0x461ea2693572089eULL, 0x4b04cdf63e801bbdULL);
    check(IReligionInterface::GetInterfaceTypeId(), 0x45a4e3945fc363c4ULL, 0x98a208353ded3fa4ULL);
    check(IRandomInterface::GetInterfaceTypeId(), 0x4b78331698880eb5ULL, 0x643948eb8e6a1bbeULL);
    check(IUnitDeathInterface::GetInterfaceTypeId(), 0x4134b5a78d36ca24ULL, 0xcf59d8cde201efafULL);
    check(IAllianceInterface::GetInterfaceTypeId(), 0x4330895d9e5242bbULL, 0xfe69add9e4314994ULL);
    check(IEmergencyInterface::GetInterfaceTypeId(), 0x4b20dee84bca2f4dULL, 0xa56d192c67aad9aaULL);
    check(ITradeRouteInterface::GetInterfaceTypeId(), 0x4ac89b7f80a83c2aULL, 0x2a3557e3e180aaa7ULL);
}
