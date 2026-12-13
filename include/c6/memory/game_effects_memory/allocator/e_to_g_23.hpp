#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyDistricts> {
public:
    /* template argument T = GameEffects::Collections::EmergencyDistricts */
    using pointer = GameEffects::Collections::EmergencyDistricts *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > >;
    // XP2 declaration 0x25688b0
    Allocator();
    // XP2 declaration 0x2568ba0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> &);
    // XP2 declaration 0x2568c90
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::EmergencyDistricts *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyPlayers> {
public:
    /* template argument T = GameEffects::Collections::EmergencyPlayers */
    using pointer = GameEffects::Collections::EmergencyPlayers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > >;
    // XP2 declaration 0x2569180
    Allocator();
    // XP2 declaration 0x2569470
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> &);
    // XP2 declaration 0x2569560
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::EmergencyPlayers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyPlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyTradeRoutes> {
public:
    /* template argument T = GameEffects::Collections::EmergencyTradeRoutes */
    using pointer = GameEffects::Collections::EmergencyTradeRoutes *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > >;
    // XP2 declaration 0x2569a50
    Allocator();
    // XP2 declaration 0x2569d70
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> &);
    // XP2 declaration 0x2569b70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::EmergencyTradeRoutes *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyTradeRoutes>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyUnits> {
