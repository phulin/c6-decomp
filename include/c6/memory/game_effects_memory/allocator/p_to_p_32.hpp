#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllPlayers> {
public:
    /* template argument T = GameEffects::Collections::AllPlayers */
    using pointer = GameEffects::Collections::AllPlayers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > >;
    // XP2 declaration 0x2458e90
    Allocator();
    // XP2 declaration 0x2459190
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> &);
    // XP2 declaration 0x2459280
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllPlayers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllPlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerTrainedUnits> {
public:
    /* template argument T = GameEffects::Collections::PlayerTrainedUnits */
    using pointer = GameEffects::Collections::PlayerTrainedUnits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > >;
    // XP2 declaration 0x256ee80
    Allocator();
    // XP2 declaration 0x256f170
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> &);
    // XP2 declaration 0x256f260
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerTrainedUnits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerTrainedUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerUnitCombatResults> {
public:
    /* template argument T = GameEffects::Collections::PlayerUnitCombatResults */
    using pointer = GameEffects::Collections::PlayerUnitCombatResults *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > >;
    // XP2 declaration 0x256f740
    Allocator();
    // XP2 declaration 0x256fa30
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> &);
    // XP2 declaration 0x256fb20
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerUnitCombatResults *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerUnitCombatResults>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerUnits> {
public:
    /* template argument T = GameEffects::Collections::PlayerUnits */
    using pointer = GameEffects::Collections::PlayerUnits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > >;
    // XP2 declaration 0x2464580
    Allocator();
    // XP2 declaration 0x2464880
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> &);
    // XP2 declaration 0x24646a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerUnits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> {
public:
    /* template argument T = GameEffects::Effects::PlayerUnitBuildDisabled */
    using pointer = GameEffects::Effects::PlayerUnitBuildDisabled *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > >;
    // XP2 declaration 0x25a2280
    Allocator();
    // XP2 declaration 0x25a23e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> &);
    // XP2 declaration 0x25a22c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerUnitBuildDisabled *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerUnitBuildDisabled>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> {
public:
    /* template argument T = GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion */
    using pointer = GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > >;
    // XP2 declaration 0x24f9470
    Allocator();
    // XP2 declaration 0x24f95d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> &);
    // XP2 declaration 0x24f94b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerTourismLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerTourismLead */
    using pointer = GameEffects::Requirements::PlayerTourismLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > >;
    // XP2 declaration 0x25d16a0
    Allocator();
    // XP2 declaration 0x25d18d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> &);
    // XP2 declaration 0x25d16e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerTourismLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerTourismLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerTurnStarted> {
