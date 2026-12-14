#include "GameCore/Unit/Operations/BuildDistrict.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "GameCore/Unit/Operations/XP2/RestRepair.hpp"

#include <cstdint>
#include <stdexcept>

int main() {
    using namespace GameCore::Unit::Operations;
    if (static_cast<std::uint32_t>(BuildDistrict::GetOperationHash()) != 0x00000000u)
        throw std::runtime_error("INVALID operation hash");
    if (static_cast<std::uint32_t>(BuildImprovement::GetOperationHash()) != 0x1d60e778u)
        throw std::runtime_error("BUILD_IMPROVEMENT operation hash");
    if (static_cast<std::uint32_t>(XP3::CauseDisaster::GetOperationHash()) != 0xa92585adu)
        throw std::runtime_error("CAUSE_DISASTER operation hash");
    if (static_cast<std::uint32_t>(XP3::SacrificeUnit::GetOperationHash()) != 0x6e290af6u)
        throw std::runtime_error("SOOTHSAYER_SACRIFICE operation hash");
    if (static_cast<std::uint32_t>(SpyZombify::GetOperationHash()) != 0x8c676517u)
        throw std::runtime_error("SPY_ZOMBIFY operation hash");
    if (static_cast<std::uint32_t>(WMDStrike::GetOperationHash()) != 0x98eca9eau)
        throw std::runtime_error("WMD_STRIKE operation hash");
    if (static_cast<std::uint32_t>(XP2::RestRepair::GetOperationHash()) != 0x7d63187bu)
        throw std::runtime_error("REST_REPAIR operation hash");
}
