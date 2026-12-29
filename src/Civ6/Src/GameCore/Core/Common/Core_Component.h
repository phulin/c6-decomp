#pragma once

#include "Reconstruction/inc/Libraries.hpp"

template<class IParentType>
class CoreComponent {
protected:
    IParentType * m_pkParent;
    bool m_bActive;
public:
    // XP2 declaration 0x2976dc0
    // XP2 declaration 0x2a653a0
    CoreComponent();
    // XP2 declaration 0x2a42700
    CoreComponent(IParentType * pkParent);
    // XP2 declaration 0x2976de0
    // XP2 declaration 0x2976df0
    // XP2 declaration 0x2a42720
    // XP2 declaration 0x2a42730
    // XP2 declaration 0x2a653c0
    // XP2 declaration 0x2a653d0
    virtual ~CoreComponent();
    virtual void Initialize(IParentType *) = 0;
    virtual void Uninitialize() = 0;
    virtual void Reset() = 0;
    bool IsActive() const;
    const IParentType & GetParent() const;
    IParentType & EditParent();
};

// Linux XP2 RVA 0x2976dc0
// Linux XP2 RVA 0x2a653a0
template<class IParentType>
CoreComponent<IParentType>::CoreComponent() : m_pkParent(nullptr), m_bActive(true) {}

// Linux XP2 RVA 0x2a42700
template<class IParentType>
CoreComponent<IParentType>::CoreComponent(IParentType* pkParent)
    : m_pkParent(pkParent), m_bActive(true) {}

// Linux XP2 RVA 0x2976de0
// Linux XP2 RVA 0x2976df0
// Linux XP2 RVA 0x2a42720
// Linux XP2 RVA 0x2a42730
// Linux XP2 RVA 0x2a653c0
// Linux XP2 RVA 0x2a653d0
template<class IParentType>
CoreComponent<IParentType>::~CoreComponent() = default;
