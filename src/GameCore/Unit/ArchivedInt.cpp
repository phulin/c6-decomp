#include "FAutoVariableAccess.inl"

namespace GameCore::Unit { class Instance; }

template const int& FAutoVariable<int, GameCore::Unit::Instance>::get() const;
