#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICalendar.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"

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
