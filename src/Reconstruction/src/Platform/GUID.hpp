#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

namespace Platform {

void ClearGUID(Types::guid_t& id);
void CreateGUID(Types::guid_t& id);
bool IsEmptyGUID(const Types::guid_t& id);
const char* GUIDToString(char* dest, unsigned size, const Types::guid_t& id, bool hyphens);
bool StringToGUID(Types::guid_t* result, const char* text, unsigned length);
bool StringToGUID(Types::guid_t* result, const char* text);
Types::guid_t StringToGUID(const char* text);

} // namespace Platform
