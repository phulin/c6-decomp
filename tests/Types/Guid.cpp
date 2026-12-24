#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Interfaces/ICalendar1.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Exports/Calendar.hpp"

#include <cassert>

int main() {
    using namespace GameCore;
    const ::Types::GUID a = Interfaces::ICalendar1::GetInterfaceId();
    assert(a == Interfaces::ICalendar1::GetInterfaceId());
    assert(a != Interfaces::ICvUnknown::GetInterfaceId());
    assert(!(a < a));

    // Compare the first different byte in storage order, including the tail.
    ::Types::GUID x{}, y{};
    x.data1 = 256;
    y.data1 = 1;
    assert(x < y);
    assert(!(y < x));
    y = x;
    y.data4[7] = 1;
    assert(x < y && x != y);

    void* storage = Exports::Calendar::operator new(sizeof(Exports::Calendar));
    assert(storage);
    Exports::Calendar::operator delete(storage);
}
