#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::CityPlotYields> {
public:
    /* template argument T = GameEffects::Collections::CityPlotYields */
    using pointer = GameEffects::Collections::CityPlotYields *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > >;
    // XP2 declaration 0x245c050
    Allocator();
    // XP2 declaration 0x245c350
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> &);
    // XP2 declaration 0x245c170
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::CityPlotYields *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::CityPlotYields>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::CityGrantHero> {
public:
    /* template argument T = GameEffects::Effects::CityGrantHero */
    using pointer = GameEffects::Effects::CityGrantHero *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > >;
    // XP2 declaration 0x24d1d60
    Allocator();
    // XP2 declaration 0x24d1eb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> &);
    // XP2 declaration 0x24d1fa0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::CityGrantHero *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::CityGrantHero>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> {
public:
    /* template argument T = GameEffects::Effects::CityGrantRandomResourceProduct */
    using pointer = GameEffects::Effects::CityGrantRandomResourceProduct *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > >;
    // XP2 declaration 0x24d22c0
    Allocator();
    // XP2 declaration 0x24d2410
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> &);
    // XP2 declaration 0x24d2500
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::CityGrantRandomResourceProduct *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::CityGrantRandomResourceProduct>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> {
public:
    /* template argument T = GameEffects::Effects::CityLevyUnitsInTerritory */
    using pointer = GameEffects::Effects::CityLevyUnitsInTerritory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > >;
    // XP2 declaration 0x24d2820
    Allocator();
    // XP2 declaration 0x24d2980
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> &);
    // XP2 declaration 0x24d2860
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::CityLevyUnitsInTerritory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::CityLevyUnitsInTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityFollowsPantheon>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityFollowsReligion> {
public:
    /* template argument T = GameEffects::Requirements::CityFollowsReligion */
    using pointer = GameEffects::Requirements::CityFollowsReligion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > >;
    // XP2 declaration 0x24fea00
    Allocator();
    // XP2 declaration 0x24fec20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> &);
    // XP2 declaration 0x24fed10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityFollowsReligion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityFollowsReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasAnyWonder> {
public:
    /* template argument T = GameEffects::Requirements::CityHasAnyWonder */
    using pointer = GameEffects::Requirements::CityHasAnyWonder *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > >;
    // XP2 declaration 0x24ff230
    Allocator();
    // XP2 declaration 0x24ff460
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> &);
    // XP2 declaration 0x24ff550
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasAnyWonder *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasAnyWonder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasBuilding> {
public:
    /* template argument T = GameEffects::Requirements::CityHasBuilding */
    using pointer = GameEffects::Requirements::CityHasBuilding *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > >;
    // XP2 declaration 0x24ffc60
    Allocator();
    // XP2 declaration 0x24ffe90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> &);
    // XP2 declaration 0x24fff80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasBuilding *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasBuilding>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasBuildingTier> {
public:
    /* template argument T = GameEffects::Requirements::CityHasBuildingTier */
    using pointer = GameEffects::Requirements::CityHasBuildingTier *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > >;
    // XP2 declaration 0x262bf70
    Allocator();
    // XP2 declaration 0x262c1a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> &);
    // XP2 declaration 0x262bfb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasBuildingTier *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasBuildingTier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasCounterspy> {
public:
    /* template argument T = GameEffects::Requirements::CityHasCounterspy */
    using pointer = GameEffects::Requirements::CityHasCounterspy *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > >;
    // XP2 declaration 0x25004c0
    Allocator();
    // XP2 declaration 0x25006f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> &);
    // XP2 declaration 0x25007e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasCounterspy *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasCounterspy>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasDistrict> {
public:
    /* template argument T = GameEffects::Requirements::CityHasDistrict */
    using pointer = GameEffects::Requirements::CityHasDistrict *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > >;
    // XP2 declaration 0x25a6950
    Allocator();
    // XP2 declaration 0x25a6b80
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> &);
    // XP2 declaration 0x25a6c70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasDistrict *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasFeature> {
public:
    /* template argument T = GameEffects::Requirements::CityHasFeature */
    using pointer = GameEffects::Requirements::CityHasFeature *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > >;
    // XP2 declaration 0x2500cf0
    Allocator();
    // XP2 declaration 0x2500f30
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> &);
    // XP2 declaration 0x2501020
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasFeature *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasFeature>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasFullLoyalty> {
public:
    /* template argument T = GameEffects::Requirements::CityHasFullLoyalty */
    using pointer = GameEffects::Requirements::CityHasFullLoyalty *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > >;
    // XP2 declaration 0x25a71c0
    Allocator();
    // XP2 declaration 0x25a73c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> &);
    // XP2 declaration 0x25a71d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasFullLoyalty *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasFullLoyalty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasGarrisonUnit> {
public:
    /* template argument T = GameEffects::Requirements::CityHasGarrisonUnit */
    using pointer = GameEffects::Requirements::CityHasGarrisonUnit *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > >;
    // XP2 declaration 0x25a79e0
    Allocator();
    // XP2 declaration 0x25a7c10
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> &);
    // XP2 declaration 0x25a7d00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasGarrisonUnit *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasGarrisonUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasGovernor> {
