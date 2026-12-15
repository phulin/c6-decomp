#include "GameCore/City/ReligionInCity.hpp"

#include <cstddef>
#include <stdexcept>
#include <utility>

void CheckReligionInCity() {
    using namespace GameCore;
    using City::ReligionInCity;
    static_assert(offsetof(ReligionInCity, m_eReligion) == 0);
    static_assert(offsetof(ReligionInCity, m_iFollowers) == 4);
    static_assert(offsetof(ReligionInCity, m_xPressure) == 8);
    static_assert(offsetof(ReligionInCity, m_xRemainder) == 12);
    static_assert(offsetof(ReligionInCity, m_bInitiationBonusPaid) == 16);

    ReligionInCity empty;
    if (empty.m_eReligion != ReligionTypes(-1) || empty.m_iFollowers ||
        !empty.m_xPressure.IsZero() || !empty.m_xRemainder.IsZero() || empty.m_bInitiationBonusPaid)
        throw std::runtime_error("default unaffiliated row");

    ReligionInCity row(ReligionTypes(6), 23, FixedPoint::FromRaw(-301), true);
    if (row.m_eReligion != ReligionTypes(6) || row.m_iFollowers != 23 ||
        row.m_xPressure.raw != -301 || !row.m_xRemainder.IsZero() || !row.m_bInitiationBonusPaid)
        throw std::runtime_error("signed raw pressure and fresh allocation remainder");
    row.m_xRemainder.SetRaw(103);
    ReligionInCity copy(row);
    ReligionInCity moved(std::move(row));
    if (copy != row || moved != row || moved.m_xRemainder.raw != 103 || moved.m_xPressure.raw != -301)
        throw std::runtime_error("copy and move retain both fixed-point words and the source");

    City::ReligionInCityList rows;
    if (rows.capacity() || rows.begin()) throw std::runtime_error("empty religion list starts unallocated");
    for (int i = 0; i < 7; ++i) {
        rows.push_back(copy);
        rows.back().m_iFollowers = i;
    }
    auto* local = rows.data();
    if (rows.capacity() != 7 || local != rows.GetAlignedBuffer() || reinterpret_cast<std::uintptr_t>(local) % 16)
        throw std::runtime_error("seven aligned inline rows");
    rows.push_back(rows.front());
    if (rows.capacity() != 14 || local == rows.data() || rows.back() != rows.front())
        throw std::runtime_error("aliased append survives growth");
    for (int i = 0; i < 7; ++i) {
        copy.m_iFollowers = i;
        if (rows[i] != copy) throw std::runtime_error("growth preserves row order and state");
    }
    rows.reserve(15);
    if (rows.capacity() != 15 || rows.size() != 8 || rows.back() != rows.front())
        throw std::runtime_error("explicit reserve requests an exact block");
    rows.clear();
    rows.push_back();
    if (rows.capacity() != 15 || rows.back() != empty)
        throw std::runtime_error("clear retains storage and default append resets the row");
}
