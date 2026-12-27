#pragma once

#include "Platform/DateTime.hpp"

namespace Platform {

void GetLoggingOptions(unsigned long long& enabled, unsigned long long& options);
long GetSecondsSinceEpoch();
void LocalTimeFromEpoch(DateTime* result, long seconds);
void LogEvent(const wchar_t* channel, const char* message, unsigned int length);

} // namespace Platform
