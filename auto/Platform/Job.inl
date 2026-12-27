#pragma once
#include "Platform/Job.hpp"
namespace Platform {
inline Job::Job() : task(nullptr), jobSet(nullptr), id(nullptr, 0) {}
}
namespace Platform {
inline Job::Job(const Job&) = default;
}
namespace Platform {
inline Job& Job::operator=(const Job&) = default;
}
