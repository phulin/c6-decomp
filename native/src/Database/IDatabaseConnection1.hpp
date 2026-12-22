#pragma once

#include "Database/IDatabaseUnknown.hpp"

#include <memory>

namespace Database {

class IDatabaseQuery1;

// Linux Civ6 Connection vtable at 0x53b30a0, through Query (+0x18).
class IDatabaseConnection1 : public IDatabaseUnknown {
public:
    virtual void Close() = 0;
    virtual IDatabaseQuery1* Query(const char* sql, int length) = 0;
};

} // namespace Database

// XP2 0x290c3b1 releases the live connection through the host deallocator.
// Like IDatabaseQuery1, this interface has Destroy but no virtual destructor.
template<>
inline void std::default_delete<Database::IDatabaseConnection1>::operator()(
    Database::IDatabaseConnection1* connection) const noexcept {
    Database::IDatabaseUnknown::operator delete(connection);
}
