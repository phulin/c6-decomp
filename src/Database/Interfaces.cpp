#include "Database/Interfaces.hpp"

namespace Database {

// Linux XP2 RVA 0x2082db0
void IDatabaseUnknown::operator delete(IDatabaseUnknown* object, std::destroying_delete_t) noexcept {
    if (object) object->Destroy();
}

} // namespace Database