public:
    /* template argument T = GameEffects::Requirements::CityHasGovernor */
    using pointer = GameEffects::Requirements::CityHasGovernor *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > >;
    // XP2 declaration 0x25a8200
    Allocator();
    // XP2 declaration 0x25a8430
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> &);
    // XP2 declaration 0x25a8520
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasGovernor *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasGovernor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> {
public:
    /* template argument T = GameEffects::Requirements::CityHasGovernorWithXTitles */
    using pointer = GameEffects::Requirements::CityHasGovernorWithXTitles *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > >;
    // XP2 declaration 0x25a8c70
    Allocator();
    // XP2 declaration 0x25a8ea0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> &);
    // XP2 declaration 0x25a8f90
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasGovernorWithXTitles *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> {
public:
    /* template argument T = GameEffects::Requirements::CityHasHighAdjacencyDistrict */
    using pointer = GameEffects::Requirements::CityHasHighAdjacencyDistrict *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > >;
    // XP2 declaration 0x25a96d0
    Allocator();
    // XP2 declaration 0x25a9900
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> &);
    // XP2 declaration 0x25a99f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasHighAdjacencyDistrict *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasNationalPark> {
public:
    /* template argument T = GameEffects::Requirements::CityHasNationalPark */
    using pointer = GameEffects::Requirements::CityHasNationalPark *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > >;
    // XP2 declaration 0x2501990
    Allocator();
    // XP2 declaration 0x2501bb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> &);
    // XP2 declaration 0x2501ca0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasNationalPark *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasNationalPark>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> {
public:
    /* template argument T = GameEffects::Requirements::CityHasResourceTypeImproved */
    using pointer = GameEffects::Requirements::CityHasResourceTypeImproved *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > >;
    // XP2 declaration 0x25023a0
    Allocator();
    // XP2 declaration 0x25025b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> &);
    // XP2 declaration 0x25023e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasResourceTypeImproved *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasResourceTypeImproved>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> {
public:
    /* template argument T = GameEffects::Requirements::CityHasSpecificGovernorPromotion */
    using pointer = GameEffects::Requirements::CityHasSpecificGovernorPromotion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > >;
    // XP2 declaration 0x25a9f00
    Allocator();
    // XP2 declaration 0x25aa120
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> &);
    // XP2 declaration 0x25aa210
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasSpecificGovernorPromotion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasXFeatureType> {
public:
    /* template argument T = GameEffects::Requirements::CityHasXFeatureType */
    using pointer = GameEffects::Requirements::CityHasXFeatureType *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > >;
    // XP2 declaration 0x25aa720
    Allocator();
    // XP2 declaration 0x25aa940
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> &);
    // XP2 declaration 0x25aaa30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasXFeatureType *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasXFeatureType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasXPopulation> {
public:
    /* template argument T = GameEffects::Requirements::CityHasXPopulation */
    using pointer = GameEffects::Requirements::CityHasXPopulation *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > >;
    // XP2 declaration 0x25aaf40
    Allocator();
    // XP2 declaration 0x25ab170
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> &);
    // XP2 declaration 0x25aaf80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasXPopulation *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasXPopulation>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> {
public:
    /* template argument T = GameEffects::Requirements::CityHasXSpecialtyDistricts */
    using pointer = GameEffects::Requirements::CityHasXSpecialtyDistricts *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > >;
    // XP2 declaration 0x25ab760
    Allocator();
    // XP2 declaration 0x25ab9a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> &);
    // XP2 declaration 0x25ab7a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasXSpecialtyDistricts *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasXTerrainType> {
public:
    /* template argument T = GameEffects::Requirements::CityHasXTerrainType */
    using pointer = GameEffects::Requirements::CityHasXTerrainType *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > >;
    // XP2 declaration 0x25abfd0
    Allocator();
    // XP2 declaration 0x25ac200
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> &);
    // XP2 declaration 0x25ac2f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityHasXTerrainType *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityHasXTerrainType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityIsOriginalCapital> {
