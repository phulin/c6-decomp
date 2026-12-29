#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "au/GameCore/Unit/ArchivedInt.cpp.h"

namespace GameCore::Unit { class Instance; }

template const int& FAutoVariable<int, GameCore::Unit::Instance>::get() const;
