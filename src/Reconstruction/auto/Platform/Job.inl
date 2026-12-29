#pragma once
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
namespace Platform {
inline Job::Job() : task(nullptr), jobSet(nullptr), id(nullptr, 0) {}
}
namespace Platform {
inline Job::Job(const Job&) = default;
}
namespace Platform {
inline Job& Job::operator=(const Job&) = default;
}
