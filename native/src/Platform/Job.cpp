#include "Platform/Job.hpp"

namespace Platform {

// Linux XP2 RVA 0x1fe2190
Job::Job() : task(nullptr), jobSet(nullptr), id(nullptr, 0) {}

// Linux XP2 RVA 0x2048fb0
Job::Job(const Job&) = default;

// Linux XP2 RVA 0x203d010
Job& Job::operator=(const Job&) = default;

// Linux Civ6 VA 0x3c3c9cc
Job::~Job() = default;

} // namespace Platform
