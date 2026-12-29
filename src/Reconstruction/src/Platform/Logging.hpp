#pragma once

#include "CivTech/Libs/Platform/Common/Platform_Time.h"

namespace Platform {

void GetLoggingOptions(std::uint64_t& enabled, std::uint64_t& options);
std::int64_t GetSecondsSinceEpoch();
void LocalTimeFromEpoch(DateTime* result, std::int64_t seconds);
void LogEvent(const wchar_t* channel, const char* message, unsigned int length);

} // namespace Platform
