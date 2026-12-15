#pragma once

#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::City {

class ReligionInCity {
public:
    // Linux XP2 RVA 0x28af4d0
    ReligionInCity(const ReligionInCity&) = default;
    // Linux XP2 RVA 0x28af5c0
    ReligionInCity(ReligionInCity&&) = default;
    ReligionInCity();
    ReligionInCity(ReligionTypes eReligion, int iFollowers, FixedPoint xPressure, bool bInitiationBonusPaid);

    ReligionTypes m_eReligion;
    int m_iFollowers;
    FixedPoint m_xPressure;
    FixedPoint m_xRemainder;
    bool m_bInitiationBonusPaid;

    bool operator==(const ReligionInCity&) const = default;
};

static_assert(sizeof(ReligionInCity) == 20);

} // namespace GameCore::City

namespace Types::LinearAlloc {

template<>
struct DefaultInlineStatic<GameCore::City::ReligionInCity, 7, Platform::StaticHeapAllocator<51, 0>> {
    static constexpr unsigned inline_capacity = 7;
    // Linux XP2 RVA 0x28af660
    GameCore::City::ReligionInCity* GetAlignedBuffer() {
        using Row = GameCore::City::ReligionInCity;
        void* start = m_aInlineBuffer;
        std::size_t room = sizeof(m_aInlineBuffer);
        return static_cast<Row*>(std::align(16, sizeof(Row) * inline_capacity, start, room));
    }
private:
    unsigned char m_aInlineBuffer[156];
};

} // namespace Types::LinearAlloc

static_assert(sizeof(GameCore::City::ReligionInCityList) == 184);
