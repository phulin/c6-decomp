#pragma once

#include "Libraries.hpp"

#include "Math/internal_state.hpp"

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
