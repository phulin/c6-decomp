#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllTeams> {
public:
    /* template argument T = GameEffects::Collections::AllTeams */
    using pointer = GameEffects::Collections::AllTeams *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > >;
    // XP2 declaration 0x245a230
    Allocator();
    // XP2 declaration 0x245a540
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> &);
    // XP2 declaration 0x245a350
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllTeams *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllTeams>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllUnitDeaths> {
public:
    /* template argument T = GameEffects::Collections::AllUnitDeaths */
    using pointer = GameEffects::Collections::AllUnitDeaths *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > >;
    // XP2 declaration 0x245abf0
    Allocator();
    // XP2 declaration 0x245aef0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> &);
    // XP2 declaration 0x245ad10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllUnitDeaths *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllUnitDeaths>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamUnits> {
public:
    /* template argument T = GameEffects::Collections::TeamUnits */
    using pointer = GameEffects::Collections::TeamUnits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > >;
    // XP2 declaration 0x2467290
    Allocator();
    // XP2 declaration 0x2467580
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> &);
    // XP2 declaration 0x2467670
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::TeamUnits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::UnitCombat> {
public:
    /* template argument T = GameEffects::Collections::UnitCombat */
    using pointer = GameEffects::Collections::UnitCombat *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > >;
    // XP2 declaration 0x2467b60
    Allocator();
    // XP2 declaration 0x2467e60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> &);
    // XP2 declaration 0x2467c80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::UnitCombat *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::UnitCombat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TerrainAdjacency> {
public:
    /* template argument T = GameEffects::Effects::TerrainAdjacency */
    using pointer = GameEffects::Effects::TerrainAdjacency *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > >;
    // XP2 declaration 0x25a3300
    Allocator();
    // XP2 declaration 0x25a3490
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> &);
    // XP2 declaration 0x25a3590
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::TerrainAdjacency *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TerrainAdjacency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TradeRouteCancel> {
public:
    /* template argument T = GameEffects::Effects::TradeRouteCancel */
    using pointer = GameEffects::Effects::TradeRouteCancel *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > >;
    // XP2 declaration 0x25a38b0
    Allocator();
    // XP2 declaration 0x25a3a00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> &);
    // XP2 declaration 0x25a3af0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::TradeRouteCancel *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TradeRouteCancel>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TradeRouteDisable> {
public:
    /* template argument T = GameEffects::Effects::TradeRouteDisable */
    using pointer = GameEffects::Effects::TradeRouteDisable *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > >;
    // XP2 declaration 0x26214f0
    Allocator();
    // XP2 declaration 0x2621640
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> &);
    // XP2 declaration 0x2621730
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::TradeRouteDisable *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TradeRouteDisable>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> {
public:
    /* template argument T = GameEffects::Effects::TreatCapitalAsHolyCity */
    using pointer = GameEffects::Effects::TreatCapitalAsHolyCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > >;
    // XP2 declaration 0x24fab00
    Allocator();
    // XP2 declaration 0x24fac60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> &);
    // XP2 declaration 0x24fab40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::TreatCapitalAsHolyCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TreatCapitalAsHolyCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> {
public:
    /* template argument T = GameEffects::Effects::TreatHolySiteAsHolyCity */
    using pointer = GameEffects::Effects::TreatHolySiteAsHolyCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > >;
    // XP2 declaration 0x25a3e30
    Allocator();
    // XP2 declaration 0x25a3f90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> &);
    // XP2 declaration 0x25a3e70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::TreatHolySiteAsHolyCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TriggerGameMechanic> {
public:
    /* template argument T = GameEffects::Effects::TriggerGameMechanic */
    using pointer = GameEffects::Effects::TriggerGameMechanic *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > >;
    // XP2 declaration 0x24fb060
    Allocator();
    // XP2 declaration 0x24fb1e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> &);
    // XP2 declaration 0x24fb2e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::TriggerGameMechanic *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::TriggerGameMechanic>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::TradeRoute> {
public:
    /* template argument T = GameEffects::Objects::TradeRoute */
    using pointer = GameEffects::Objects::TradeRoute *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > >;
    // XP2 declaration 0x2621dd0
    Allocator();
    // XP2 declaration 0x2621f90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> &);
    // XP2 declaration 0x2622080
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::TradeRoute *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::TradeRoute>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::UnitDeath> {
public:
    /* template argument T = GameEffects::Objects::UnitDeath */
    using pointer = GameEffects::Objects::UnitDeath *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > >;
    // XP2 declaration 0x2624e00
    Allocator();
    // XP2 declaration 0x2624fe0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> &);
    // XP2 declaration 0x2624e10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::UnitDeath *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::UnitDeath>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll>
namespace GameEffects::Memory {
struct Allocator<GameEffects::RequirementSets::TestAll> {
public:
    /* template argument T = GameEffects::RequirementSets::TestAll */
    using pointer = GameEffects::RequirementSets::TestAll *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > >;
    // XP2 declaration 0x244d170
    Allocator();
    // XP2 declaration 0x244d3a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> & operator=(const GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> &);
    // XP2 declaration 0x244d490
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::RequirementSets::TestAll *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll>::rebind<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::RequirementSets::TestAll>::rebind<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny>
namespace GameEffects::Memory {
struct Allocator<GameEffects::RequirementSets::TestAny> {
public:
    /* template argument T = GameEffects::RequirementSets::TestAny */
    using pointer = GameEffects::RequirementSets::TestAny *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > >;
    // XP2 declaration 0x244d780
    Allocator();
    // XP2 declaration 0x244d9c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> & operator=(const GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> &);
    // XP2 declaration 0x244d7c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::RequirementSets::TestAny *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny>::rebind<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::RequirementSets::TestAny>::rebind<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TouristsExceedStaycationers> {
public:
    /* template argument T = GameEffects::Requirements::TouristsExceedStaycationers */
    using pointer = GameEffects::Requirements::TouristsExceedStaycationers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > >;
    // XP2 declaration 0x2554960
    Allocator();
    // XP2 declaration 0x2554b90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> &);
    // XP2 declaration 0x25549a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TouristsExceedStaycationers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TouristsExceedStaycationers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> {
public:
    /* template argument T = GameEffects::Requirements::TradeRouteBetweenAllianceMembers */
    using pointer = GameEffects::Requirements::TradeRouteBetweenAllianceMembers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > >;
    // XP2 declaration 0x25dbf90
    Allocator();
    // XP2 declaration 0x25dc1c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> &);
    // XP2 declaration 0x25dbfd0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TradeRouteBetweenAllianceMembers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> {
public:
    /* template argument T = GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget */
    using pointer = GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > >;
    // XP2 declaration 0x25dc770
    Allocator();
    // XP2 declaration 0x25dc9a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> &);
    // XP2 declaration 0x25dc7b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> {
public:
    /* template argument T = GameEffects::Requirements::TradeRouteBetweenEmergencyMembers */
    using pointer = GameEffects::Requirements::TradeRouteBetweenEmergencyMembers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > >;
    // XP2 declaration 0x25dcf50
    Allocator();
    // XP2 declaration 0x25dd180
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> &);
    // XP2 declaration 0x25dcf90
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TradeRouteBetweenEmergencyMembers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> {
public:
    /* template argument T = GameEffects::Requirements::TradeRouteDestinationIsCityState */
    using pointer = GameEffects::Requirements::TradeRouteDestinationIsCityState *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > >;
    // XP2 declaration 0x25dd730
    Allocator();
    // XP2 declaration 0x25dd950
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> &);
    // XP2 declaration 0x25dda40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TradeRouteDestinationIsCityState *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> {
public:
    /* template argument T = GameEffects::Requirements::UnitAdjacentToOwnerTerritory */
    using pointer = GameEffects::Requirements::UnitAdjacentToOwnerTerritory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > >;
    // XP2 declaration 0x2555170
    Allocator();
    // XP2 declaration 0x2555390
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> &);
    // XP2 declaration 0x2555480
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitAdjacentToOwnerTerritory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDamageMinimum> {
public:
    /* template argument T = GameEffects::Requirements::UnitDamageMinimum */
    using pointer = GameEffects::Requirements::UnitDamageMinimum *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > >;
    // XP2 declaration 0x2555980
    Allocator();
    // XP2 declaration 0x2555bb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> &);
    // XP2 declaration 0x25559c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitDamageMinimum *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDamageMinimum>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> {
public:
    /* template argument T = GameEffects::Requirements::UnitDeathKilledBySpecificUnitType */
    using pointer = GameEffects::Requirements::UnitDeathKilledBySpecificUnitType *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > >;
    // XP2 declaration 0x2556160
    Allocator();
    // XP2 declaration 0x2556390
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> &);
    // XP2 declaration 0x25561a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitDeathKilledBySpecificUnitType *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> {
public:
    /* template argument T = GameEffects::Requirements::UnitDeathKilledByUnit */
    using pointer = GameEffects::Requirements::UnitDeathKilledByUnit *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > >;
    // XP2 declaration 0x2556960
    Allocator();
    // XP2 declaration 0x2556b90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> &);
    // XP2 declaration 0x25569a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitDeathKilledByUnit *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDeathKilledByUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> {
public:
    /* template argument T = GameEffects::Requirements::UnitDeathSpecificUnitType */
    using pointer = GameEffects::Requirements::UnitDeathSpecificUnitType *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > >;
    // XP2 declaration 0x2557140
    Allocator();
    // XP2 declaration 0x2557370
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> &);
    // XP2 declaration 0x2557180
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitDeathSpecificUnitType *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> {
public:
    /* template argument T = GameEffects::Requirements::UnitDeathXTurnsAgo */
    using pointer = GameEffects::Requirements::UnitDeathXTurnsAgo *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > >;
    // XP2 declaration 0x2557920
    Allocator();
    // XP2 declaration 0x2557b60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> &);
    // XP2 declaration 0x2557960
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitDeathXTurnsAgo *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDomainMatches> {
public:
    /* template argument T = GameEffects::Requirements::UnitDomainMatches */
    using pointer = GameEffects::Requirements::UnitDomainMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > >;
    // XP2 declaration 0x2558140
    Allocator();
    // XP2 declaration 0x2558360
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> &);
    // XP2 declaration 0x2558450
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitDomainMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitDomainMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitEmbarked> {
public:
    /* template argument T = GameEffects::Requirements::UnitEmbarked */
    using pointer = GameEffects::Requirements::UnitEmbarked *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > >;
    // XP2 declaration 0x25ddf10
    Allocator();
    // XP2 declaration 0x25de130
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> &);
    // XP2 declaration 0x25de220
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitEmbarked *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitEmbarked>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitEraTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::UnitEraTypeMatches */
    using pointer = GameEffects::Requirements::UnitEraTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > >;
    // XP2 declaration 0x2558920
    Allocator();
    // XP2 declaration 0x2558b50
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> &);
    // XP2 declaration 0x2558960
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitEraTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitEraTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitFormationClassMatches> {
public:
    /* template argument T = GameEffects::Requirements::UnitFormationClassMatches */
    using pointer = GameEffects::Requirements::UnitFormationClassMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > >;
    // XP2 declaration 0x2559100
    Allocator();
    // XP2 declaration 0x2559330
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> &);
    // XP2 declaration 0x2559140
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitFormationClassMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitFormationClassMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitHasAbility> {
public:
    /* template argument T = GameEffects::Requirements::UnitHasAbility */
    using pointer = GameEffects::Requirements::UnitHasAbility *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > >;
    // XP2 declaration 0x25598e0
    Allocator();
    // XP2 declaration 0x2559b10
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> &);
    // XP2 declaration 0x2559920
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitHasAbility *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitHasAbility>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitHasPromotion> {
public:
    /* template argument T = GameEffects::Requirements::UnitHasPromotion */
    using pointer = GameEffects::Requirements::UnitHasPromotion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > >;
    // XP2 declaration 0x255a310
    Allocator();
    // XP2 declaration 0x255a530
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> &);
    // XP2 declaration 0x255a620
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitHasPromotion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitHasPromotion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> {
public:
    /* template argument T = GameEffects::Requirements::UnitInEmergencyTargetTerritory */
    using pointer = GameEffects::Requirements::UnitInEmergencyTargetTerritory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > >;
    // XP2 declaration 0x25de720
    Allocator();
    // XP2 declaration 0x25de940
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> &);
    // XP2 declaration 0x25dea30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitInEmergencyTargetTerritory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::TypeInfoArgument>
namespace GameEffects::Memory {
struct Allocator<GameEffects::TypeInfoArgument> {
public:
    /* template argument T = GameEffects::TypeInfoArgument */
    using size_type = size_t;
    using pointer = GameEffects::TypeInfoArgument *;
    using const_pointer = const GameEffects::TypeInfoArgument *;
    // XP2 declaration 0x2438ed0
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<GameEffects::TypeInfoArgument> &);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::TypeInfoArgument> & operator=(const GameEffects::Memory::Allocator<GameEffects::TypeInfoArgument> &);
    // XP2 declaration 0x2438f80
    ~Allocator();
    // XP2 declaration 0x2456840
    GameEffects::Memory::Allocator<GameEffects::TypeInfoArgument>::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2438fa0
    void deallocate(GameEffects::TypeInfoArgument * ptr, size_type n);
    // XP2 declaration 0x24566b0
    void construct<GameEffects::TypeInfoArgument, const char *&>(GameEffects::TypeInfoArgument * p, const char *& args);
    // XP2 declaration 0x2456870
    void construct<GameEffects::TypeInfoArgument, const GameEffects::TypeInfoArgument &>(GameEffects::TypeInfoArgument * p, const GameEffects::TypeInfoArgument & args);
    // XP2 declaration 0x2438f90
    void destroy<GameEffects::TypeInfoArgument>(GameEffects::TypeInfoArgument * p);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > > &);
    // XP2 declaration 0x245a500
    void Allocator<GameEffects::Collections::AllTeams>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > > &);
    // XP2 declaration 0x245a550
    ~Allocator();
    // XP2 declaration 0x245a510
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x245a6e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllTeams, GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > > &);
    // XP2 declaration 0x245aeb0
    void Allocator<GameEffects::Collections::AllUnitDeaths>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > > &);
    // XP2 declaration 0x245af00
    ~Allocator();
    // XP2 declaration 0x245aec0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x245b050
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnitDeaths, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > > &);
    // XP2 declaration 0x2467540
    void Allocator<GameEffects::Collections::TeamUnits>(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > > &);
    // XP2 declaration 0x2467590
    ~Allocator();
    // XP2 declaration 0x2467550
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2467710
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamUnits, GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > > &);
    // XP2 declaration 0x2467e20
    void Allocator<GameEffects::Collections::UnitCombat>(const GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > > &);
    // XP2 declaration 0x2467e70
    ~Allocator();
    // XP2 declaration 0x2467e30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2467fd0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitCombat, GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > > &);
    // XP2 declaration 0x25a3450
    void Allocator<GameEffects::Effects::TerrainAdjacency>(const GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > > &);
    // XP2 declaration 0x25a34b0
    ~Allocator();
    // XP2 declaration 0x25a3460
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a3610
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::TerrainAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::TerrainAdjacency> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > > &);
    // XP2 declaration 0x25a39c0
    void Allocator<GameEffects::Effects::TradeRouteCancel>(const GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > > &);
    // XP2 declaration 0x25a3a20
    ~Allocator();
    // XP2 declaration 0x25a39d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a3b50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteCancel, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteCancel> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > > &);
    // XP2 declaration 0x2621600
    void Allocator<GameEffects::Effects::TradeRouteDisable>(const GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > > &);
    // XP2 declaration 0x2621660
    ~Allocator();
    // XP2 declaration 0x2621610
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2621790
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::TradeRouteDisable, GameEffects::Memory::Allocator<GameEffects::Effects::TradeRouteDisable> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > > &);
    // XP2 declaration 0x24fac20
    void Allocator<GameEffects::Effects::TreatCapitalAsHolyCity>(const GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > > &);
    // XP2 declaration 0x24fac80
    ~Allocator();
    // XP2 declaration 0x24fac30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24fada0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatCapitalAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatCapitalAsHolyCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > > &);
    // XP2 declaration 0x25a3f50
    void Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity>(const GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > > &);
    // XP2 declaration 0x25a3fb0
    ~Allocator();
    // XP2 declaration 0x25a3f60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a40d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::TreatHolySiteAsHolyCity, GameEffects::Memory::Allocator<GameEffects::Effects::TreatHolySiteAsHolyCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > > &);
    // XP2 declaration 0x24fb1a0
    void Allocator<GameEffects::Effects::TriggerGameMechanic>(const GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > > &);
    // XP2 declaration 0x24fb200
    ~Allocator();
    // XP2 declaration 0x24fb1b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24fb360
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::TriggerGameMechanic, GameEffects::Memory::Allocator<GameEffects::Effects::TriggerGameMechanic> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > > &);
    // XP2 declaration 0x2621f50
    void Allocator<GameEffects::Objects::TradeRoute>(const GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > > &);
    // XP2 declaration 0x2621fa0
    ~Allocator();
    // XP2 declaration 0x2621f60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x26220c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::TradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::TradeRoute> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > > &);
    // XP2 declaration 0x2624fa0
    void Allocator<GameEffects::Objects::UnitDeath>(const GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > > &);
    // XP2 declaration 0x2624ff0
    ~Allocator();
    // XP2 declaration 0x2624fb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2625100
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::UnitDeath, GameEffects::Memory::Allocator<GameEffects::Objects::UnitDeath> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > > &);
    // XP2 declaration 0x244d360
    void Allocator<GameEffects::RequirementSets::TestAll>(const GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > > &);
    // XP2 declaration 0x244d3b0
    ~Allocator();
    // XP2 declaration 0x244d370
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x244d4f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAll, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAll> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > > &);
    // XP2 declaration 0x244d980
    void Allocator<GameEffects::RequirementSets::TestAny>(const GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > > &);
    // XP2 declaration 0x244d9d0
    ~Allocator();
    // XP2 declaration 0x244d990
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x244db00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::RequirementSets::TestAny, GameEffects::Memory::Allocator<GameEffects::RequirementSets::TestAny> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > > &);
    // XP2 declaration 0x2554b50
    void Allocator<GameEffects::Requirements::TouristsExceedStaycationers>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > > &);
    // XP2 declaration 0x2554ba0
    ~Allocator();
    // XP2 declaration 0x2554b60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2554d00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TouristsExceedStaycationers, GameEffects::Memory::Allocator<GameEffects::Requirements::TouristsExceedStaycationers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > > &);
    // XP2 declaration 0x25dc180
    void Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > > &);
    // XP2 declaration 0x25dc1d0
    ~Allocator();
    // XP2 declaration 0x25dc190
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25dc300
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenAllianceMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenAllianceMembers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > > &);
    // XP2 declaration 0x25dc960
    void Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > > &);
    // XP2 declaration 0x25dc9b0
    ~Allocator();
    // XP2 declaration 0x25dc970
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25dcae0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > > &);
    // XP2 declaration 0x25dd140
    void Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > > &);
    // XP2 declaration 0x25dd190
    ~Allocator();
    // XP2 declaration 0x25dd150
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25dd2c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > > &);
    // XP2 declaration 0x25dd910
    void Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > > &);
    // XP2 declaration 0x25dd960
    ~Allocator();
    // XP2 declaration 0x25dd920
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ddaa0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TradeRouteDestinationIsCityState, GameEffects::Memory::Allocator<GameEffects::Requirements::TradeRouteDestinationIsCityState> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > > &);
    // XP2 declaration 0x2555350
    void Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > > &);
    // XP2 declaration 0x25553a0
    ~Allocator();
    // XP2 declaration 0x2555360
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2555510
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitAdjacentToOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitAdjacentToOwnerTerritory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > > &);
    // XP2 declaration 0x2555b70
    void Allocator<GameEffects::Requirements::UnitDamageMinimum>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > > &);
    // XP2 declaration 0x2555bc0
    ~Allocator();
    // XP2 declaration 0x2555b80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2555cf0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDamageMinimum, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDamageMinimum> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > > &);
    // XP2 declaration 0x2556350
    void Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > > &);
    // XP2 declaration 0x25563a0
    ~Allocator();
    // XP2 declaration 0x2556360
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25564d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledBySpecificUnitType> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > > &);
    // XP2 declaration 0x2556b50
    void Allocator<GameEffects::Requirements::UnitDeathKilledByUnit>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > > &);
    // XP2 declaration 0x2556ba0
    ~Allocator();
    // XP2 declaration 0x2556b60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2556cd0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathKilledByUnit, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathKilledByUnit> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > > &);
    // XP2 declaration 0x2557330
    void Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > > &);
    // XP2 declaration 0x2557380
    ~Allocator();
    // XP2 declaration 0x2557340
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25574b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathSpecificUnitType, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathSpecificUnitType> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > > &);
    // XP2 declaration 0x2557b20
    void Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > > &);
    // XP2 declaration 0x2557b70
    ~Allocator();
    // XP2 declaration 0x2557b30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2557cd0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDeathXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDeathXTurnsAgo> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > > &);
    // XP2 declaration 0x2558320
    void Allocator<GameEffects::Requirements::UnitDomainMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > > &);
    // XP2 declaration 0x2558370
    ~Allocator();
    // XP2 declaration 0x2558330
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25584b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitDomainMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitDomainMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > > &);
    // XP2 declaration 0x25de0f0
    void Allocator<GameEffects::Requirements::UnitEmbarked>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > > &);
    // XP2 declaration 0x25de140
    ~Allocator();
    // XP2 declaration 0x25de100
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25de2b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEmbarked, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEmbarked> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > > &);
    // XP2 declaration 0x2558b10
    void Allocator<GameEffects::Requirements::UnitEraTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > > &);
    // XP2 declaration 0x2558b60
    ~Allocator();
    // XP2 declaration 0x2558b20
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2558c90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitEraTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitEraTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > > &);
    // XP2 declaration 0x25592f0
    void Allocator<GameEffects::Requirements::UnitFormationClassMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > > &);
    // XP2 declaration 0x2559340
    ~Allocator();
    // XP2 declaration 0x2559300
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2559470
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitFormationClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitFormationClassMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > > &);
    // XP2 declaration 0x2559ad0
    void Allocator<GameEffects::Requirements::UnitHasAbility>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > > &);
    // XP2 declaration 0x2559b20
    ~Allocator();
    // XP2 declaration 0x2559ae0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2559c90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasAbility, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasAbility> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > > &);
    // XP2 declaration 0x255a4f0
    void Allocator<GameEffects::Requirements::UnitHasPromotion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > > &);
    // XP2 declaration 0x255a540
    ~Allocator();
    // XP2 declaration 0x255a500
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255a680
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitHasPromotion, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitHasPromotion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> >
namespace GameEffects::Memory {
struct Allocator<std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> > {
public:
    /* template argument T = std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> */
    using size_type = size_t;
    using pointer = std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> *;
    // XP2 declaration 0x2446ce0
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> > &);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> > & operator=(const GameEffects::Memory::Allocator<std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> > &);
    // XP2 declaration 0x2439d00
    ~Allocator();
    // XP2 declaration 0x24485c0
    GameEffects::Memory::Allocator<std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2439d40
    void deallocate(std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> * ptr, size_type n);
    // XP2 declaration 0x24485e0
    void construct<std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, std::__1::shared_ptr<GameEffects::IModifierObject> &, GameEffects::Modifiers::TrackedSubject>(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> * p, std::__1::shared_ptr<GameEffects::IModifierObject> & args, GameEffects::Modifiers::TrackedSubject && args);
    // XP2 declaration 0x2448bf0
    void construct<std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, const std::__1::shared_ptr<GameEffects::IModifierObject> &, GameEffects::Modifiers::TrackedSubject>(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> * p, const std::__1::shared_ptr<GameEffects::IModifierObject> & args, GameEffects::Modifiers::TrackedSubject && args);
    // XP2 declaration 0x2439d10
    void destroy<std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> >(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> * p);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> >
namespace GameEffects::Memory {
struct Allocator<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > {
public:
    /* template argument T = std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> */
    using size_type = size_t;
    using pointer = std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> *;
    struct rebind<std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> >;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > &);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > & operator=(const GameEffects::Memory::Allocator<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > &);
    // No separate body
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> >::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> >::rebind<std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> >
namespace GameEffects::Memory {
struct Allocator<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> >::rebind<std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> > {
public:
    /* template argument U = std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> */
    using other = GameEffects::Memory::Allocator<std::__1::__tree_node<std::__1::__value_type<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject>, void *> >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> >
namespace GameEffects::Memory {
struct Allocator<std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > {
public:
    /* template argument T = std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> */
    using size_type = size_t;
    using pointer = std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > &);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > & operator=(const GameEffects::Memory::Allocator<std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> > &);
    // No separate body
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> >::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(std::__1::pair<const std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Modifiers::TrackedSubject> *, size_type);
};
}
#endif // XP2 scaffold
