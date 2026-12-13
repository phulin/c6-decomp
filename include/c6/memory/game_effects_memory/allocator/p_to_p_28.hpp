#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerAlliances> {
public:
    /* template argument T = GameEffects::Collections::PlayerAlliances */
    using pointer = GameEffects::Collections::PlayerAlliances *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > >;
    // XP2 declaration 0x256ac70
    Allocator();
    // XP2 declaration 0x256af60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> &);
    // XP2 declaration 0x256b050
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerAlliances *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerAlliances>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerBuiltCities> {
public:
    /* template argument T = GameEffects::Collections::PlayerBuiltCities */
    using pointer = GameEffects::Collections::PlayerBuiltCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > >;
    // XP2 declaration 0x256b540
    Allocator();
    // XP2 declaration 0x256b830
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> &);
    // XP2 declaration 0x256b920
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerBuiltCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerBuiltCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerCapitalCity> {
public:
    /* template argument T = GameEffects::Collections::PlayerCapitalCity */
    using pointer = GameEffects::Collections::PlayerCapitalCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > >;
    // XP2 declaration 0x2461bc0
    Allocator();
    // XP2 declaration 0x2461ec0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> &);
    // XP2 declaration 0x2461ce0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerCapitalCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerCapitalCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerCapturedCities> {
public:
    /* template argument T = GameEffects::Collections::PlayerCapturedCities */
    using pointer = GameEffects::Collections::PlayerCapturedCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > >;
    // XP2 declaration 0x256bee0
    Allocator();
    // XP2 declaration 0x256c1d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> &);
    // XP2 declaration 0x256c2c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerCapturedCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerCapturedCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerCities> {
public:
    /* template argument T = GameEffects::Collections::PlayerCities */
    using pointer = GameEffects::Collections::PlayerCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > >;
    // XP2 declaration 0x256c8c0
    Allocator();
    // XP2 declaration 0x256cbb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> &);
    // XP2 declaration 0x256cca0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerCityStateUnits> {
public:
    /* template argument T = GameEffects::Collections::PlayerCityStateUnits */
    using pointer = GameEffects::Collections::PlayerCityStateUnits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > >;
    // XP2 declaration 0x256d190
    Allocator();
    // XP2 declaration 0x256d4a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> &);
    // XP2 declaration 0x256d590
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerCityStateUnits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerCityStateUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerCombat> {
public:
    /* template argument T = GameEffects::Collections::PlayerCombat */
    using pointer = GameEffects::Collections::PlayerCombat *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > >;
    // XP2 declaration 0x24624a0
    Allocator();
    // XP2 declaration 0x2462790
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> &);
    // XP2 declaration 0x2462880
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerCombat *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerCombat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> {
public:
    /* template argument T = GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys */
    using pointer = GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > >;
    // XP2 declaration 0x24f6ee0
    Allocator();
    // XP2 declaration 0x24f7040
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> &);
    // XP2 declaration 0x24f6f20
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> {
public:
    /* template argument T = GameEffects::Effects::PlayerAdjustYieldFromDelegations */
    using pointer = GameEffects::Effects::PlayerAdjustYieldFromDelegations *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > >;
    // XP2 declaration 0x24f7440
    Allocator();
    // XP2 declaration 0x24f7590
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> &);
    // XP2 declaration 0x24f7680
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerAdjustYieldFromDelegations *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> {
public:
    /* template argument T = GameEffects::Effects::PlayerAdjustYieldFromEmbassies */
    using pointer = GameEffects::Effects::PlayerAdjustYieldFromEmbassies *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > >;
    // XP2 declaration 0x24f79a0
    Allocator();
    // XP2 declaration 0x24f7af0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> &);
    // XP2 declaration 0x24f7be0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerAdjustYieldFromEmbassies *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerDiscoverHero> {
public:
    /* template argument T = GameEffects::Effects::PlayerDiscoverHero */
    using pointer = GameEffects::Effects::PlayerDiscoverHero *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > >;
    // XP2 declaration 0x24f7f00
    Allocator();
    // XP2 declaration 0x24f8060
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> &);
    // XP2 declaration 0x24f7f40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerDiscoverHero *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerDiscoverHero>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> {
public:
    /* template argument T = GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass */
    using pointer = GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > >;
    // XP2 declaration 0x24f8460
    Allocator();
    // XP2 declaration 0x24f85b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> &);
    // XP2 declaration 0x24f86a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> {
public:
    /* template argument T = GameEffects::Effects::PlayerDistrictCreateUnit */
    using pointer = GameEffects::Effects::PlayerDistrictCreateUnit *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > >;
    // XP2 declaration 0x24f89c0
    Allocator();
    // XP2 declaration 0x24f8b10
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> &);
    // XP2 declaration 0x24f8c00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerDistrictCreateUnit *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerDistrictCreateUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerDistrictCreateYield> {