public:
    /* template argument T = GameEffects::Collections::EmergencyUnits */
    using pointer = GameEffects::Collections::EmergencyUnits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > >;
    // XP2 declaration 0x256a3a0
    Allocator();
    // XP2 declaration 0x256a690
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> &);
    // XP2 declaration 0x256a780
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::EmergencyUnits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> {
public:
    /* template argument T = GameEffects::Effects::EnableBuildingFaithPurchase */
    using pointer = GameEffects::Effects::EnableBuildingFaithPurchase *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > >;
    // XP2 declaration 0x24e01e0
    Allocator();
    // XP2 declaration 0x24e0330
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> &);
    // XP2 declaration 0x24e0420
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::EnableBuildingFaithPurchase *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::EnableBuildingFaithPurchase>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> {
public:
    /* template argument T = GameEffects::Effects::EnableSpecificBuildingFaithPurchase */
    using pointer = GameEffects::Effects::EnableSpecificBuildingFaithPurchase *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > >;
    // XP2 declaration 0x24e0740
    Allocator();
    // XP2 declaration 0x24e08a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> &);
    // XP2 declaration 0x24e0780
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::EnableSpecificBuildingFaithPurchase *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::EnableUnitFaithPurchase> {
public:
    /* template argument T = GameEffects::Effects::EnableUnitFaithPurchase */
    using pointer = GameEffects::Effects::EnableUnitFaithPurchase *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > >;
    // XP2 declaration 0x24e0ca0
    Allocator();
    // XP2 declaration 0x24e0df0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> &);
    // XP2 declaration 0x24e0ce0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::EnableUnitFaithPurchase *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::EnableUnitFaithPurchase>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::ExploreEntireMap> {
public:
    /* template argument T = GameEffects::Effects::ExploreEntireMap */
    using pointer = GameEffects::Effects::ExploreEntireMap *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > >;
    // XP2 declaration 0x24e11f0
    Allocator();
    // XP2 declaration 0x24e1340
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> &);
    // XP2 declaration 0x24e1430
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::ExploreEntireMap *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::ExploreEntireMap>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::FeatureAdjacency> {
public:
    /* template argument T = GameEffects::Effects::FeatureAdjacency */
    using pointer = GameEffects::Effects::FeatureAdjacency *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > >;
    // XP2 declaration 0x259ec30
    Allocator();
    // XP2 declaration 0x259edd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> &);
    // XP2 declaration 0x259ec70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::FeatureAdjacency *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::FeatureAdjacency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> {
public:
    /* template argument T = GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity */
    using pointer = GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > >;
    // XP2 declaration 0x261d810
    Allocator();
    // XP2 declaration 0x261d960
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> &);
    // XP2 declaration 0x261da50
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> {
public:
    /* template argument T = GameEffects::Effects::GoldenAgeTradeRouteCapacity */
    using pointer = GameEffects::Effects::GoldenAgeTradeRouteCapacity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > >;
    // XP2 declaration 0x261dd70
    Allocator();
    // XP2 declaration 0x261dec0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> &);
    // XP2 declaration 0x261dfb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GoldenAgeTradeRouteCapacity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> {
public:
    /* template argument T = GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport */
    using pointer = GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > >;
    // XP2 declaration 0x259f1e0
    Allocator();
    // XP2 declaration 0x259f330
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> &);
    // XP2 declaration 0x259f420
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> {
public:
    /* template argument T = GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport */
    using pointer = GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > >;
    // XP2 declaration 0x261e2b0
    Allocator();
    // XP2 declaration 0x261e410
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> &);
    // XP2 declaration 0x261e2f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> {
public:
    /* template argument T = GameEffects::Effects::GovernorAdjustCityTokensGranted */
    using pointer = GameEffects::Effects::GovernorAdjustCityTokensGranted *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > >;
    // XP2 declaration 0x259f740
    Allocator();
    // XP2 declaration 0x259f890
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> &);
    // XP2 declaration 0x259f980
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GovernorAdjustCityTokensGranted *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> {
public:
    /* template argument T = GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier */
    using pointer = GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > >;
    // XP2 declaration 0x259fca0
    Allocator();
    // XP2 declaration 0x259fdf0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> &);
    // XP2 declaration 0x259fee0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> {
public:
    /* template argument T = GameEffects::Effects::GovernorAdjustIdentityPerTitle */
    using pointer = GameEffects::Effects::GovernorAdjustIdentityPerTitle *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > >;
    // XP2 declaration 0x25a0200
    Allocator();
    // XP2 declaration 0x25a0350
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> &);
    // XP2 declaration 0x25a0440
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GovernorAdjustIdentityPerTitle *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantAbility> {
public:
    /* template argument T = GameEffects::Effects::GrantAbility */
    using pointer = GameEffects::Effects::GrantAbility *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > >;
    // XP2 declaration 0x24e1750
    Allocator();
    // XP2 declaration 0x24e18b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> &);
    // XP2 declaration 0x24e1790
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantAbility *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantAbility>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Game>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Game> {
public:
    /* template argument T = GameEffects::Objects::Game */
    using pointer = GameEffects::Objects::Game *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > >;
    // XP2 declaration 0x26217a0
    Allocator();
    // XP2 declaration 0x2621970
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Game> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Game> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::Game> &);
    // XP2 declaration 0x2621a60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Game>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::Game *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Game>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Game>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Governor>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Governor> {
public:
    /* template argument T = GameEffects::Objects::Governor */
    using pointer = GameEffects::Objects::Governor *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > >;
    // XP2 declaration 0x26226f0
    Allocator();
    // XP2 declaration 0x26228c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Governor> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Governor> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::Governor> &);
    // XP2 declaration 0x26229b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Governor>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::Governor *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Governor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Governor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::EraIs> {
public:
    /* template argument T = GameEffects::Requirements::EraIs */
    using pointer = GameEffects::Requirements::EraIs *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > >;
    // XP2 declaration 0x250c860
    Allocator();
    // XP2 declaration 0x250ca80
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> &);
    // XP2 declaration 0x250cb70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::EraIs *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::EraIs>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::EspionageIntrusionDetected> {
public:
    /* template argument T = GameEffects::Requirements::EspionageIntrusionDetected */
    using pointer = GameEffects::Requirements::EspionageIntrusionDetected *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > >;
    // XP2 declaration 0x250d080
    Allocator();
    // XP2 declaration 0x250d2b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> &);
    // XP2 declaration 0x250d0c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::EspionageIntrusionDetected *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::EspionageIntrusionDetected>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::FoundedNoReligion> {
