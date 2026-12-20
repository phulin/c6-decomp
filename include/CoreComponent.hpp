#pragma once

template<class Parent>
struct CoreComponent {
    Parent* parent;
    bool active;

    // Linux XP2 RVA 0x2976dc0
    // Linux XP2 RVA 0x2a653a0
    CoreComponent() : parent(nullptr), active(true) {}

    // Linux XP2 RVA 0x2a42700
    explicit CoreComponent(Parent* owner) : parent(owner), active(true) {}

    // Linux XP2 RVA 0x2976de0
    // Linux XP2 RVA 0x2976df0
    // Linux XP2 RVA 0x2a42720
    // Linux XP2 RVA 0x2a42730
    // Linux XP2 RVA 0x2a653c0
    // Linux XP2 RVA 0x2a653d0
    virtual ~CoreComponent() = default;
    virtual void Initialize(Parent*) = 0;
    virtual void Uninitialize() = 0;
    virtual void Reset() = 0;
};