public:
    /* template argument T = GameEffects::Requirements::PlayerTurnStarted */
    using pointer = GameEffects::Requirements::PlayerTurnStarted *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > >;
    // XP2 declaration 0x25376f0
    Allocator();
    // XP2 declaration 0x2537920
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> &);
    // XP2 declaration 0x2537730
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerTurnStarted *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerTurnStarted>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlayerTypeMatches */
    using pointer = GameEffects::Requirements::PlayerTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > >;
    // XP2 declaration 0x2537f00
    Allocator();
    // XP2 declaration 0x2538120
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> &);
    // XP2 declaration 0x2538210
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerWallThreshold> {
public:
    /* template argument T = GameEffects::Requirements::PlayerWallThreshold */
    using pointer = GameEffects::Requirements::PlayerWallThreshold *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > >;
    // XP2 declaration 0x25d1eb0
    Allocator();
    // XP2 declaration 0x25d20d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> &);
    // XP2 declaration 0x25d1ec0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerWallThreshold *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerWallThreshold>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> {
public:
    /* template argument T = GameEffects::Requirements::PlayerWithShieldOrOnIt */
    using pointer = GameEffects::Requirements::PlayerWithShieldOrOnIt *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > >;
    // XP2 declaration 0x2538700
    Allocator();
    // XP2 declaration 0x2538930
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> &);
    // XP2 declaration 0x2538740
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerWithShieldOrOnIt *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerYieldLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerYieldLead */
    using pointer = GameEffects::Requirements::PlayerYieldLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > >;
    // XP2 declaration 0x2538f20
    Allocator();
    // XP2 declaration 0x2539160
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> &);
    // XP2 declaration 0x2538f60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerYieldLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerYieldLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentBuildingTypeMatches */
    using pointer = GameEffects::Requirements::PlotAdjacentBuildingTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > >;
    // XP2 declaration 0x2539750
    Allocator();
    // XP2 declaration 0x25399a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> &);
    // XP2 declaration 0x2539790
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentBuildingTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentDistrictTypeMatches */
    using pointer = GameEffects::Requirements::PlotAdjacentDistrictTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > >;
    // XP2 declaration 0x25d2760
    Allocator();
    // XP2 declaration 0x25d29a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> &);
    // XP2 declaration 0x25d27a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentDistrictTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentFeatureTypeMatches */
    using pointer = GameEffects::Requirements::PlotAdjacentFeatureTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > >;
    // XP2 declaration 0x253a030
    Allocator();
    // XP2 declaration 0x253a270
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> &);
    // XP2 declaration 0x253a070
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentFeatureTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentFriendlyTerritory */
    using pointer = GameEffects::Requirements::PlotAdjacentFriendlyTerritory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > >;
    // XP2 declaration 0x25d2f90
    Allocator();
    // XP2 declaration 0x25d31c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> &);
    // XP2 declaration 0x25d32b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentFriendlyTerritory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches */
    using pointer = GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > >;
    // XP2 declaration 0x253a870
    Allocator();
    // XP2 declaration 0x253aab0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> &);
    // XP2 declaration 0x253a8b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches */
    using pointer = GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > >;
    // XP2 declaration 0x253b6d0
    Allocator();
    // XP2 declaration 0x253b900
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> &);
    // XP2 declaration 0x253b710
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentImprovementTypeMatches */
    using pointer = GameEffects::Requirements::PlotAdjacentImprovementTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > >;
    // XP2 declaration 0x253bee0
    Allocator();
    // XP2 declaration 0x253c130
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> &);
    // XP2 declaration 0x253bf20
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentImprovementTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches */
    using pointer = GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > >;
    // XP2 declaration 0x253c770
    Allocator();
    // XP2 declaration 0x253c9b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> &);
    // XP2 declaration 0x253c7b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentTerrainTypeMatches */
    using pointer = GameEffects::Requirements::PlotAdjacentTerrainTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > >;
    // XP2 declaration 0x25d37b0
    Allocator();
    // XP2 declaration 0x25d39b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> &);
    // XP2 declaration 0x25d3aa0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentTerrainTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToCoast> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentToCoast */
    using pointer = GameEffects::Requirements::PlotAdjacentToCoast *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > >;
    // XP2 declaration 0x253d1b0
    Allocator();
    // XP2 declaration 0x253d3f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> &);
    // XP2 declaration 0x253d1f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentToCoast *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToCoast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToLake> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentToLake */
    using pointer = GameEffects::Requirements::PlotAdjacentToLake *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > >;
    // XP2 declaration 0x253d9a0
    Allocator();
    // XP2 declaration 0x253dbd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> &);
    // XP2 declaration 0x253dcc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentToLake *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToLake>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToMountain> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentToMountain */
    using pointer = GameEffects::Requirements::PlotAdjacentToMountain *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > >;
    // XP2 declaration 0x253e190
    Allocator();
    // XP2 declaration 0x253e3c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> &);
    // XP2 declaration 0x253e4b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentToMountain *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToMountain>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentToNaturalWonder */
    using pointer = GameEffects::Requirements::PlotAdjacentToNaturalWonder *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > >;
    // XP2 declaration 0x253e980
    Allocator();
    // XP2 declaration 0x253ebb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> &);
    // XP2 declaration 0x253eca0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentToNaturalWonder *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToOwner> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentToOwner */
    using pointer = GameEffects::Requirements::PlotAdjacentToOwner *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > >;
    // XP2 declaration 0x253f170
    Allocator();
    // XP2 declaration 0x253f390
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> &);
    // XP2 declaration 0x253f480
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentToOwner *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToOwner>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentToOwnerAtWar */
    using pointer = GameEffects::Requirements::PlotAdjacentToOwnerAtWar *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > >;
    // XP2 declaration 0x25d3fe0
    Allocator();
    // XP2 declaration 0x25d4220
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> &);
    // XP2 declaration 0x25d4020
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentToOwnerAtWar *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToRiver> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentToRiver */
    using pointer = GameEffects::Requirements::PlotAdjacentToRiver *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > >;
    // XP2 declaration 0x253f990
    Allocator();
    // XP2 declaration 0x253fbc0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> &);
    // XP2 declaration 0x253f9d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentToRiver *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToRiver>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToWonder> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentToWonder */
    using pointer = GameEffects::Requirements::PlotAdjacentToWonder *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > >;
    // XP2 declaration 0x2540170
    Allocator();
    // XP2 declaration 0x25403c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> &);
    // XP2 declaration 0x25401b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentToWonder *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentToWonder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlotAdjacentUnitTypeMatches */
    using pointer = GameEffects::Requirements::PlotAdjacentUnitTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > >;
    // XP2 declaration 0x25409e0
    Allocator();
    // XP2 declaration 0x2540c00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> &);
    // XP2 declaration 0x2540cf0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAdjacentUnitTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> {
