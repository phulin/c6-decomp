#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceCities> {
public:
    /* template argument T = GameEffects::Collections::AllianceCities */
    using pointer = GameEffects::Collections::AllianceCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > >;
    // XP2 declaration 0x25619d0
    Allocator();
    // XP2 declaration 0x2561cd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> &);
    // XP2 declaration 0x2561af0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllianceCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceCombats> {
public:
    /* template argument T = GameEffects::Collections::AllianceCombats */
    using pointer = GameEffects::Collections::AllianceCombats *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > >;
    // XP2 declaration 0x25622c0
    Allocator();
    // XP2 declaration 0x25625d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> &);
    // XP2 declaration 0x25623e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllianceCombats *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceCombats>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceDistricts> {
public:
    /* template argument T = GameEffects::Collections::AllianceDistricts */
    using pointer = GameEffects::Collections::AllianceDistricts *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > >;
    // XP2 declaration 0x2562d30
    Allocator();
    // XP2 declaration 0x2563030
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> &);
    // XP2 declaration 0x2562e50
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllianceDistricts *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AlliancePlayers> {
public:
    /* template argument T = GameEffects::Collections::AlliancePlayers */
    using pointer = GameEffects::Collections::AlliancePlayers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > >;
    // XP2 declaration 0x2563600
    Allocator();
    // XP2 declaration 0x2563900
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> &);
    // XP2 declaration 0x2563720
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AlliancePlayers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AlliancePlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceTradeRoutes> {
public:
    /* template argument T = GameEffects::Collections::AllianceTradeRoutes */
    using pointer = GameEffects::Collections::AllianceTradeRoutes *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > >;
    // XP2 declaration 0x2563ed0
    Allocator();
    // XP2 declaration 0x25641e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> &);
    // XP2 declaration 0x25642d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllianceTradeRoutes *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceTradeRoutes>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceTrainedUnits> {
public:
    /* template argument T = GameEffects::Collections::AllianceTrainedUnits */
    using pointer = GameEffects::Collections::AllianceTrainedUnits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > >;
    // XP2 declaration 0x2564a30
    Allocator();
    // XP2 declaration 0x2564d20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> &);
    // XP2 declaration 0x2564e10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllianceTrainedUnits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceTrainedUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceUnits> {
public:
    /* template argument T = GameEffects::Collections::AllianceUnits */
    using pointer = GameEffects::Collections::AllianceUnits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > >;
    // XP2 declaration 0x25653d0
    Allocator();
    // XP2 declaration 0x25656d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> &);
    // XP2 declaration 0x25654f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllianceUnits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllianceUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::MajorOpposingPlayers> {
public:
    /* template argument T = GameEffects::Collections::MajorOpposingPlayers */
    using pointer = GameEffects::Collections::MajorOpposingPlayers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > >;
    // XP2 declaration 0x245d1e0
    Allocator();
    // XP2 declaration 0x245d4e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> &);
    // XP2 declaration 0x245d300
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::MajorOpposingPlayers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::MajorOpposingPlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::MajorOpposingTeams> {
public:
    /* template argument T = GameEffects::Collections::MajorOpposingTeams */
    using pointer = GameEffects::Collections::MajorOpposingTeams *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > >;
    // XP2 declaration 0x245daf0
    Allocator();
    // XP2 declaration 0x245dde0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> &);
    // XP2 declaration 0x245ded0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::MajorOpposingTeams *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::MajorOpposingTeams>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::MajorPlayers> {
public:
    /* template argument T = GameEffects::Collections::MajorPlayers */
    using pointer = GameEffects::Collections::MajorPlayers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > >;
    // XP2 declaration 0x245f010
    Allocator();
    // XP2 declaration 0x245f310
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> &);
    // XP2 declaration 0x245f400
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::MajorPlayers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::MajorPlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::MajorTeams> {
public:
    /* template argument T = GameEffects::Collections::MajorTeams */
    using pointer = GameEffects::Collections::MajorTeams *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > >;
    // XP2 declaration 0x245f910
    Allocator();
    // XP2 declaration 0x245fc20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> &);
    // XP2 declaration 0x245fa30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::MajorTeams *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::MajorTeams>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AllianceGrantSharedVis> {
public:
    /* template argument T = GameEffects::Effects::AllianceGrantSharedVis */
    using pointer = GameEffects::Effects::AllianceGrantSharedVis *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > >;
    // XP2 declaration 0x25976b0
    Allocator();
    // XP2 declaration 0x2597810
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> &);
    // XP2 declaration 0x25976f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AllianceGrantSharedVis *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AllianceGrantSharedVis>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> {
public:
    /* template argument T = GameEffects::Effects::AlliancePlayerCultureSharingWithAlly */
    using pointer = GameEffects::Effects::AlliancePlayerCultureSharingWithAlly *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > >;
    // XP2 declaration 0x2597c40
    Allocator();
    // XP2 declaration 0x2597d80
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> &);
    // XP2 declaration 0x2597e80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AlliancePlayerCultureSharingWithAlly *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> {
