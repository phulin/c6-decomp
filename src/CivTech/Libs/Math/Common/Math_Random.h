#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Math {

struct internal_state {
    uint64_t state;
    uint64_t inc;
};

} // namespace Math

namespace Math {

struct RandomPCG32 {
private:
    Math::internal_state m_kState;
public:
    RandomPCG32();
    RandomPCG32(unsigned int);
    ~RandomPCG32();
    void Seed(unsigned int);
    unsigned int Rand();
    float fRand();
};

} // namespace Math
