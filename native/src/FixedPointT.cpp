#include "FixedPointT.inl"

// Emit the complete-object and base-object constructors for callers
// that only see the declarations. The definitions carry the XP2 RVAs.
template FixedPointT<8>::FixedPointT();
template FixedPointT<8>::FixedPointT(int);
template FixedPointT<8>::FixedPointT(const FixedPointT&);
template bool FixedPointT<8>::operator==(const FixedPointT&) const;
