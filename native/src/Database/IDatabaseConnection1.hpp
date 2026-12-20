#pragma once

#include "Database/IDatabaseUnknown.hpp"

namespace Database {

class IDatabaseQuery1;

// Linux Civ6 Connection vtable at 0x53b30a0, through Query (+0x18).
class IDatabaseConnection1 : public IDatabaseUnknown {
public:
    virtual void Close() = 0;
    virtual IDatabaseQuery1* Query(const char* sql, int length) = 0;
};

} // namespace Database
