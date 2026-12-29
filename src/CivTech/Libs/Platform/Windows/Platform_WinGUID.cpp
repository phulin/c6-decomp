#include "CivTech/Libs/Types/Types_GUID.h"

extern "C" __declspec(dllimport) long __stdcall CoCreateGuid(Types::guid_t*);

namespace Platform {

void CreateGUID(Types::guid_t& id) {
    Types::guid_t value;
    ::CoCreateGuid(&value);
    id = value;
}

} // namespace Platform