public:
    /* template argument T = GameEffects::Requirements::FoundedNoReligion */
    using pointer = GameEffects::Requirements::FoundedNoReligion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > >;
    // XP2 declaration 0x250d890
    Allocator();
    // XP2 declaration 0x250dac0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> &);
    // XP2 declaration 0x250d8d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::FoundedNoReligion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::FoundedNoReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::FriendlyCityOccupied> {
public:
    /* template argument T = GameEffects::Requirements::FriendlyCityOccupied */
    using pointer = GameEffects::Requirements::FriendlyCityOccupied *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > >;
    // XP2 declaration 0x250e0a0
    Allocator();
    // XP2 declaration 0x250e2d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> &);
    // XP2 declaration 0x250e0e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::FriendlyCityOccupied *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::FriendlyCityOccupied>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> {
public:
    /* template argument T = GameEffects::Requirements::GameClimateLevelAtLeast */
    using pointer = GameEffects::Requirements::GameClimateLevelAtLeast *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > >;
    // XP2 declaration 0x262e170
    Allocator();
    // XP2 declaration 0x262e390
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> &);
    // XP2 declaration 0x262e480
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GameClimateLevelAtLeast *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameClimateLevelAtLeast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameEraAtLeast> {
public:
    /* template argument T = GameEffects::Requirements::GameEraAtLeast */
    using pointer = GameEffects::Requirements::GameEraAtLeast *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > >;
    // XP2 declaration 0x250e8b0
    Allocator();
    // XP2 declaration 0x250ead0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> &);
    // XP2 declaration 0x250ebc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GameEraAtLeast *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameEraAtLeast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> {
public:
    /* template argument T = GameEffects::Requirements::GameEraAtLeastExpansion */
    using pointer = GameEffects::Requirements::GameEraAtLeastExpansion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > >;
    // XP2 declaration 0x25b2210
    Allocator();
    // XP2 declaration 0x25b2440
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> &);
    // XP2 declaration 0x25b2250
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GameEraAtLeastExpansion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameEraAtLeastExpansion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameEraAtMostExpansion> {
public:
    /* template argument T = GameEffects::Requirements::GameEraAtMostExpansion */
    using pointer = GameEffects::Requirements::GameEraAtMostExpansion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > >;
    // XP2 declaration 0x25b2a20
    Allocator();
    // XP2 declaration 0x25b2c40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> &);
    // XP2 declaration 0x25b2d30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GameEraAtMostExpansion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameEraAtMostExpansion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameEraIs> {
public:
    /* template argument T = GameEffects::Requirements::GameEraIs */
    using pointer = GameEffects::Requirements::GameEraIs *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > >;
    // XP2 declaration 0x25b3230
    Allocator();
    // XP2 declaration 0x25b3460
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> &);
    // XP2 declaration 0x25b3270
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GameEraIs *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameEraIs>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> {
public:
    /* template argument T = GameEffects::Requirements::GameHasCivilizationOrLeaderTrait */
    using pointer = GameEffects::Requirements::GameHasCivilizationOrLeaderTrait *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > >;
    // XP2 declaration 0x25b3a40
    Allocator();
    // XP2 declaration 0x25b3c50
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> &);
    // XP2 declaration 0x25b3d40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GameHasCivilizationOrLeaderTrait *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameIsMultiplayer> {
public:
    /* template argument T = GameEffects::Requirements::GameIsMultiplayer */
    using pointer = GameEffects::Requirements::GameIsMultiplayer *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > >;
    // XP2 declaration 0x250f2d0
    Allocator();
    // XP2 declaration 0x250f4f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> &);
    // XP2 declaration 0x250f5e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GameIsMultiplayer *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameIsMultiplayer>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameTurnAtLeast> {