public:
    /* template argument T = GameEffects::Requirements::PlotAnyAdjacentResource */
    using pointer = GameEffects::Requirements::PlotAnyAdjacentResource *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > >;
    // XP2 declaration 0x25d4840
    Allocator();
    // XP2 declaration 0x25d4a50
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> &);
    // XP2 declaration 0x25d4b40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotAnyAdjacentResource *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotAnyAdjacentResource>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotDistrictIsDefended> {
public:
    /* template argument T = GameEffects::Requirements::PlotDistrictIsDefended */
    using pointer = GameEffects::Requirements::PlotDistrictIsDefended *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > >;
    // XP2 declaration 0x25411f0
    Allocator();
    // XP2 declaration 0x2541420
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> &);
    // XP2 declaration 0x2541230
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotDistrictIsDefended *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotDistrictIsDefended>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> {
public:
    /* template argument T = GameEffects::Requirements::PlotDistrictIsFunctioning */
    using pointer = GameEffects::Requirements::PlotDistrictIsFunctioning *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > >;
    // XP2 declaration 0x25d52d0
    Allocator();
    // XP2 declaration 0x25d5510
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> &);
    // XP2 declaration 0x25d5600
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotDistrictIsFunctioning *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > > &);
    // XP2 declaration 0x2459150
    void Allocator<GameEffects::Collections::AllPlayers>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > > &);
    // XP2 declaration 0x24591a0
    ~Allocator();
    // XP2 declaration 0x2459160
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2459340
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > > &);
    // XP2 declaration 0x256f130
    void Allocator<GameEffects::Collections::PlayerTrainedUnits>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > > &);
    // XP2 declaration 0x256f180
    ~Allocator();
    // XP2 declaration 0x256f140
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x256f2e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > > &);
    // XP2 declaration 0x256f9f0
    void Allocator<GameEffects::Collections::PlayerUnitCombatResults>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > > &);
    // XP2 declaration 0x256fa40
    ~Allocator();
    // XP2 declaration 0x256fa00
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x256fba0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnitCombatResults, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > > &);
    // XP2 declaration 0x2464840
    void Allocator<GameEffects::Collections::PlayerUnits>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > > &);
    // XP2 declaration 0x2464890
    ~Allocator();
    // XP2 declaration 0x2464850
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2464a00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerUnits, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > > &);
    // XP2 declaration 0x25a23a0
    void Allocator<GameEffects::Effects::PlayerUnitBuildDisabled>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > > &);
    // XP2 declaration 0x25a2400
    ~Allocator();
    // XP2 declaration 0x25a23b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a2520
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitBuildDisabled, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitBuildDisabled> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > > &);
    // XP2 declaration 0x24f9590
    void Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > > &);
    // XP2 declaration 0x24f95f0
    ~Allocator();
    // XP2 declaration 0x24f95a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f9710
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerUnitsGrantRandomBasePromotion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > > &);
    // XP2 declaration 0x2536e70
    void Allocator<GameEffects::Requirements::PlayerStandingArmyLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > > &);
    // XP2 declaration 0x2536ec0
    ~Allocator();
    // XP2 declaration 0x2536e80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2537070
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > > &);
    // XP2 declaration 0x25d1890
    void Allocator<GameEffects::Requirements::PlayerTourismLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > > &);
    // XP2 declaration 0x25d18e0
    ~Allocator();
    // XP2 declaration 0x25d18a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d1a40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTourismLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTourismLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > > &);
    // XP2 declaration 0x25378e0
    void Allocator<GameEffects::Requirements::PlayerTurnStarted>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > > &);
    // XP2 declaration 0x2537930
    ~Allocator();
    // XP2 declaration 0x25378f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2537a90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTurnStarted, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTurnStarted> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > > &);
    // XP2 declaration 0x25380e0
    void Allocator<GameEffects::Requirements::PlayerTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > > &);
    // XP2 declaration 0x2538130
    ~Allocator();
    // XP2 declaration 0x25380f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2538270
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > > &);
    // XP2 declaration 0x25d2090
    void Allocator<GameEffects::Requirements::PlayerWallThreshold>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > > &);
    // XP2 declaration 0x25d20e0
    ~Allocator();
    // XP2 declaration 0x25d20a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d22b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWallThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWallThreshold> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > > &);
    // XP2 declaration 0x25388f0
    void Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > > &);
    // XP2 declaration 0x2538940
    ~Allocator();
    // XP2 declaration 0x2538900
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2538ab0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerWithShieldOrOnIt, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerWithShieldOrOnIt> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > > &);
    // XP2 declaration 0x2539120
    void Allocator<GameEffects::Requirements::PlayerYieldLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > > &);
    // XP2 declaration 0x2539170
    ~Allocator();
    // XP2 declaration 0x2539130
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25392d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerYieldLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerYieldLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > > &);
    // XP2 declaration 0x2539960
    void Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > > &);
    // XP2 declaration 0x25399b0
    ~Allocator();
    // XP2 declaration 0x2539970
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2539bc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > > &);
    // XP2 declaration 0x25d2960
    void Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > > &);
    // XP2 declaration 0x25d29b0
    ~Allocator();
    // XP2 declaration 0x25d2970
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d2b20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > > &);
    // XP2 declaration 0x253a230
    void Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > > &);
    // XP2 declaration 0x253a280
    ~Allocator();
    // XP2 declaration 0x253a240
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253a3f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > > &);
    // XP2 declaration 0x25d3180
    void Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > > &);
    // XP2 declaration 0x25d31d0
    ~Allocator();
    // XP2 declaration 0x25d3190
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d3340
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyTerritory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > > &);
    // XP2 declaration 0x253aa70
    void Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > > &);
    // XP2 declaration 0x253aac0
    ~Allocator();
    // XP2 declaration 0x253aa80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253ac40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > > &);
    // XP2 declaration 0x253b8c0
    void Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > > &);
    // XP2 declaration 0x253b910
    ~Allocator();
    // XP2 declaration 0x253b8d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253ba70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > > &);
    // XP2 declaration 0x253c0f0
    void Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > > &);
    // XP2 declaration 0x253c140
    ~Allocator();
    // XP2 declaration 0x253c100
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253c2f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > > &);
    // XP2 declaration 0x253c970
    void Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > > &);
    // XP2 declaration 0x253c9c0
    ~Allocator();
    // XP2 declaration 0x253c980
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253cb30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > > &);
    // XP2 declaration 0x25d3970
    void Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > > &);
    // XP2 declaration 0x25d39c0
    ~Allocator();
    // XP2 declaration 0x25d3980
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d3b30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > > &);
    // XP2 declaration 0x253d3b0
    void Allocator<GameEffects::Requirements::PlotAdjacentToCoast>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > > &);
    // XP2 declaration 0x253d400
    ~Allocator();
    // XP2 declaration 0x253d3c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253d530
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToCoast> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > > &);
    // XP2 declaration 0x253db90
    void Allocator<GameEffects::Requirements::PlotAdjacentToLake>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > > &);
    // XP2 declaration 0x253dbe0
    ~Allocator();
    // XP2 declaration 0x253dba0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253dd20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToLake, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToLake> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > > &);
    // XP2 declaration 0x253e380
    void Allocator<GameEffects::Requirements::PlotAdjacentToMountain>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > > &);
    // XP2 declaration 0x253e3d0
    ~Allocator();
    // XP2 declaration 0x253e390
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253e510
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToMountain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToMountain> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > > &);
    // XP2 declaration 0x253eb70
    void Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > > &);
    // XP2 declaration 0x253ebc0
    ~Allocator();
    // XP2 declaration 0x253eb80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253ed00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToNaturalWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToNaturalWonder> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > > &);
    // XP2 declaration 0x253f350
    void Allocator<GameEffects::Requirements::PlotAdjacentToOwner>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > > &);
    // XP2 declaration 0x253f3a0
    ~Allocator();
    // XP2 declaration 0x253f360
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253f520
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwner> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > > &);
    // XP2 declaration 0x25d41e0
    void Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > > &);
    // XP2 declaration 0x25d4230
    ~Allocator();
    // XP2 declaration 0x25d41f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d43d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToOwnerAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToOwnerAtWar> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > > &);
    // XP2 declaration 0x253fb80
    void Allocator<GameEffects::Requirements::PlotAdjacentToRiver>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > > &);
    // XP2 declaration 0x253fbd0
    ~Allocator();
    // XP2 declaration 0x253fb90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x253fd00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToRiver, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToRiver> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > > &);
    // XP2 declaration 0x2540380
    void Allocator<GameEffects::Requirements::PlotAdjacentToWonder>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > > &);
    // XP2 declaration 0x25403d0
    ~Allocator();
    // XP2 declaration 0x2540390
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2540570
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentToWonder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentToWonder> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > > &);
    // XP2 declaration 0x2540bc0
    void Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > > &);
    // XP2 declaration 0x2540c10
    ~Allocator();
    // XP2 declaration 0x2540bd0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2540d80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAdjacentUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAdjacentUnitTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > > &);
    // XP2 declaration 0x25d4a10
    void Allocator<GameEffects::Requirements::PlotAnyAdjacentResource>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > > &);
    // XP2 declaration 0x25d4a60
    ~Allocator();
    // XP2 declaration 0x25d4a20
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d4c10
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotAnyAdjacentResource, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotAnyAdjacentResource> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > > &);
    // XP2 declaration 0x25413e0
    void Allocator<GameEffects::Requirements::PlotDistrictIsDefended>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > > &);
    // XP2 declaration 0x2541430
    ~Allocator();
    // XP2 declaration 0x25413f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2541560
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsDefended, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsDefended> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > > &);
    // XP2 declaration 0x25d54d0
    void Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > > &);
    // XP2 declaration 0x25d5520
    ~Allocator();
    // XP2 declaration 0x25d54e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d56e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotDistrictIsFunctioning, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotDistrictIsFunctioning> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