public:
    /* template argument T = GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary */
    using pointer = GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > >;
    // XP2 declaration 0x25981a0
    Allocator();
    // XP2 declaration 0x25982f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> &);
    // XP2 declaration 0x25981e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> {
public:
    /* template argument T = GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion */
    using pointer = GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > >;
    // XP2 declaration 0x2599c80
    Allocator();
    // XP2 declaration 0x2599dd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> &);
    // XP2 declaration 0x2599cc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> {
public:
    /* template argument T = GameEffects::Effects::AlliancePlayerReligiousPressure */
    using pointer = GameEffects::Effects::AlliancePlayerReligiousPressure *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > >;
    // XP2 declaration 0x2598700
    Allocator();
    // XP2 declaration 0x2598840
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> &);
    // XP2 declaration 0x2598940
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AlliancePlayerReligiousPressure *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> {
public:
    /* template argument T = GameEffects::Effects::AlliancePlayerResearchAgreement */
    using pointer = GameEffects::Effects::AlliancePlayerResearchAgreement *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > >;
    // XP2 declaration 0x2598c60
    Allocator();
    // XP2 declaration 0x2598da0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> &);
    // XP2 declaration 0x2598ea0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AlliancePlayerResearchAgreement *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> {
public:
    /* template argument T = GameEffects::Effects::AlliancePlayerScienceForAllyTechs */
    using pointer = GameEffects::Effects::AlliancePlayerScienceForAllyTechs *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > >;
    // XP2 declaration 0x25991c0
    Allocator();
    // XP2 declaration 0x2599310
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> &);
    // XP2 declaration 0x2599200
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AlliancePlayerScienceForAllyTechs *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> {
public:
    /* template argument T = GameEffects::Effects::AlliancePlayerTourismSharingWithAlly */
    using pointer = GameEffects::Effects::AlliancePlayerTourismSharingWithAlly *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > >;
    // XP2 declaration 0x2599720
    Allocator();
    // XP2 declaration 0x2599870
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> &);
    // XP2 declaration 0x2599760
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AlliancePlayerTourismSharingWithAlly *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> {
public:
    /* template argument T = GameEffects::Effects::AlliancePlayersShareSuzerain */
    using pointer = GameEffects::Effects::AlliancePlayersShareSuzerain *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > >;
    // XP2 declaration 0x259a1d0
    Allocator();
    // XP2 declaration 0x259a330
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> &);
    // XP2 declaration 0x259a210
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AlliancePlayersShareSuzerain *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::ImprovementAdjacency> {
public:
    /* template argument T = GameEffects::Effects::ImprovementAdjacency */
    using pointer = GameEffects::Effects::ImprovementAdjacency *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > >;
    // XP2 declaration 0x24f4390
    Allocator();
    // XP2 declaration 0x24f4520
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> &);
    // XP2 declaration 0x24f4620
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::ImprovementAdjacency *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::ImprovementAdjacency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> {
public:
    /* template argument T = GameEffects::Effects::KillEmergencyTargetSpyInCity */
    using pointer = GameEffects::Effects::KillEmergencyTargetSpyInCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > >;
    // XP2 declaration 0x25a1d10
    Allocator();
    // XP2 declaration 0x25a1e60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> &);
    // XP2 declaration 0x25a1f60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::KillEmergencyTargetSpyInCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> {
public:
    /* template argument T = GameEffects::Effects::MapRemoveCliffsInDirection */
    using pointer = GameEffects::Effects::MapRemoveCliffsInDirection *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > >;
    // XP2 declaration 0x24f4960
    Allocator();
    // XP2 declaration 0x24f4ac0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> &);
    // XP2 declaration 0x24f49a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::MapRemoveCliffsInDirection *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::MapRemoveCliffsInDirection>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::NaturalWonderRelic> {
public:
    /* template argument T = GameEffects::Effects::NaturalWonderRelic */
    using pointer = GameEffects::Effects::NaturalWonderRelic *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > >;
    // XP2 declaration 0x24f4ec0
    Allocator();
    // XP2 declaration 0x24f5010
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> &);
    // XP2 declaration 0x24f5100
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::NaturalWonderRelic *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::NaturalWonderRelic>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Alliance>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Alliance> {
public:
    /* template argument T = GameEffects::Objects::Alliance */
    using pointer = GameEffects::Objects::Alliance *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > >;
    // XP2 declaration 0x2623d40
    Allocator();
    // XP2 declaration 0x2623f00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> &);
    // XP2 declaration 0x2623ff0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Alliance>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::Alliance *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Alliance>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Alliance>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Improvement>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Improvement> {
public:
    /* template argument T = GameEffects::Objects::Improvement */
    using pointer = GameEffects::Objects::Improvement *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > >;
    // XP2 declaration 0x2623a40
    Allocator();
    // XP2 declaration 0x2623c10
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> &);
    // XP2 declaration 0x2623a50
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Improvement>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::Improvement *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Improvement>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Improvement>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> {
public:
    /* template argument T = GameEffects::Requirements::AllianceAtWarWithCombatTarget */
    using pointer = GameEffects::Requirements::AllianceAtWarWithCombatTarget *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > >;
    // XP2 declaration 0x25a44d0
    Allocator();
    // XP2 declaration 0x25a4700
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> &);
    // XP2 declaration 0x25a4510
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::AllianceAtWarWithCombatTarget *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> {
public:
    /* template argument T = GameEffects::Requirements::AllianceCityHasRouteBetweenAllies */
    using pointer = GameEffects::Requirements::AllianceCityHasRouteBetweenAllies *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > >;
    // XP2 declaration 0x25a4cb0
    Allocator();
    // XP2 declaration 0x25a4ee0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> &);
    // XP2 declaration 0x25a4fd0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::AllianceCityHasRouteBetweenAllies *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> {
public:
    /* template argument T = GameEffects::Requirements::AllianceNotCombatTargetReligion */
    using pointer = GameEffects::Requirements::AllianceNotCombatTargetReligion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > >;
    // XP2 declaration 0x25b0a70
    Allocator();
    // XP2 declaration 0x25b0c90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> &);
    // XP2 declaration 0x25b0d80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::AllianceNotCombatTargetReligion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> {
public:
    /* template argument T = GameEffects::Requirements::AllianceSharesSecretSociety */
    using pointer = GameEffects::Requirements::AllianceSharesSecretSociety *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > >;
    // XP2 declaration 0x25a54e0
    Allocator();
    // XP2 declaration 0x25a5710
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> &);
    // XP2 declaration 0x25a5800
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::AllianceSharesSecretSociety *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AllianceSharesSecretSociety>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::MapHasFeature> {
public:
    /* template argument T = GameEffects::Requirements::MapHasFeature */
    using pointer = GameEffects::Requirements::MapHasFeature *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > >;
    // XP2 declaration 0x2511ac0
    Allocator();
    // XP2 declaration 0x2511ce0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> &);
    // XP2 declaration 0x2511dd0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::MapHasFeature *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::MapHasFeature>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::Met>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::Met> {
public:
    /* template argument T = GameEffects::Requirements::Met */
    using pointer = GameEffects::Requirements::Met *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > >;
    // XP2 declaration 0x24541a0
    Allocator();
    // XP2 declaration 0x24543d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::Met> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::Met> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::Met> &);
    // XP2 declaration 0x24541e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::Met>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::Met *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::Met>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::Met>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::NearCultureBorder> {
public:
    /* template argument T = GameEffects::Requirements::NearCultureBorder */
    using pointer = GameEffects::Requirements::NearCultureBorder *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > >;
    // XP2 declaration 0x25b4c20
    Allocator();
    // XP2 declaration 0x25b4e60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> &);
    // XP2 declaration 0x25b4c60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::NearCultureBorder *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::NearCultureBorder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::NearCultureBorder, GameEffects::Memory::Allocator<GameEffects::Requirements::NearCultureBorder> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > > &);
    // XP2 declaration 0x2561c90
    void Allocator<GameEffects::Collections::AllianceCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > > &);
    // XP2 declaration 0x2561ce0
    ~Allocator();
    // XP2 declaration 0x2561ca0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2561e50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > > &);
    // XP2 declaration 0x2562590
    void Allocator<GameEffects::Collections::AllianceCombats>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > > &);
    // XP2 declaration 0x25625e0
    ~Allocator();
    // XP2 declaration 0x25625a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2562750
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceCombats, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > > &);
    // XP2 declaration 0x2562ff0
    void Allocator<GameEffects::Collections::AllianceDistricts>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > > &);
    // XP2 declaration 0x2563040
    ~Allocator();
    // XP2 declaration 0x2563000
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25631b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > > &);
    // XP2 declaration 0x25638c0
    void Allocator<GameEffects::Collections::AlliancePlayers>(const GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > > &);
    // XP2 declaration 0x2563910
    ~Allocator();
    // XP2 declaration 0x25638d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2563a80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AlliancePlayers, GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > > &);
    // XP2 declaration 0x25641a0
    void Allocator<GameEffects::Collections::AllianceTradeRoutes>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > > &);
    // XP2 declaration 0x25641f0
    ~Allocator();
    // XP2 declaration 0x25641b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25643d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTradeRoutes, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > > &);
    // XP2 declaration 0x2564ce0
    void Allocator<GameEffects::Collections::AllianceTrainedUnits>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > > &);
    // XP2 declaration 0x2564d30
    ~Allocator();
    // XP2 declaration 0x2564cf0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2564ea0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceTrainedUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > > &);
    // XP2 declaration 0x2565690
    void Allocator<GameEffects::Collections::AllianceUnits>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > > &);
    // XP2 declaration 0x25656e0
    ~Allocator();
    // XP2 declaration 0x25656a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2565850
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllianceUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > > &);
    // XP2 declaration 0x245d4a0
    void Allocator<GameEffects::Collections::MajorOpposingPlayers>(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > > &);
    // XP2 declaration 0x245d4f0
    ~Allocator();
    // XP2 declaration 0x245d4b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x245d680
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > > &);
    // XP2 declaration 0x245dda0
    void Allocator<GameEffects::Collections::MajorOpposingTeams>(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > > &);
    // XP2 declaration 0x245ddf0
    ~Allocator();
    // XP2 declaration 0x245ddb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x245df90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorOpposingTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > > &);
    // XP2 declaration 0x245f2d0
    void Allocator<GameEffects::Collections::MajorPlayers>(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > > &);
    // XP2 declaration 0x245f320
    ~Allocator();
    // XP2 declaration 0x245f2e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x245f4c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > > &);
    // XP2 declaration 0x245fbe0
    void Allocator<GameEffects::Collections::MajorTeams>(const GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > > &);
    // XP2 declaration 0x245fc30
    ~Allocator();
    // XP2 declaration 0x245fbf0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x245fdc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::MajorTeams, GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > > &);
    // XP2 declaration 0x25977d0
    void Allocator<GameEffects::Effects::AllianceGrantSharedVis>(const GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > > &);
    // XP2 declaration 0x2597830
    ~Allocator();
    // XP2 declaration 0x25977e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2597980
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AllianceGrantSharedVis, GameEffects::Memory::Allocator<GameEffects::Effects::AllianceGrantSharedVis> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > > &);
    // XP2 declaration 0x2597d50
    void Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly>(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > > &);
    // XP2 declaration 0x2597da0
    ~Allocator();
    // XP2 declaration 0x2597d60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2597ee0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerCultureSharingWithAlly> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > > &);
    // XP2 declaration 0x25982c0
    void Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary>(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > > &);
    // XP2 declaration 0x2598310
    ~Allocator();
    // XP2 declaration 0x25982d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2598440
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerEnvoyPointsPerAllyTributary> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > > &);
    // XP2 declaration 0x2599da0
    void Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion>(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > > &);
    // XP2 declaration 0x2599df0
    ~Allocator();
    // XP2 declaration 0x2599db0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2599f20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerFaithIncomeFromAllyReligion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > > &);
    // XP2 declaration 0x2598810
    void Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure>(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > > &);
    // XP2 declaration 0x2598860
    ~Allocator();
    // XP2 declaration 0x2598820
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25989a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerReligiousPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerReligiousPressure> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > > &);
    // XP2 declaration 0x2598d70
    void Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement>(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > > &);
    // XP2 declaration 0x2598dc0
    ~Allocator();
    // XP2 declaration 0x2598d80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2598f00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerResearchAgreement, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerResearchAgreement> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > > &);
    // XP2 declaration 0x25992e0
    void Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs>(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > > &);
    // XP2 declaration 0x2599330
    ~Allocator();
    // XP2 declaration 0x25992f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2599460
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerScienceForAllyTechs, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerScienceForAllyTechs> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > > &);
    // XP2 declaration 0x2599840
    void Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly>(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > > &);
    // XP2 declaration 0x2599890
    ~Allocator();
    // XP2 declaration 0x2599850
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25999c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayerTourismSharingWithAlly> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > > &);
    // XP2 declaration 0x259a2f0
    void Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain>(const GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > > &);
    // XP2 declaration 0x259a350
    ~Allocator();
    // XP2 declaration 0x259a300
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259a480
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AlliancePlayersShareSuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::AlliancePlayersShareSuzerain> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > > &);
    // XP2 declaration 0x24f44e0
    void Allocator<GameEffects::Effects::ImprovementAdjacency>(const GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > > &);
    // XP2 declaration 0x24f4540
    ~Allocator();
    // XP2 declaration 0x24f44f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f46a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::ImprovementAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::ImprovementAdjacency> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > > &);
    // XP2 declaration 0x25a1e20
    void Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity>(const GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > > &);
    // XP2 declaration 0x25a1e80
    ~Allocator();
    // XP2 declaration 0x25a1e30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a1fc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::KillEmergencyTargetSpyInCity, GameEffects::Memory::Allocator<GameEffects::Effects::KillEmergencyTargetSpyInCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > > &);
    // XP2 declaration 0x24f4a80
    void Allocator<GameEffects::Effects::MapRemoveCliffsInDirection>(const GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > > &);
    // XP2 declaration 0x24f4ae0
    ~Allocator();
    // XP2 declaration 0x24f4a90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f4c00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::MapRemoveCliffsInDirection, GameEffects::Memory::Allocator<GameEffects::Effects::MapRemoveCliffsInDirection> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > > &);
    // XP2 declaration 0x24f4fd0
    void Allocator<GameEffects::Effects::NaturalWonderRelic>(const GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > > &);
    // XP2 declaration 0x24f5030
    ~Allocator();
    // XP2 declaration 0x24f4fe0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f5160
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::NaturalWonderRelic, GameEffects::Memory::Allocator<GameEffects::Effects::NaturalWonderRelic> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > > &);
    // XP2 declaration 0x2623ec0
    void Allocator<GameEffects::Objects::Alliance>(const GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > > &);
    // XP2 declaration 0x2623f10
    ~Allocator();
    // XP2 declaration 0x2623ed0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2624030
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Alliance, GameEffects::Memory::Allocator<GameEffects::Objects::Alliance> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > > &);
    // XP2 declaration 0x2623bd0
    void Allocator<GameEffects::Objects::Improvement>(const GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > > &);
    // XP2 declaration 0x2623c20
    ~Allocator();
    // XP2 declaration 0x2623be0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2623d30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Improvement, GameEffects::Memory::Allocator<GameEffects::Objects::Improvement> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > > &);
    // XP2 declaration 0x25a46c0
    void Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget>(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > > &);
    // XP2 declaration 0x25a4710
    ~Allocator();
    // XP2 declaration 0x25a46d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a4840
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceAtWarWithCombatTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceAtWarWithCombatTarget> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > > &);
    // XP2 declaration 0x25a4ea0
    void Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies>(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > > &);
    // XP2 declaration 0x25a4ef0
    ~Allocator();
    // XP2 declaration 0x25a4eb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a5070
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > > &);
    // XP2 declaration 0x25b0c50
    void Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > > &);
    // XP2 declaration 0x25b0ca0
    ~Allocator();
    // XP2 declaration 0x25b0c60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b0de0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceNotCombatTargetReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceNotCombatTargetReligion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > > &);
    // XP2 declaration 0x25a56d0
    void Allocator<GameEffects::Requirements::AllianceSharesSecretSociety>(const GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > > &);
    // XP2 declaration 0x25a5720
    ~Allocator();
    // XP2 declaration 0x25a56e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a58a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::AllianceSharesSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::AllianceSharesSecretSociety> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > > &);
    // XP2 declaration 0x2511ca0
    void Allocator<GameEffects::Requirements::MapHasFeature>(const GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > > &);
    // XP2 declaration 0x2511cf0
    ~Allocator();
    // XP2 declaration 0x2511cb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2511e30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::MapHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::MapHasFeature> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > > &);
    // XP2 declaration 0x2454390
    void Allocator<GameEffects::Requirements::Met>(const GameEffects::Memory::Allocator<GameEffects::Requirements::Met> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > > &);
    // XP2 declaration 0x24543e0
    ~Allocator();
    // XP2 declaration 0x24543a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2454510
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::Met, GameEffects::Memory::Allocator<GameEffects::Requirements::Met> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> >
namespace GameEffects::Memory {
struct Allocator<std::__1::shared_ptr<GameEffects::IRequirement> > {
public:
    /* template argument T = std::__1::shared_ptr<GameEffects::IRequirement> */
    using size_type = size_t;
    using pointer = std::__1::shared_ptr<GameEffects::IRequirement> *;
    using const_pointer = const std::__1::shared_ptr<GameEffects::IRequirement> *;
    // XP2 declaration 0x244c4b0
    Allocator();
    // XP2 declaration 0x244cd10
    Allocator(const GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> > & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> > & operator=(const GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> > &);
    // XP2 declaration 0x243a1a0
    ~Allocator();
    // XP2 declaration 0x244c630
    GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirement> >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x243a1c0
    void deallocate(std::__1::shared_ptr<GameEffects::IRequirement> * ptr, size_type n);
    // XP2 declaration 0x244c660
    void construct<std::__1::shared_ptr<GameEffects::IRequirement>, std::__1::shared_ptr<GameEffects::IRequirement> >(std::__1::shared_ptr<GameEffects::IRequirement> * p, std::__1::shared_ptr<GameEffects::IRequirement> && args);
    // XP2 declaration 0x244c900
    void construct<std::__1::shared_ptr<GameEffects::IRequirement>, const std::__1::shared_ptr<GameEffects::IRequirement> &>(std::__1::shared_ptr<GameEffects::IRequirement> * p, const std::__1::shared_ptr<GameEffects::IRequirement> & args);
    // XP2 declaration 0x244f7e0
    void construct<std::__1::shared_ptr<GameEffects::IRequirement>, std::__1::shared_ptr<GameEffects::IRequirement> &>(std::__1::shared_ptr<GameEffects::IRequirement> * p, std::__1::shared_ptr<GameEffects::IRequirement> & args);
    // XP2 declaration 0x2453d00
    void construct<std::__1::shared_ptr<GameEffects::IRequirement>>(std::__1::shared_ptr<GameEffects::IRequirement> * p);
    // XP2 declaration 0x243a1b0
    void destroy<std::__1::shared_ptr<GameEffects::IRequirement> >(std::__1::shared_ptr<GameEffects::IRequirement> * p);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirementSet> >
namespace GameEffects::Memory {
struct Allocator<std::__1::shared_ptr<GameEffects::IRequirementSet> > {
public:
    /* template argument T = std::__1::shared_ptr<GameEffects::IRequirementSet> */
    using size_type = size_t;
    using pointer = std::__1::shared_ptr<GameEffects::IRequirementSet> *;
    using const_pointer = const std::__1::shared_ptr<GameEffects::IRequirementSet> *;
    // XP2 declaration 0x244fab0
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirementSet> > &);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirementSet> > & operator=(const GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirementSet> > &);
    // XP2 declaration 0x243a470
    ~Allocator();
    // XP2 declaration 0x244fc20
    GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IRequirementSet> >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x243a490
    void deallocate(std::__1::shared_ptr<GameEffects::IRequirementSet> * ptr, size_type n);
    // XP2 declaration 0x244fc50
    void construct<std::__1::shared_ptr<GameEffects::IRequirementSet>, std::__1::shared_ptr<GameEffects::IRequirementSet> >(std::__1::shared_ptr<GameEffects::IRequirementSet> * p, std::__1::shared_ptr<GameEffects::IRequirementSet> && args);
    // XP2 declaration 0x244fd50
    void construct<std::__1::shared_ptr<GameEffects::IRequirementSet>, std::__1::shared_ptr<GameEffects::IRequirementSet> &>(std::__1::shared_ptr<GameEffects::IRequirementSet> * p, std::__1::shared_ptr<GameEffects::IRequirementSet> & args);
    // XP2 declaration 0x244fe60
    void construct<std::__1::shared_ptr<GameEffects::IRequirementSet>, const std::__1::shared_ptr<GameEffects::IRequirementSet> &>(std::__1::shared_ptr<GameEffects::IRequirementSet> * p, const std::__1::shared_ptr<GameEffects::IRequirementSet> & args);
    // XP2 declaration 0x2453d90
    void construct<std::__1::shared_ptr<GameEffects::IRequirementSet>>(std::__1::shared_ptr<GameEffects::IRequirementSet> * p);
    // XP2 declaration 0x243a480
    void destroy<std::__1::shared_ptr<GameEffects::IRequirementSet> >(std::__1::shared_ptr<GameEffects::IRequirementSet> * p);
};
}
#endif // XP2 scaffold