public:
    /* template argument T = GameEffects::Requirements::GameTurnAtLeast */
    using pointer = GameEffects::Requirements::GameTurnAtLeast *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > >;
    // XP2 declaration 0x250fab0
    Allocator();
    // XP2 declaration 0x250fce0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> &);
    // XP2 declaration 0x250faf0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GameTurnAtLeast *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameTurnAtLeast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameTurnMaxReached> {
public:
    /* template argument T = GameEffects::Requirements::GameTurnMaxReached */
    using pointer = GameEffects::Requirements::GameTurnMaxReached *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > >;
    // XP2 declaration 0x25102c0
    Allocator();
    // XP2 declaration 0x25104f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> &);
    // XP2 declaration 0x2510300
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GameTurnMaxReached *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameTurnMaxReached>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameVictoryEnabled> {
public:
    /* template argument T = GameEffects::Requirements::GameVictoryEnabled */
    using pointer = GameEffects::Requirements::GameVictoryEnabled *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > >;
    // XP2 declaration 0x2510ad0
    Allocator();
    // XP2 declaration 0x2510cf0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> &);
    // XP2 declaration 0x2510de0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GameVictoryEnabled *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GameVictoryEnabled>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > > &);
    // XP2 declaration 0x2568290
    void Allocator<GameEffects::Collections::EmergencyCombats>(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > > &);
    // XP2 declaration 0x25682e0
    ~Allocator();
    // XP2 declaration 0x25682a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2568460
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > > &);
    // XP2 declaration 0x2568b60
    void Allocator<GameEffects::Collections::EmergencyDistricts>(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > > &);
    // XP2 declaration 0x2568bb0
    ~Allocator();
    // XP2 declaration 0x2568b70
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2568d30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > > &);
    // XP2 declaration 0x2569430
    void Allocator<GameEffects::Collections::EmergencyPlayers>(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > > &);
    // XP2 declaration 0x2569480
    ~Allocator();
    // XP2 declaration 0x2569440
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2569600
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > > &);
    // XP2 declaration 0x2569d30
    void Allocator<GameEffects::Collections::EmergencyTradeRoutes>(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > > &);
    // XP2 declaration 0x2569d80
    ~Allocator();
    // XP2 declaration 0x2569d40
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2569f50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > > &);
    // XP2 declaration 0x256a650
    void Allocator<GameEffects::Collections::EmergencyUnits>(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > > &);
    // XP2 declaration 0x256a6a0
    ~Allocator();
    // XP2 declaration 0x256a660
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x256a820
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyUnits, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > > &);
    // XP2 declaration 0x24e02f0
    void Allocator<GameEffects::Effects::EnableBuildingFaithPurchase>(const GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > > &);
    // XP2 declaration 0x24e0350
    ~Allocator();
    // XP2 declaration 0x24e0300
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24e0480
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableBuildingFaithPurchase> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > > &);
    // XP2 declaration 0x24e0860
    void Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase>(const GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > > &);
    // XP2 declaration 0x24e08c0
    ~Allocator();
    // XP2 declaration 0x24e0870
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24e09e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableSpecificBuildingFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableSpecificBuildingFaithPurchase> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > > &);
    // XP2 declaration 0x24e0dc0
    void Allocator<GameEffects::Effects::EnableUnitFaithPurchase>(const GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > > &);
    // XP2 declaration 0x24e0e10
    ~Allocator();
    // XP2 declaration 0x24e0dd0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24e0f50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::EnableUnitFaithPurchase, GameEffects::Memory::Allocator<GameEffects::Effects::EnableUnitFaithPurchase> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > > &);
    // XP2 declaration 0x24e1300
    void Allocator<GameEffects::Effects::ExploreEntireMap>(const GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > > &);
    // XP2 declaration 0x24e1360
    ~Allocator();
    // XP2 declaration 0x24e1310
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24e1490
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::ExploreEntireMap, GameEffects::Memory::Allocator<GameEffects::Effects::ExploreEntireMap> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > > &);
    // XP2 declaration 0x259ed90
    void Allocator<GameEffects::Effects::FeatureAdjacency>(const GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > > &);
    // XP2 declaration 0x259edf0
    ~Allocator();
    // XP2 declaration 0x259eda0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259ef40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::FeatureAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::FeatureAdjacency> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > > &);
    // XP2 declaration 0x261d920
    void Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity>(const GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > > &);
    // XP2 declaration 0x261d980
    ~Allocator();
    // XP2 declaration 0x261d930
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x261dab0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > > &);
    // XP2 declaration 0x261de80
    void Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity>(const GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > > &);
    // XP2 declaration 0x261dee0
    ~Allocator();
    // XP2 declaration 0x261de90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x261e010
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GoldenAgeTradeRouteCapacity, GameEffects::Memory::Allocator<GameEffects::Effects::GoldenAgeTradeRouteCapacity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > > &);
    // XP2 declaration 0x259f2f0
    void Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport>(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > > &);
    // XP2 declaration 0x259f350
    ~Allocator();
    // XP2 declaration 0x259f300
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259f480
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > > &);
    // XP2 declaration 0x261e3d0
    void Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport>(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > > &);
    // XP2 declaration 0x261e430
    ~Allocator();
    // XP2 declaration 0x261e3e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x261e550
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > > &);
    // XP2 declaration 0x259f850
    void Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted>(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > > &);
    // XP2 declaration 0x259f8b0
    ~Allocator();
    // XP2 declaration 0x259f860
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259f9e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGranted> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > > &);
    // XP2 declaration 0x259fdb0
    void Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier>(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > > &);
    // XP2 declaration 0x259fe10
    ~Allocator();
    // XP2 declaration 0x259fdc0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259ff40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > > &);
    // XP2 declaration 0x25a0310
    void Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle>(const GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > > &);
    // XP2 declaration 0x25a0370
    ~Allocator();
    // XP2 declaration 0x25a0320
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a04a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Memory::Allocator<GameEffects::Effects::GovernorAdjustIdentityPerTitle> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > > &);
    // XP2 declaration 0x24e1870
    void Allocator<GameEffects::Effects::GrantAbility>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > > &);
    // XP2 declaration 0x24e18d0
    ~Allocator();
    // XP2 declaration 0x24e1880
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24e19f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantAbility> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > > &);
    // XP2 declaration 0x2621930
    void Allocator<GameEffects::Objects::Game>(const GameEffects::Memory::Allocator<GameEffects::Objects::Game> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > > &);
    // XP2 declaration 0x2621980
    ~Allocator();
    // XP2 declaration 0x2621940
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2621aa0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Game, GameEffects::Memory::Allocator<GameEffects::Objects::Game> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > > &);
    // XP2 declaration 0x2622880
    void Allocator<GameEffects::Objects::Governor>(const GameEffects::Memory::Allocator<GameEffects::Objects::Governor> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > > &);
    // XP2 declaration 0x26228d0
    ~Allocator();
    // XP2 declaration 0x2622890
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x26229f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Governor, GameEffects::Memory::Allocator<GameEffects::Objects::Governor> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > > &);
    // XP2 declaration 0x250ca40
    void Allocator<GameEffects::Requirements::EraIs>(const GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > > &);
    // XP2 declaration 0x250ca90
    ~Allocator();
    // XP2 declaration 0x250ca50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x250cc10
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::EraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::EraIs> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > > &);
    // XP2 declaration 0x250d270
    void Allocator<GameEffects::Requirements::EspionageIntrusionDetected>(const GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > > &);
    // XP2 declaration 0x250d2c0
    ~Allocator();
    // XP2 declaration 0x250d280
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x250d420
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::EspionageIntrusionDetected, GameEffects::Memory::Allocator<GameEffects::Requirements::EspionageIntrusionDetected> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > > &);
    // XP2 declaration 0x250da80
    void Allocator<GameEffects::Requirements::FoundedNoReligion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > > &);
    // XP2 declaration 0x250dad0
    ~Allocator();
    // XP2 declaration 0x250da90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x250dc30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::FoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::FoundedNoReligion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > > &);
    // XP2 declaration 0x250e290
    void Allocator<GameEffects::Requirements::FriendlyCityOccupied>(const GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > > &);
    // XP2 declaration 0x250e2e0
    ~Allocator();
    // XP2 declaration 0x250e2a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x250e440
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::FriendlyCityOccupied, GameEffects::Memory::Allocator<GameEffects::Requirements::FriendlyCityOccupied> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > > &);
    // XP2 declaration 0x262e350
    void Allocator<GameEffects::Requirements::GameClimateLevelAtLeast>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > > &);
    // XP2 declaration 0x262e3a0
    ~Allocator();
    // XP2 declaration 0x262e360
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x262e510
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameClimateLevelAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameClimateLevelAtLeast> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > > &);
    // XP2 declaration 0x250ea90
    void Allocator<GameEffects::Requirements::GameEraAtLeast>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > > &);
    // XP2 declaration 0x250eae0
    ~Allocator();
    // XP2 declaration 0x250eaa0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x250ec50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeast> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > > &);
    // XP2 declaration 0x25b2400
    void Allocator<GameEffects::Requirements::GameEraAtLeastExpansion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > > &);
    // XP2 declaration 0x25b2450
    ~Allocator();
    // XP2 declaration 0x25b2410
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b25b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtLeastExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtLeastExpansion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > > &);
    // XP2 declaration 0x25b2c00
    void Allocator<GameEffects::Requirements::GameEraAtMostExpansion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > > &);
    // XP2 declaration 0x25b2c50
    ~Allocator();
    // XP2 declaration 0x25b2c10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b2dc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraAtMostExpansion, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraAtMostExpansion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > > &);
    // XP2 declaration 0x25b3420
    void Allocator<GameEffects::Requirements::GameEraIs>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > > &);
    // XP2 declaration 0x25b3470
    ~Allocator();
    // XP2 declaration 0x25b3430
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b35d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameEraIs, GameEffects::Memory::Allocator<GameEffects::Requirements::GameEraIs> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > > &);
    // XP2 declaration 0x25b3c10
    void Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > > &);
    // XP2 declaration 0x25b3c60
    ~Allocator();
    // XP2 declaration 0x25b3c20
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b3da0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > > &);
    // XP2 declaration 0x250f4b0
    void Allocator<GameEffects::Requirements::GameIsMultiplayer>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > > &);
    // XP2 declaration 0x250f500
    ~Allocator();
    // XP2 declaration 0x250f4c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x250f640
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameIsMultiplayer, GameEffects::Memory::Allocator<GameEffects::Requirements::GameIsMultiplayer> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > > &);
    // XP2 declaration 0x250fca0
    void Allocator<GameEffects::Requirements::GameTurnAtLeast>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > > &);
    // XP2 declaration 0x250fcf0
    ~Allocator();
    // XP2 declaration 0x250fcb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x250fe50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnAtLeast> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > > &);
    // XP2 declaration 0x25104b0
    void Allocator<GameEffects::Requirements::GameTurnMaxReached>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > > &);
    // XP2 declaration 0x2510500
    ~Allocator();
    // XP2 declaration 0x25104c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2510660
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameTurnMaxReached, GameEffects::Memory::Allocator<GameEffects::Requirements::GameTurnMaxReached> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > > &);
    // XP2 declaration 0x2510cb0
    void Allocator<GameEffects::Requirements::GameVictoryEnabled>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > > &);
    // XP2 declaration 0x2510d00
    ~Allocator();
    // XP2 declaration 0x2510cc0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2510e40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GameVictoryEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::GameVictoryEnabled> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