public:
    /* template argument T = GameEffects::Effects::PlayerDistrictCreateYield */
    using pointer = GameEffects::Effects::PlayerDistrictCreateYield *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > >;
    // XP2 declaration 0x24f8f20
    Allocator();
    // XP2 declaration 0x24f9070
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> &);
    // XP2 declaration 0x24f8f60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerDistrictCreateYield *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerDistrictCreateYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> {
public:
    /* template argument T = GameEffects::Requirements::PlayerAllianceLevelWithPlayer */
    using pointer = GameEffects::Requirements::PlayerAllianceLevelWithPlayer *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > >;
    // XP2 declaration 0x25b8390
    Allocator();
    // XP2 declaration 0x25b85c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> &);
    // XP2 declaration 0x25b83d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerAllianceLevelWithPlayer *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> {
public:
    /* template argument T = GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest */
    using pointer = GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > >;
    // XP2 declaration 0x25b8db0
    Allocator();
    // XP2 declaration 0x25b8fe0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> &);
    // XP2 declaration 0x25b8df0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> {
public:
    /* template argument T = GameEffects::Requirements::PlayerAtWarAndHaveMet */
    using pointer = GameEffects::Requirements::PlayerAtWarAndHaveMet *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > >;
    // XP2 declaration 0x25b97d0
    Allocator();
    // XP2 declaration 0x25b9a00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> &);
    // XP2 declaration 0x25b9af0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerAtWarAndHaveMet *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> {
public:
    /* template argument T = GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer */
    using pointer = GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > >;
    // XP2 declaration 0x25ba030
    Allocator();
    // XP2 declaration 0x25ba250
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> &);
    // XP2 declaration 0x25ba340
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> {
public:
    /* template argument T = GameEffects::Requirements::PlayerAtWarWithNeighbor */
    using pointer = GameEffects::Requirements::PlayerAtWarWithNeighbor *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > >;
    // XP2 declaration 0x25ba840
    Allocator();
    // XP2 declaration 0x25baa70
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> &);
    // XP2 declaration 0x25bab60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerAtWarWithNeighbor *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAttackedContinent> {
public:
    /* template argument T = GameEffects::Requirements::PlayerAttackedContinent */
    using pointer = GameEffects::Requirements::PlayerAttackedContinent *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > >;
    // XP2 declaration 0x25bb070
    Allocator();
    // XP2 declaration 0x25bb290
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> &);
    // XP2 declaration 0x25bb380
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerAttackedContinent *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerAttackedContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerBuiltWonder> {
public:
    /* template argument T = GameEffects::Requirements::PlayerBuiltWonder */
    using pointer = GameEffects::Requirements::PlayerBuiltWonder *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > >;
    // XP2 declaration 0x25171e0
    Allocator();
    // XP2 declaration 0x2517400
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> &);
    // XP2 declaration 0x25174f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerBuiltWonder *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerBuiltWonder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> {
public:
    /* template argument T = GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass */
    using pointer = GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > >;
    // XP2 declaration 0x25bb880
    Allocator();
    // XP2 declaration 0x25bbab0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> &);
    // XP2 declaration 0x25bb8c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerCityStateProtector> {
public:
    /* template argument T = GameEffects::Requirements::PlayerCityStateProtector */
    using pointer = GameEffects::Requirements::PlayerCityStateProtector *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > >;
    // XP2 declaration 0x25179f0
    Allocator();
    // XP2 declaration 0x2517c20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> &);
    // XP2 declaration 0x2517d10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerCityStateProtector *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerCityStateProtector>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerCivilized> {