public:
    /* template argument T = GameEffects::Requirements::CityIsOriginalCapital */
    using pointer = GameEffects::Requirements::CityIsOriginalCapital *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > >;
    // XP2 declaration 0x2502e70
    Allocator();
    // XP2 declaration 0x25030a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> &);
    // XP2 declaration 0x2502eb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityIsOriginalCapital *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityIsOriginalCapital>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> {
public:
    /* template argument T = GameEffects::Requirements::CityIsOwnerCapitalContinent */
    using pointer = GameEffects::Requirements::CityIsOwnerCapitalContinent *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > >;
    // XP2 declaration 0x2503650
    Allocator();
    // XP2 declaration 0x2503870
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> &);
    // XP2 declaration 0x2503960
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityIsOwnerCapitalContinent *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityIsPowered> {
public:
    /* template argument T = GameEffects::Requirements::CityIsPowered */
    using pointer = GameEffects::Requirements::CityIsPowered *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > >;
    // XP2 declaration 0x262c790
    Allocator();
    // XP2 declaration 0x262c9c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> &);
    // XP2 declaration 0x262c7d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityIsPowered *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityIsPowered>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityIsProducingProject> {
public:
    /* template argument T = GameEffects::Requirements::CityIsProducingProject */
    using pointer = GameEffects::Requirements::CityIsProducingProject *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > >;
    // XP2 declaration 0x2503e60
    Allocator();
    // XP2 declaration 0x2504080
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> &);
    // XP2 declaration 0x2504170
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityIsProducingProject *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityIsProducingProject>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityLiberated> {
public:
    /* template argument T = GameEffects::Requirements::CityLiberated */
    using pointer = GameEffects::Requirements::CityLiberated *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > >;
    // XP2 declaration 0x25ac800
    Allocator();
    // XP2 declaration 0x25aca30
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> &);
    // XP2 declaration 0x25ac840
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityLiberated *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityLiberated>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityLocationMatches> {
public:
    /* template argument T = GameEffects::Requirements::CityLocationMatches */
    using pointer = GameEffects::Requirements::CityLocationMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > >;
    // XP2 declaration 0x2504680
    Allocator();
    // XP2 declaration 0x25048a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> &);
    // XP2 declaration 0x2504990
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityLocationMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityLocationMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityOccupied> {
public:
    /* template argument T = GameEffects::Requirements::CityOccupied */
    using pointer = GameEffects::Requirements::CityOccupied *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > >;
    // XP2 declaration 0x25ad010
    Allocator();
    // XP2 declaration 0x25ad250
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> &);
    // XP2 declaration 0x25ad340
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityOccupied *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityOccupied>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityOriginalOwner> {
public:
    /* template argument T = GameEffects::Requirements::CityOriginalOwner */
    using pointer = GameEffects::Requirements::CityOriginalOwner *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > >;
    // XP2 declaration 0x2504e60
    Allocator();
    // XP2 declaration 0x2505090
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> &);
    // XP2 declaration 0x2504ea0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityOriginalOwner *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityOriginalOwner>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> {
public:
    /* template argument T = GameEffects::Requirements::CityOwnerAllyIsAtWar */
    using pointer = GameEffects::Requirements::CityOwnerAllyIsAtWar *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > >;
    // XP2 declaration 0x25ad8b0
    Allocator();
    // XP2 declaration 0x25adad0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> &);
    // XP2 declaration 0x25adbc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityOwnerAllyIsAtWar *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityRazed> {
public:
    /* template argument T = GameEffects::Requirements::CityRazed */
    using pointer = GameEffects::Requirements::CityRazed *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityRazed, GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed> > >;
    // XP2 declaration 0x25ae0d0
    Allocator();
    // XP2 declaration 0x25ae2f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed> &);
    // XP2 declaration 0x25ae3e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityRazed *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityRazed, GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityRazed>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityRazed, GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityRazed, GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityRazed, GameEffects::Memory::Allocator<GameEffects::Requirements::CityRazed> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > > &);
    // XP2 declaration 0x245c310
    void Allocator<GameEffects::Collections::CityPlotYields>(const GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > > &);
    // XP2 declaration 0x245c360
    ~Allocator();
    // XP2 declaration 0x245c320
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x245c4c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::CityPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > > &);
    // XP2 declaration 0x24d1e70
    void Allocator<GameEffects::Effects::CityGrantHero>(const GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > > &);
    // XP2 declaration 0x24d1ed0
    ~Allocator();
    // XP2 declaration 0x24d1e80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24d2000
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantHero, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantHero> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > > &);
    // XP2 declaration 0x24d23d0
    void Allocator<GameEffects::Effects::CityGrantRandomResourceProduct>(const GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > > &);
    // XP2 declaration 0x24d2430
    ~Allocator();
    // XP2 declaration 0x24d23e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24d2560
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::CityGrantRandomResourceProduct, GameEffects::Memory::Allocator<GameEffects::Effects::CityGrantRandomResourceProduct> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > > &);
    // XP2 declaration 0x24d2940
    void Allocator<GameEffects::Effects::CityLevyUnitsInTerritory>(const GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > > &);
    // XP2 declaration 0x24d29a0
    ~Allocator();
    // XP2 declaration 0x24d2950
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24d2ac0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::CityLevyUnitsInTerritory, GameEffects::Memory::Allocator<GameEffects::Effects::CityLevyUnitsInTerritory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > > &);
    // XP2 declaration 0x24fe1d0
    void Allocator<GameEffects::Requirements::CityFollowsPantheon>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > > &);
    // XP2 declaration 0x24fe220
    ~Allocator();
    // XP2 declaration 0x24fe1e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24fe390
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > > &);
    // XP2 declaration 0x24febe0
    void Allocator<GameEffects::Requirements::CityFollowsReligion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > > &);
    // XP2 declaration 0x24fec30
    ~Allocator();
    // XP2 declaration 0x24febf0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24feda0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsReligion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > > &);
    // XP2 declaration 0x24ff420
    void Allocator<GameEffects::Requirements::CityHasAnyWonder>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > > &);
    // XP2 declaration 0x24ff470
    ~Allocator();
    // XP2 declaration 0x24ff430
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ff5f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasAnyWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasAnyWonder> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > > &);
    // XP2 declaration 0x24ffe50
    void Allocator<GameEffects::Requirements::CityHasBuilding>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > > &);
    // XP2 declaration 0x24ffea0
    ~Allocator();
    // XP2 declaration 0x24ffe60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2500050
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuilding> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > > &);
    // XP2 declaration 0x262c160
    void Allocator<GameEffects::Requirements::CityHasBuildingTier>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > > &);
    // XP2 declaration 0x262c1b0
    ~Allocator();
    // XP2 declaration 0x262c170
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x262c320
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasBuildingTier, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasBuildingTier> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > > &);
    // XP2 declaration 0x25006b0
    void Allocator<GameEffects::Requirements::CityHasCounterspy>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > > &);
    // XP2 declaration 0x2500700
    ~Allocator();
    // XP2 declaration 0x25006c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2500880
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasCounterspy, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasCounterspy> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > > &);
    // XP2 declaration 0x25a6b40
    void Allocator<GameEffects::Requirements::CityHasDistrict>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > > &);
    // XP2 declaration 0x25a6b90
    ~Allocator();
    // XP2 declaration 0x25a6b50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a6d50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasDistrict> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > > &);
    // XP2 declaration 0x2500ef0
    void Allocator<GameEffects::Requirements::CityHasFeature>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > > &);
    // XP2 declaration 0x2500f40
    ~Allocator();
    // XP2 declaration 0x2500f00
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2501120
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFeature> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > > &);
    // XP2 declaration 0x25a7380
    void Allocator<GameEffects::Requirements::CityHasFullLoyalty>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > > &);
    // XP2 declaration 0x25a73d0
    ~Allocator();
    // XP2 declaration 0x25a7390
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a7530
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasFullLoyalty, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasFullLoyalty> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > > &);
    // XP2 declaration 0x25a7bd0
    void Allocator<GameEffects::Requirements::CityHasGarrisonUnit>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > > &);
    // XP2 declaration 0x25a7c20
    ~Allocator();
    // XP2 declaration 0x25a7be0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a7d90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGarrisonUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGarrisonUnit> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > > &);
    // XP2 declaration 0x25a83f0
    void Allocator<GameEffects::Requirements::CityHasGovernor>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > > &);
    // XP2 declaration 0x25a8440
    ~Allocator();
    // XP2 declaration 0x25a8400
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a85f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernor, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernor> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > > &);
    // XP2 declaration 0x25a8e60
    void Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > > &);
    // XP2 declaration 0x25a8eb0
    ~Allocator();
    // XP2 declaration 0x25a8e70
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a9060
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasGovernorWithXTitles, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasGovernorWithXTitles> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > > &);
    // XP2 declaration 0x25a98c0
    void Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > > &);
    // XP2 declaration 0x25a9910
    ~Allocator();
    // XP2 declaration 0x25a98d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a9a90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasHighAdjacencyDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasHighAdjacencyDistrict> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > > &);
    // XP2 declaration 0x2501b70
    void Allocator<GameEffects::Requirements::CityHasNationalPark>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > > &);
    // XP2 declaration 0x2501bc0
    ~Allocator();
    // XP2 declaration 0x2501b80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2501d30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasNationalPark> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > > &);
    // XP2 declaration 0x2502570
    void Allocator<GameEffects::Requirements::CityHasResourceTypeImproved>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > > &);
    // XP2 declaration 0x25025c0
    ~Allocator();
    // XP2 declaration 0x2502580
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2502800
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasResourceTypeImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasResourceTypeImproved> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > > &);
    // XP2 declaration 0x25aa0e0
    void Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > > &);
    // XP2 declaration 0x25aa130
    ~Allocator();
    // XP2 declaration 0x25aa0f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25aa2b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasSpecificGovernorPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasSpecificGovernorPromotion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > > &);
    // XP2 declaration 0x25aa900
    void Allocator<GameEffects::Requirements::CityHasXFeatureType>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > > &);
    // XP2 declaration 0x25aa950
    ~Allocator();
    // XP2 declaration 0x25aa910
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25aaad0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXFeatureType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXFeatureType> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > > &);
    // XP2 declaration 0x25ab130
    void Allocator<GameEffects::Requirements::CityHasXPopulation>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > > &);
    // XP2 declaration 0x25ab180
    ~Allocator();
    // XP2 declaration 0x25ab140
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ab2e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXPopulation, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXPopulation> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > > &);
    // XP2 declaration 0x25ab960
    void Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > > &);
    // XP2 declaration 0x25ab9b0
    ~Allocator();
    // XP2 declaration 0x25ab970
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25abb60
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXSpecialtyDistricts, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXSpecialtyDistricts> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > > &);
    // XP2 declaration 0x25ac1c0
    void Allocator<GameEffects::Requirements::CityHasXTerrainType>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > > &);
    // XP2 declaration 0x25ac210
    ~Allocator();
    // XP2 declaration 0x25ac1d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ac390
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityHasXTerrainType, GameEffects::Memory::Allocator<GameEffects::Requirements::CityHasXTerrainType> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > > &);
    // XP2 declaration 0x2503060
    void Allocator<GameEffects::Requirements::CityIsOriginalCapital>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > > &);
    // XP2 declaration 0x25030b0
    ~Allocator();
    // XP2 declaration 0x2503070
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25031e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOriginalCapital, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOriginalCapital> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > > &);
    // XP2 declaration 0x2503830
    void Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > > &);
    // XP2 declaration 0x2503880
    ~Allocator();
    // XP2 declaration 0x2503840
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25039f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsOwnerCapitalContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsOwnerCapitalContinent> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > > &);
    // XP2 declaration 0x262c980
    void Allocator<GameEffects::Requirements::CityIsPowered>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > > &);
    // XP2 declaration 0x262c9d0
    ~Allocator();
    // XP2 declaration 0x262c990
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x262cb30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsPowered, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsPowered> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > > &);
    // XP2 declaration 0x2504040
    void Allocator<GameEffects::Requirements::CityIsProducingProject>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > > &);
    // XP2 declaration 0x2504090
    ~Allocator();
    // XP2 declaration 0x2504050
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2504200
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityIsProducingProject, GameEffects::Memory::Allocator<GameEffects::Requirements::CityIsProducingProject> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > > &);
    // XP2 declaration 0x25ac9f0
    void Allocator<GameEffects::Requirements::CityLiberated>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > > &);
    // XP2 declaration 0x25aca40
    ~Allocator();
    // XP2 declaration 0x25aca00
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25acba0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLiberated, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLiberated> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > > &);
    // XP2 declaration 0x2504860
    void Allocator<GameEffects::Requirements::CityLocationMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > > &);
    // XP2 declaration 0x25048b0
    ~Allocator();
    // XP2 declaration 0x2504870
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25049f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityLocationMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::CityLocationMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > > &);
    // XP2 declaration 0x25ad210
    void Allocator<GameEffects::Requirements::CityOccupied>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > > &);
    // XP2 declaration 0x25ad260
    ~Allocator();
    // XP2 declaration 0x25ad220
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ad440
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOccupied> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > > &);
    // XP2 declaration 0x2505050
    void Allocator<GameEffects::Requirements::CityOriginalOwner>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > > &);
    // XP2 declaration 0x25050a0
    ~Allocator();
    // XP2 declaration 0x2505060
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25051d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOriginalOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOriginalOwner> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > > &);
    // XP2 declaration 0x25ada90
    void Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > > &);
    // XP2 declaration 0x25adae0
    ~Allocator();
    // XP2 declaration 0x25adaa0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25adc60
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityOwnerAllyIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::CityOwnerAllyIsAtWar> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
