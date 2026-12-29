#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#ifdef C6_LINUX
// Value_Manager.cpp emits the copy constructor for Linux XP2.
template FixedPointT<8>& FixedPointT<8>::operator=(const FixedPointT<8>&);
#else
#include "Reconstruction/src/FixedPointTCopy.inl"
#endif

// Emit the complete-object and base-object constructors for callers
// that only see the declarations. The definitions carry the XP2 RVAs.
template FixedPointT<8>::FixedPointT();
template FixedPointT<8>::FixedPointT(int);
template bool FixedPointT<8>::operator==(const FixedPointT&) const;
