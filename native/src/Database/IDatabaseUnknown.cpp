#include "Database/IDatabaseUnknown.hpp"

namespace Database {

// Linux XP2 RVA 0x2082db0
void IDatabaseUnknown::operator delete(void* p) noexcept {
    if (p) static_cast<IDatabaseUnknown*>(p)->Destroy();
}

} // namespace Database
