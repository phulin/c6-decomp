#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::Owner>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::Owner> {
public:
    /* template argument T = GameEffects::Collections::Owner */
    using pointer = GameEffects::Collections::Owner *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > >;
    // XP2 declaration 0x243e4a0
    Allocator();
    // XP2 declaration 0x243e7c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::Owner> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::Owner> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::Owner> &);
    // XP2 declaration 0x243e8b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::Owner>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::Owner *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::Owner>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::Owner>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::OwnerCity> {
public:
    /* template argument T = GameEffects::Collections::OwnerCity */
    using pointer = GameEffects::Collections::OwnerCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > >;
    // XP2 declaration 0x2460210
    Allocator();
    // XP2 declaration 0x2460500
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> &);
    // XP2 declaration 0x24605f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::OwnerCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::OwnerCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::OwnerPlayer> {
public:
    /* template argument T = GameEffects::Collections::OwnerPlayer */
    using pointer = GameEffects::Collections::OwnerPlayer *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > >;
    // XP2 declaration 0x2460aa0
    Allocator();
    // XP2 declaration 0x2460d90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> &);
    // XP2 declaration 0x2460e80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::OwnerPlayer *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::OwnerPlayer>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::OwnerUnit> {
public:
    /* template argument T = GameEffects::Collections::OwnerUnit */
    using pointer = GameEffects::Collections::OwnerUnit *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > >;
    // XP2 declaration 0x2461330
    Allocator();
    // XP2 declaration 0x2461630
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> &);
    // XP2 declaration 0x2461450
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::OwnerUnit *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::OwnerUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::NoCultureBorderExpansion> {
public:
    /* template argument T = GameEffects::Effects::NoCultureBorderExpansion */
    using pointer = GameEffects::Effects::NoCultureBorderExpansion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > >;
    // XP2 declaration 0x261ff10
    Allocator();
    // XP2 declaration 0x2620070
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> &);
    // XP2 declaration 0x261ff50
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::NoCultureBorderExpansion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::NoCultureBorderExpansion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> {
public:
    /* template argument T = GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty */
    using pointer = GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > >;
    // XP2 declaration 0x24f5420
    Allocator();
    // XP2 declaration 0x24f5580
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> &);
    // XP2 declaration 0x24f5460
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> {
public:
    /* template argument T = GameEffects::Effects::PlayerAdjustFavorFromDelegations */
    using pointer = GameEffects::Effects::PlayerAdjustFavorFromDelegations *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > >;
    // XP2 declaration 0x2620470
    Allocator();
    // XP2 declaration 0x26205c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> &);
    // XP2 declaration 0x26206b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerAdjustFavorFromDelegations *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> {
public:
    /* template argument T = GameEffects::Effects::PlayerAdjustFavorFromEmbassies */
    using pointer = GameEffects::Effects::PlayerAdjustFavorFromEmbassies *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > >;
    // XP2 declaration 0x26209d0
    Allocator();
    // XP2 declaration 0x2620b20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> &);
    // XP2 declaration 0x2620c10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerAdjustFavorFromEmbassies *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> {
public:
    /* template argument T = GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts */
    using pointer = GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > >;
    // XP2 declaration 0x24f5980
    Allocator();
    // XP2 declaration 0x24f5ad0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> &);
    // XP2 declaration 0x24f5bc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> {
public:
    /* template argument T = GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed */
    using pointer = GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > >;
    // XP2 declaration 0x24f5ed0
    Allocator();
    // XP2 declaration 0x24f6020
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> &);
    // XP2 declaration 0x24f6110
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> {
public:
    /* template argument T = GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept */
    using pointer = GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > >;
    // XP2 declaration 0x24f6430
    Allocator();
    // XP2 declaration 0x24f6590
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> &);
    // XP2 declaration 0x24f6470
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> {
public:
    /* template argument T = GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity */
    using pointer = GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > >;
    // XP2 declaration 0x24f6980
    Allocator();
    // XP2 declaration 0x24f6ae0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> &);
    // XP2 declaration 0x24f69c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Congress>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Congress> {
public:
    /* template argument T = GameEffects::Objects::Congress */
    using pointer = GameEffects::Objects::Congress *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > >;
    // XP2 declaration 0x2624b00
    Allocator();
    // XP2 declaration 0x2624cc0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Congress> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Congress> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::Congress> &);
    // XP2 declaration 0x2624db0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Congress>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::Congress *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Congress>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Congress>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Player>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Player> {
public:
    /* template argument T = GameEffects::Objects::Player */
    using pointer = GameEffects::Objects::Player *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > >;
    // XP2 declaration 0x2622a00
    Allocator();
    // XP2 declaration 0x2622be0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Player> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Player> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::Player> &);
    // XP2 declaration 0x2622a10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Player>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::Player *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Player>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Player>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Unit>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Unit> {
public:
    /* template argument T = GameEffects::Objects::Unit */
    using pointer = GameEffects::Objects::Unit *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > >;
    // XP2 declaration 0x2623170
    Allocator();
    // XP2 declaration 0x2623350
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Unit> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Unit> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::Unit> &);
    // XP2 declaration 0x2623180
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Unit>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::Unit *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Unit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Unit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::NeverMet> {
public:
    /* template argument T = GameEffects::Requirements::NeverMet */
    using pointer = GameEffects::Requirements::NeverMet *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > >;
    // XP2 declaration 0x2454990
    Allocator();
    // XP2 declaration 0x2454bc0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> &);
    // XP2 declaration 0x24549d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::NeverMet *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::NeverMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::NotMet> {
public:
    /* template argument T = GameEffects::Requirements::NotMet */
    using pointer = GameEffects::Requirements::NotMet *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > >;
    // XP2 declaration 0x2455180
    Allocator();
    // XP2 declaration 0x24553a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> &);
    // XP2 declaration 0x2455490
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::NotMet *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::NotMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpenBorders> {
public:
    /* template argument T = GameEffects::Requirements::OpenBorders */
    using pointer = GameEffects::Requirements::OpenBorders *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > >;
    // XP2 declaration 0x25122a0
    Allocator();
    // XP2 declaration 0x25124d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> &);
    // XP2 declaration 0x25125c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpenBorders *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpenBorders>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentEraAgeMatches> {
public:
    /* template argument T = GameEffects::Requirements::OpponentEraAgeMatches */
    using pointer = GameEffects::Requirements::OpponentEraAgeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > >;
    // XP2 declaration 0x25b5450
    Allocator();
    // XP2 declaration 0x25b5660
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> &);
    // XP2 declaration 0x25b5750
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentEraAgeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentEraAgeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentEraAtLeast> {
public:
    /* template argument T = GameEffects::Requirements::OpponentEraAtLeast */
    using pointer = GameEffects::Requirements::OpponentEraAtLeast *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > >;
    // XP2 declaration 0x25b5c30
    Allocator();
    // XP2 declaration 0x25b5e40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> &);
    // XP2 declaration 0x25b5f30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentEraAtLeast *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentEraAtLeast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsBarbarian> {
public:
    /* template argument T = GameEffects::Requirements::OpponentIsBarbarian */
    using pointer = GameEffects::Requirements::OpponentIsBarbarian *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > >;
    // XP2 declaration 0x25b6400
    Allocator();
    // XP2 declaration 0x25b6630
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> &);
    // XP2 declaration 0x25b6440
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentIsBarbarian *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsBarbarian>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsDistrict> {
public:
    /* template argument T = GameEffects::Requirements::OpponentIsDistrict */
    using pointer = GameEffects::Requirements::OpponentIsDistrict *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > >;
    // XP2 declaration 0x2512b00
    Allocator();
    // XP2 declaration 0x2512d20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> &);
    // XP2 declaration 0x2512e10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentIsDistrict *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsFortified> {
public:
    /* template argument T = GameEffects::Requirements::OpponentIsFortified */
    using pointer = GameEffects::Requirements::OpponentIsFortified *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > >;
    // XP2 declaration 0x25132e0
    Allocator();
    // XP2 declaration 0x2513510
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> &);
    // XP2 declaration 0x2513320
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentIsFortified *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsFortified>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsFreeCity> {
public:
    /* template argument T = GameEffects::Requirements::OpponentIsFreeCity */
    using pointer = GameEffects::Requirements::OpponentIsFreeCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > >;
    // XP2 declaration 0x25b6be0
    Allocator();
    // XP2 declaration 0x25b6e00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> &);
    // XP2 declaration 0x25b6ef0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentIsFreeCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsFreeCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsMinorCiv> {
public:
    /* template argument T = GameEffects::Requirements::OpponentIsMinorCiv */
    using pointer = GameEffects::Requirements::OpponentIsMinorCiv *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > >;
    // XP2 declaration 0x25b73c0
    Allocator();
    // XP2 declaration 0x25b75e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> &);
    // XP2 declaration 0x25b76d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentIsMinorCiv *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsMinorCiv>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsOtherReligion> {
public:
    /* template argument T = GameEffects::Requirements::OpponentIsOtherReligion */
    using pointer = GameEffects::Requirements::OpponentIsOtherReligion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > >;
    // XP2 declaration 0x2513ac0
    Allocator();
    // XP2 declaration 0x2513cf0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> &);
    // XP2 declaration 0x2513b00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentIsOtherReligion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsOtherReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsStronger> {
public:
    /* template argument T = GameEffects::Requirements::OpponentIsStronger */
    using pointer = GameEffects::Requirements::OpponentIsStronger *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > >;
    // XP2 declaration 0x25142a0
    Allocator();
    // XP2 declaration 0x25144d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> &);
    // XP2 declaration 0x25142e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentIsStronger *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsStronger>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsWounded> {
public:
    /* template argument T = GameEffects::Requirements::OpponentIsWounded */
    using pointer = GameEffects::Requirements::OpponentIsWounded *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > >;
    // XP2 declaration 0x2514a80
    Allocator();
    // XP2 declaration 0x2514cb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> &);
    // XP2 declaration 0x2514ac0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentIsWounded *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentIsWounded>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> {
public:
    /* template argument T = GameEffects::Requirements::OpponentUnitDomainMatches */
    using pointer = GameEffects::Requirements::OpponentUnitDomainMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > >;
    // XP2 declaration 0x2515260
    Allocator();
    // XP2 declaration 0x2515480
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> &);
    // XP2 declaration 0x2515570
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentUnitDomainMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentUnitDomainMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> {
public:
    /* template argument T = GameEffects::Requirements::OpponentUnitPromotionClassMatches */
    using pointer = GameEffects::Requirements::OpponentUnitPromotionClassMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > >;
    // XP2 declaration 0x2515a40
    Allocator();
    // XP2 declaration 0x2515c60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> &);
    // XP2 declaration 0x2515d50
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentUnitPromotionClassMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentUnitTagMatches> {
public:
    /* template argument T = GameEffects::Requirements::OpponentUnitTagMatches */
    using pointer = GameEffects::Requirements::OpponentUnitTagMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > >;
    // XP2 declaration 0x2516220
    Allocator();
    // XP2 declaration 0x2516440
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> &);
    // XP2 declaration 0x2516530
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentUnitTagMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentUnitTagMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::OpponentUnitTypeMatches */
    using pointer = GameEffects::Requirements::OpponentUnitTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > >;
    // XP2 declaration 0x2516a00
    Allocator();
    // XP2 declaration 0x2516c20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> &);
    // XP2 declaration 0x2516d10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentUnitTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentUnitTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentWasKilled> {
public:
    /* template argument T = GameEffects::Requirements::OpponentWasKilled */
    using pointer = GameEffects::Requirements::OpponentWasKilled *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > >;
    // XP2 declaration 0x25b7bb0
    Allocator();
    // XP2 declaration 0x25b7de0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> &);
    // XP2 declaration 0x25b7bf0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::OpponentWasKilled *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::OpponentWasKilled>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > > &);
    // XP2 declaration 0x243e790
    void Allocator<GameEffects::Collections::Owner>(const GameEffects::Memory::Allocator<GameEffects::Collections::Owner> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > > &);
    // XP2 declaration 0x243e7d0
    ~Allocator();
    // XP2 declaration 0x243e7a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x243e910
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::Owner, GameEffects::Memory::Allocator<GameEffects::Collections::Owner> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > > &);
    // XP2 declaration 0x24604c0
    void Allocator<GameEffects::Collections::OwnerCity>(const GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > > &);
    // XP2 declaration 0x2460510
    ~Allocator();
    // XP2 declaration 0x24604d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2460650
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > > &);
    // XP2 declaration 0x2460d50
    void Allocator<GameEffects::Collections::OwnerPlayer>(const GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > > &);
    // XP2 declaration 0x2460da0
    ~Allocator();
    // XP2 declaration 0x2460d60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2460ee0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerPlayer, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > > &);
    // XP2 declaration 0x24615f0
    void Allocator<GameEffects::Collections::OwnerUnit>(const GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > > &);
    // XP2 declaration 0x2461640
    ~Allocator();
    // XP2 declaration 0x2461600
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2461770
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::OwnerUnit, GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > > &);
    // XP2 declaration 0x2620030
    void Allocator<GameEffects::Effects::NoCultureBorderExpansion>(const GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > > &);
    // XP2 declaration 0x2620090
    ~Allocator();
    // XP2 declaration 0x2620040
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x26201b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::NoCultureBorderExpansion, GameEffects::Memory::Allocator<GameEffects::Effects::NoCultureBorderExpansion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > > &);
    // XP2 declaration 0x24f5540
    void Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > > &);
    // XP2 declaration 0x24f55a0
    ~Allocator();
    // XP2 declaration 0x24f5550
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f56c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > > &);
    // XP2 declaration 0x2620580
    void Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > > &);
    // XP2 declaration 0x26205e0
    ~Allocator();
    // XP2 declaration 0x2620590
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2620710
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromDelegations> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > > &);
    // XP2 declaration 0x2620ae0
    void Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > > &);
    // XP2 declaration 0x2620b40
    ~Allocator();
    // XP2 declaration 0x2620af0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2620c70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFavorFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFavorFromEmbassies> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > > &);
    // XP2 declaration 0x24f5a90
    void Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > > &);
    // XP2 declaration 0x24f5af0
    ~Allocator();
    // XP2 declaration 0x24f5aa0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f5c20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > > &);
    // XP2 declaration 0x24f5fe0
    void Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > > &);
    // XP2 declaration 0x24f6040
    ~Allocator();
    // XP2 declaration 0x24f5ff0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f6170
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > > &);
    // XP2 declaration 0x24f6550
    void Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > > &);
    // XP2 declaration 0x24f65b0
    ~Allocator();
    // XP2 declaration 0x24f6560
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f66d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > > &);
    // XP2 declaration 0x2624c80
    void Allocator<GameEffects::Objects::Congress>(const GameEffects::Memory::Allocator<GameEffects::Objects::Congress> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > > &);
    // XP2 declaration 0x2624cd0
    ~Allocator();
    // XP2 declaration 0x2624c90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2624df0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Congress, GameEffects::Memory::Allocator<GameEffects::Objects::Congress> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > > &);
    // XP2 declaration 0x2622ba0
    void Allocator<GameEffects::Objects::Player>(const GameEffects::Memory::Allocator<GameEffects::Objects::Player> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > > &);
    // XP2 declaration 0x2622bf0
    ~Allocator();
    // XP2 declaration 0x2622bb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2622d00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Player, GameEffects::Memory::Allocator<GameEffects::Objects::Player> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > > &);
    // XP2 declaration 0x2623310
    void Allocator<GameEffects::Objects::Unit>(const GameEffects::Memory::Allocator<GameEffects::Objects::Unit> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > > &);
    // XP2 declaration 0x2623360
    ~Allocator();
    // XP2 declaration 0x2623320
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2623470
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Unit, GameEffects::Memory::Allocator<GameEffects::Objects::Unit> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > > &);
    // XP2 declaration 0x25b4e20
    void Allocator<GameEffects::Requirements::NearCultureBorder>(const GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > > &);
    // XP2 declaration 0x25b4e70
    ~Allocator();
    // XP2 declaration 0x25b4e30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b4fd0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > > &);
    // XP2 declaration 0x2454b80
    void Allocator<GameEffects::Requirements::NeverMet>(const GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > > &);
    // XP2 declaration 0x2454bd0
    ~Allocator();
    // XP2 declaration 0x2454b90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2454d00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::NeverMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NeverMet> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > > &);
    // XP2 declaration 0x2455360
    void Allocator<GameEffects::Requirements::NotMet>(const GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > > &);
    // XP2 declaration 0x24553b0
    ~Allocator();
    // XP2 declaration 0x2455370
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24554f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::NotMet, GameEffects::Memory::Allocator<GameEffects::Requirements::NotMet> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > > &);
    // XP2 declaration 0x2512490
    void Allocator<GameEffects::Requirements::OpenBorders>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > > &);
    // XP2 declaration 0x25124e0
    ~Allocator();
    // XP2 declaration 0x25124a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2512690
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpenBorders, GameEffects::Memory::Allocator<GameEffects::Requirements::OpenBorders> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > > &);
    // XP2 declaration 0x25b5620
    void Allocator<GameEffects::Requirements::OpponentEraAgeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > > &);
    // XP2 declaration 0x25b5670
    ~Allocator();
    // XP2 declaration 0x25b5630
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b57b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAgeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAgeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > > &);
    // XP2 declaration 0x25b5e00
    void Allocator<GameEffects::Requirements::OpponentEraAtLeast>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > > &);
    // XP2 declaration 0x25b5e50
    ~Allocator();
    // XP2 declaration 0x25b5e10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b5f90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentEraAtLeast> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > > &);
    // XP2 declaration 0x25b65f0
    void Allocator<GameEffects::Requirements::OpponentIsBarbarian>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > > &);
    // XP2 declaration 0x25b6640
    ~Allocator();
    // XP2 declaration 0x25b6600
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b6770
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsBarbarian> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > > &);
    // XP2 declaration 0x2512ce0
    void Allocator<GameEffects::Requirements::OpponentIsDistrict>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > > &);
    // XP2 declaration 0x2512d30
    ~Allocator();
    // XP2 declaration 0x2512cf0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2512e70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsDistrict> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > > &);
    // XP2 declaration 0x25134d0
    void Allocator<GameEffects::Requirements::OpponentIsFortified>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > > &);
    // XP2 declaration 0x2513520
    ~Allocator();
    // XP2 declaration 0x25134e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2513650
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFortified, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFortified> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > > &);
    // XP2 declaration 0x25b6dc0
    void Allocator<GameEffects::Requirements::OpponentIsFreeCity>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > > &);
    // XP2 declaration 0x25b6e10
    ~Allocator();
    // XP2 declaration 0x25b6dd0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b6f50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsFreeCity, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsFreeCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > > &);
    // XP2 declaration 0x25b75a0
    void Allocator<GameEffects::Requirements::OpponentIsMinorCiv>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > > &);
    // XP2 declaration 0x25b75f0
    ~Allocator();
    // XP2 declaration 0x25b75b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b7730
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsMinorCiv, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsMinorCiv> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > > &);
    // XP2 declaration 0x2513cb0
    void Allocator<GameEffects::Requirements::OpponentIsOtherReligion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > > &);
    // XP2 declaration 0x2513d00
    ~Allocator();
    // XP2 declaration 0x2513cc0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2513e30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsOtherReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsOtherReligion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > > &);
    // XP2 declaration 0x2514490
    void Allocator<GameEffects::Requirements::OpponentIsStronger>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > > &);
    // XP2 declaration 0x25144e0
    ~Allocator();
    // XP2 declaration 0x25144a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2514610
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsStronger, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsStronger> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > > &);
    // XP2 declaration 0x2514c70
    void Allocator<GameEffects::Requirements::OpponentIsWounded>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > > &);
    // XP2 declaration 0x2514cc0
    ~Allocator();
    // XP2 declaration 0x2514c80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2514df0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentIsWounded, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentIsWounded> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > > &);
    // XP2 declaration 0x2515440
    void Allocator<GameEffects::Requirements::OpponentUnitDomainMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > > &);
    // XP2 declaration 0x2515490
    ~Allocator();
    // XP2 declaration 0x2515450
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25155d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitDomainMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > > &);
    // XP2 declaration 0x2515c20
    void Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > > &);
    // XP2 declaration 0x2515c70
    ~Allocator();
    // XP2 declaration 0x2515c30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2515db0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitPromotionClassMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > > &);
    // XP2 declaration 0x2516400
    void Allocator<GameEffects::Requirements::OpponentUnitTagMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > > &);
    // XP2 declaration 0x2516450
    ~Allocator();
    // XP2 declaration 0x2516410
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2516590
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTagMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > > &);
    // XP2 declaration 0x2516be0
    void Allocator<GameEffects::Requirements::OpponentUnitTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > > &);
    // XP2 declaration 0x2516c30
    ~Allocator();
    // XP2 declaration 0x2516bf0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2516d70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentUnitTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > > &);
    // XP2 declaration 0x25b7da0
    void Allocator<GameEffects::Requirements::OpponentWasKilled>(const GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > > &);
    // XP2 declaration 0x25b7df0
    ~Allocator();
    // XP2 declaration 0x25b7db0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b7f20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::OpponentWasKilled, GameEffects::Memory::Allocator<GameEffects::Requirements::OpponentWasKilled> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::basic_string<char> >
