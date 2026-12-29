#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/FixedPointTCopy.inl"

// Emit the complete-object and base-object constructors for callers
// that only see the declarations. The definitions carry the XP2 RVAs.
template FixedPointT<8>::FixedPointT();
template FixedPointT<8>::FixedPointT(int);
template bool FixedPointT<8>::operator==(const FixedPointT&) const;
