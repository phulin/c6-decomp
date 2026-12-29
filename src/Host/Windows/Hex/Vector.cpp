#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"

// Cube coordinates of the six neighbours.
// Read from Civ6 at 0x4678910
const HEXVec_i HEXVec_i::TRANSLATIONS[6] = {{0, 1, -1}, {-1, 0, 1}, {1, -1, 0}, {0, -1, 1}, {1, 0, -1}, {-1, 1, 0}};
// Read from Civ6 at 0x4678960
const HEXVec_i HEXVec_i::TRANSLATIONS_CLOCKWISE[6] = {{0, 1, -1}, {-1, 1, 0}, {-1, 0, 1}, {0, -1, 1}, {1, -1, 0}, {1, 0, -1}};
