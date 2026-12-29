#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

// Linux XP2 RVA 0x2b33be0
// Linux XP2 RVA 0x2b3e120
template<class T, class Owner>
FAutoVariable<T, Owner>::~FAutoVariable() {
    if (m_owner) m_owner->remove(*this);
}