namespace GameEffects::Memory {
struct Allocator<std::__1::basic_string<char> > {
public:
    /* template argument T = std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > */
    using size_type = size_t;
    using pointer = std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > *;
    using const_pointer = const std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > *;
    // XP2 declaration 0x25e0960
    Allocator();
    // XP2 declaration 0x24565b0
    Allocator(const GameEffects::Memory::Allocator<std::__1::basic_string<char> > & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::basic_string<char> > & operator=(const GameEffects::Memory::Allocator<std::__1::basic_string<char> > &);
    // XP2 declaration 0x243c850
    ~Allocator();
    // XP2 declaration 0x25e0c00
    GameEffects::Memory::Allocator<std::__1::basic_string<char> >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x243c870
    void deallocate(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > * ptr, size_type n);
    // XP2 declaration 0x25e0a60
    void construct<std::__1::basic_string<char>, std::__1::basic_string<char> >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > * p, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args);
    // XP2 declaration 0x243c860
    void destroy<std::__1::basic_string<char> >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > * p);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<unsigned int>
namespace GameEffects::Memory {
struct Allocator<unsigned int> {
public:
    /* template argument T = unsigned int */
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using pointer = unsigned int *;
    using const_pointer = const unsigned int *;
    // XP2 declaration 0x262b040
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<unsigned int> &);
    // No separate body
    GameEffects::Memory::Allocator<unsigned int> & operator=(const GameEffects::Memory::Allocator<unsigned int> &);
    // XP2 declaration 0x243d5a0
    ~Allocator();
    // XP2 declaration 0x262b590
    GameEffects::Memory::Allocator<unsigned int>::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x243d5c0
    void deallocate(unsigned int * ptr, size_type n);
    // XP2 declaration 0x262b420
    void construct<unsigned int, const unsigned int &>(unsigned int * p, const unsigned int & args);
    // XP2 declaration 0x262b5c0
    void construct<unsigned int, unsigned int>(unsigned int * p, unsigned int && args);
    // XP2 declaration 0x243d5b0
    void destroy<unsigned int>(unsigned int * p);
};
}
#endif // XP2 scaffold