public:
    /* template argument T = GameEffects::Requirements::PlayerCivilized */
    using pointer = GameEffects::Requirements::PlayerCivilized *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > >;
    // XP2 declaration 0x2518210
    Allocator();
    // XP2 declaration 0x2518430
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> &);
    // XP2 declaration 0x2518520
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerCivilized *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerCivilized>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerCoastalCities> {
public:
    /* template argument T = GameEffects::Requirements::PlayerCoastalCities */
    using pointer = GameEffects::Requirements::PlayerCoastalCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > >;
    // XP2 declaration 0x25bc0a0
    Allocator();
    // XP2 declaration 0x25bc2e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> &);
    // XP2 declaration 0x25bc3d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerCoastalCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerCoastalCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerCompetingMinors> {
public:
    /* template argument T = GameEffects::Requirements::PlayerCompetingMinors */
    using pointer = GameEffects::Requirements::PlayerCompetingMinors *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > >;
    // XP2 declaration 0x25bc920
    Allocator();
    // XP2 declaration 0x25bcb40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> &);
    // XP2 declaration 0x25bcc30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerCompetingMinors *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerCompetingMinors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> {
public:
    /* template argument T = GameEffects::Requirements::PlayerConqueredXCityStates */
    using pointer = GameEffects::Requirements::PlayerConqueredXCityStates *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > >;
    // XP2 declaration 0x2518a20
    Allocator();
    // XP2 declaration 0x2518c40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> &);
    // XP2 declaration 0x2518d30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerConqueredXCityStates *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerConqueredXCityStates>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> {
public:
    /* template argument T = GameEffects::Requirements::PlayerConqueringAllyingMinors */
    using pointer = GameEffects::Requirements::PlayerConqueringAllyingMinors *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > >;
    // XP2 declaration 0x25bd130
    Allocator();
    // XP2 declaration 0x25bd370
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> &);
    // XP2 declaration 0x25bd170
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerConqueringAllyingMinors *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDealEnacted> {
public:
    /* template argument T = GameEffects::Requirements::PlayerDealEnacted */
    using pointer = GameEffects::Requirements::PlayerDealEnacted *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > >;
    // XP2 declaration 0x2519250
    Allocator();
    // XP2 declaration 0x2519470
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> &);
    // XP2 declaration 0x2519560
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerDealEnacted *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDealEnacted>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDeclaredWar> {
public:
    /* template argument T = GameEffects::Requirements::PlayerDeclaredWar */
    using pointer = GameEffects::Requirements::PlayerDeclaredWar *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > >;
    // XP2 declaration 0x25bd990
    Allocator();
    // XP2 declaration 0x25bdbd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> &);
    // XP2 declaration 0x25bd9d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerDeclaredWar *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDeclaredWar>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDefaultDefeat> {
public:
    /* template argument T = GameEffects::Requirements::PlayerDefaultDefeat */
    using pointer = GameEffects::Requirements::PlayerDefaultDefeat *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > >;
    // XP2 declaration 0x2519a70
    Allocator();
    // XP2 declaration 0x2519cb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> &);
    // XP2 declaration 0x2519ab0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerDefaultDefeat *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDefaultDefeat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDiploVPLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerDiploVPLead */
    using pointer = GameEffects::Requirements::PlayerDiploVPLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > >;
    // XP2 declaration 0x262e980
    Allocator();
    // XP2 declaration 0x262eba0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> &);
    // XP2 declaration 0x262ec90
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerDiploVPLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDiploVPLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDistrictThreshold> {
public:
    /* template argument T = GameEffects::Requirements::PlayerDistrictThreshold */
    using pointer = GameEffects::Requirements::PlayerDistrictThreshold *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > >;
    // XP2 declaration 0x25be1c0
    Allocator();
    // XP2 declaration 0x25be3d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> &);
    // XP2 declaration 0x25be4c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerDistrictThreshold *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDistrictThreshold>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > > &);
    // XP2 declaration 0x256af20
    void Allocator<GameEffects::Collections::PlayerAlliances>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > > &);
    // XP2 declaration 0x256af70
    ~Allocator();
    // XP2 declaration 0x256af30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x256b0f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerAlliances, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > > &);
    // XP2 declaration 0x256b7f0
    void Allocator<GameEffects::Collections::PlayerBuiltCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > > &);
    // XP2 declaration 0x256b840
    ~Allocator();
    // XP2 declaration 0x256b800
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x256b9a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerBuiltCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > > &);
    // XP2 declaration 0x2461e80
    void Allocator<GameEffects::Collections::PlayerCapitalCity>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > > &);
    // XP2 declaration 0x2461ed0
    ~Allocator();
    // XP2 declaration 0x2461e90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2462040
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapitalCity, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > > &);
    // XP2 declaration 0x256c190
    void Allocator<GameEffects::Collections::PlayerCapturedCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > > &);
    // XP2 declaration 0x256c1e0
    ~Allocator();
    // XP2 declaration 0x256c1a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x256c380
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > > &);
    // XP2 declaration 0x256cb70
    void Allocator<GameEffects::Collections::PlayerCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > > &);
    // XP2 declaration 0x256cbc0
    ~Allocator();
    // XP2 declaration 0x256cb80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x256cd40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCities, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > > &);
    // XP2 declaration 0x256d460
    void Allocator<GameEffects::Collections::PlayerCityStateUnits>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > > &);
    // XP2 declaration 0x256d4b0
    ~Allocator();
    // XP2 declaration 0x256d470
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x256d690
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCityStateUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > > &);
    // XP2 declaration 0x2462750
    void Allocator<GameEffects::Collections::PlayerCombat>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > > &);
    // XP2 declaration 0x24627a0
    ~Allocator();
    // XP2 declaration 0x2462760
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2462900
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerCombat, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > > &);
    // XP2 declaration 0x24f6aa0
    void Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > > &);
    // XP2 declaration 0x24f6b00
    ~Allocator();
    // XP2 declaration 0x24f6ab0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f6c20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > > &);
    // XP2 declaration 0x24f7000
    void Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > > &);
    // XP2 declaration 0x24f7060
    ~Allocator();
    // XP2 declaration 0x24f7010
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f7180
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > > &);
    // XP2 declaration 0x24f7550
    void Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > > &);
    // XP2 declaration 0x24f75b0
    ~Allocator();
    // XP2 declaration 0x24f7560
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f76e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromDelegations, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromDelegations> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > > &);
    // XP2 declaration 0x24f7ab0
    void Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > > &);
    // XP2 declaration 0x24f7b10
    ~Allocator();
    // XP2 declaration 0x24f7ac0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f7c40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerAdjustYieldFromEmbassies, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerAdjustYieldFromEmbassies> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > > &);
    // XP2 declaration 0x24f8020
    void Allocator<GameEffects::Effects::PlayerDiscoverHero>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > > &);
    // XP2 declaration 0x24f8080
    ~Allocator();
    // XP2 declaration 0x24f8030
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f81a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDiscoverHero, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDiscoverHero> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > > &);
    // XP2 declaration 0x24f8570
    void Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > > &);
    // XP2 declaration 0x24f85d0
    ~Allocator();
    // XP2 declaration 0x24f8580
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f8700
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > > &);
    // XP2 declaration 0x24f8ad0
    void Allocator<GameEffects::Effects::PlayerDistrictCreateUnit>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > > &);
    // XP2 declaration 0x24f8b30
    ~Allocator();
    // XP2 declaration 0x24f8ae0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f8c60
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateUnit> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > > &);
    // XP2 declaration 0x24f9040
    void Allocator<GameEffects::Effects::PlayerDistrictCreateYield>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > > &);
    // XP2 declaration 0x24f9090
    ~Allocator();
    // XP2 declaration 0x24f9050
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f91b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerDistrictCreateYield, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerDistrictCreateYield> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > > &);
    // XP2 declaration 0x25b8580
    void Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > > &);
    // XP2 declaration 0x25b85d0
    ~Allocator();
    // XP2 declaration 0x25b8590
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b8730
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAllianceLevelWithPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAllianceLevelWithPlayer> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > > &);
    // XP2 declaration 0x25b8fa0
    void Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > > &);
    // XP2 declaration 0x25b8ff0
    ~Allocator();
    // XP2 declaration 0x25b8fb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b9150
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > > &);
    // XP2 declaration 0x25b99c0
    void Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > > &);
    // XP2 declaration 0x25b9a10
    ~Allocator();
    // XP2 declaration 0x25b99d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b9bc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarAndHaveMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarAndHaveMet> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > > &);
    // XP2 declaration 0x25ba210
    void Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > > &);
    // XP2 declaration 0x25ba260
    ~Allocator();
    // XP2 declaration 0x25ba220
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ba3d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > > &);
    // XP2 declaration 0x25baa30
    void Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > > &);
    // XP2 declaration 0x25baa80
    ~Allocator();
    // XP2 declaration 0x25baa40
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25bac00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAtWarWithNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAtWarWithNeighbor> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > > &);
    // XP2 declaration 0x25bb250
    void Allocator<GameEffects::Requirements::PlayerAttackedContinent>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > > &);
    // XP2 declaration 0x25bb2a0
    ~Allocator();
    // XP2 declaration 0x25bb260
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25bb410
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerAttackedContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerAttackedContinent> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > > &);
    // XP2 declaration 0x25173c0
    void Allocator<GameEffects::Requirements::PlayerBuiltWonder>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > > &);
    // XP2 declaration 0x2517410
    ~Allocator();
    // XP2 declaration 0x25173d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2517580
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerBuiltWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerBuiltWonder> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > > &);
    // XP2 declaration 0x25bba70
    void Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > > &);
    // XP2 declaration 0x25bbac0
    ~Allocator();
    // XP2 declaration 0x25bba80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25bbc20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > > &);
    // XP2 declaration 0x2517be0
    void Allocator<GameEffects::Requirements::PlayerCityStateProtector>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > > &);
    // XP2 declaration 0x2517c30
    ~Allocator();
    // XP2 declaration 0x2517bf0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2517da0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCityStateProtector, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCityStateProtector> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > > &);
    // XP2 declaration 0x25183f0
    void Allocator<GameEffects::Requirements::PlayerCivilized>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > > &);
    // XP2 declaration 0x2518440
    ~Allocator();
    // XP2 declaration 0x2518400
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25185b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCivilized, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCivilized> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > > &);
    // XP2 declaration 0x25bc2a0
    void Allocator<GameEffects::Requirements::PlayerCoastalCities>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > > &);
    // XP2 declaration 0x25bc2f0
    ~Allocator();
    // XP2 declaration 0x25bc2b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25bc4b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCoastalCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCoastalCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > > &);
    // XP2 declaration 0x25bcb00
    void Allocator<GameEffects::Requirements::PlayerCompetingMinors>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > > &);
    // XP2 declaration 0x25bcb50
    ~Allocator();
    // XP2 declaration 0x25bcb10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25bccc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerCompetingMinors> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > > &);
    // XP2 declaration 0x2518c00
    void Allocator<GameEffects::Requirements::PlayerConqueredXCityStates>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > > &);
    // XP2 declaration 0x2518c50
    ~Allocator();
    // XP2 declaration 0x2518c10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2518de0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueredXCityStates> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > > &);
    // XP2 declaration 0x25bd330
    void Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > > &);
    // XP2 declaration 0x25bd380
    ~Allocator();
    // XP2 declaration 0x25bd340
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25bd520
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerConqueringAllyingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerConqueringAllyingMinors> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > > &);
    // XP2 declaration 0x2519430
    void Allocator<GameEffects::Requirements::PlayerDealEnacted>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > > &);
    // XP2 declaration 0x2519480
    ~Allocator();
    // XP2 declaration 0x2519440
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25195f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDealEnacted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDealEnacted> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > > &);
    // XP2 declaration 0x25bdb90
    void Allocator<GameEffects::Requirements::PlayerDeclaredWar>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > > &);
    // XP2 declaration 0x25bdbe0
    ~Allocator();
    // XP2 declaration 0x25bdba0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25bdd50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDeclaredWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDeclaredWar> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > > &);
    // XP2 declaration 0x2519c70
    void Allocator<GameEffects::Requirements::PlayerDefaultDefeat>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > > &);
    // XP2 declaration 0x2519cc0
    ~Allocator();
    // XP2 declaration 0x2519c80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2519e30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDefaultDefeat, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDefaultDefeat> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > > &);
    // XP2 declaration 0x262eb60
    void Allocator<GameEffects::Requirements::PlayerDiploVPLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > > &);
    // XP2 declaration 0x262ebb0
    ~Allocator();
    // XP2 declaration 0x262eb70
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x262ed20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDiploVPLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDiploVPLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
