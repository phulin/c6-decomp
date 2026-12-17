#pragma once

#include "FixedPointT.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/YieldIndexList.hpp"
#include "Serialization/Array.hpp"
#include "Serialization/GameStream.hpp"
#include "Serialization/Stream.hpp"

#include <cstdint>

namespace GameCore::IndexSerializer {

// Linux XP2 RVA 0x2194880 0x289a040
template<class T>
void YieldTypes_ReadArray(::Serialization::IStream& readFrom, YieldIndexList<T>& writeTo, bool needsize) {
    const int version = Context::Globals::GetContext()
        ? Context::Globals::GetContext()->indices.GetVersion() : 1;
    writeTo.Reset();
    if (version > 0) {
        Serialization::ReadIndexHashArray(readFrom.bytes, writeTo.edit().data(), Definitions::GetYieldDefinitions());
        return;
    }
    if (needsize) {
        std::uint32_t count = 0;
        Simulation::MessageStream::Read(readFrom.bytes, count);
    }
    const auto& yields = Definitions::GetYieldDefinitions();
    constexpr const char* legacyYields[] = {
        "YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD",
        "YIELD_SCIENCE", "YIELD_CULTURE", "YIELD_FAITH",
    };
    for (const char* name : legacyYields) {
        T value{};
        Serialization::detail::ReadElement{}(readFrom.bytes, value);
        const int index = yields.FindIndex(name);
        if (index >= 0) writeTo[index] = value;
    }
}

} // namespace GameCore::IndexSerializer
