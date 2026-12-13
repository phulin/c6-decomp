#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerDistricts> {
public:
    /* template argument T = GameEffects::Collections::PlayerDistricts */
    using pointer = GameEffects::Collections::PlayerDistricts *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > >;
    // XP2 declaration 0x256daf0
    Allocator();
    // XP2 declaration 0x256dde0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> &);
    // XP2 declaration 0x256ded0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerDistricts *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerGovernors> {
public:
    /* template argument T = GameEffects::Collections::PlayerGovernors */
    using pointer = GameEffects::Collections::PlayerGovernors *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > >;
    // XP2 declaration 0x256e3c0
    Allocator();
    // XP2 declaration 0x256e6c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> &);
    // XP2 declaration 0x256e4e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerGovernors *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerGovernors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDominationVictory> {
public:
    /* template argument T = GameEffects::Requirements::PlayerDominationVictory */
    using pointer = GameEffects::Requirements::PlayerDominationVictory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > >;
    // XP2 declaration 0x25bea50
    Allocator();
    // XP2 declaration 0x25bec80
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> &);
    // XP2 declaration 0x25bed70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerDominationVictory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerDominationVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerEnvironment> {
public:
    /* template argument T = GameEffects::Requirements::PlayerEnvironment */
    using pointer = GameEffects::Requirements::PlayerEnvironment *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > >;
    // XP2 declaration 0x251a2a0
    Allocator();
    // XP2 declaration 0x251a4d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> &);
    // XP2 declaration 0x251a2e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerEnvironment *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerEnvironment>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerEraAtLeast> {
public:
    /* template argument T = GameEffects::Requirements::PlayerEraAtLeast */
    using pointer = GameEffects::Requirements::PlayerEraAtLeast *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > >;
    // XP2 declaration 0x251aab0
    Allocator();
    // XP2 declaration 0x251acd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> &);
    // XP2 declaration 0x251adc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerEraAtLeast *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerEraAtLeast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerExploitation> {
public:
    /* template argument T = GameEffects::Requirements::PlayerExploitation */
    using pointer = GameEffects::Requirements::PlayerExploitation *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > >;
    // XP2 declaration 0x251b2c0
    Allocator();
    // XP2 declaration 0x251b4f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> &);
    // XP2 declaration 0x251b5e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerExploitation *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerExploitation>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerExplorationLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerExplorationLead */
    using pointer = GameEffects::Requirements::PlayerExplorationLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > >;
    // XP2 declaration 0x251bae0
    Allocator();
    // XP2 declaration 0x251bd10
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> &);
    // XP2 declaration 0x251bb20
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerExplorationLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerExplorationLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerFavorLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerFavorLead */
    using pointer = GameEffects::Requirements::PlayerFavorLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > >;
    // XP2 declaration 0x262f190
    Allocator();
    // XP2 declaration 0x262f3c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> &);
    // XP2 declaration 0x262f1d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerFavorLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerFavorLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerFinishedResearch> {
public:
    /* template argument T = GameEffects::Requirements::PlayerFinishedResearch */
    using pointer = GameEffects::Requirements::PlayerFinishedResearch *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > >;
    // XP2 declaration 0x251c2f0
    Allocator();
    // XP2 declaration 0x251c510
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> &);
    // XP2 declaration 0x251c600
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerFinishedResearch *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerFinishedResearch>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> {
public:
    /* template argument T = GameEffects::Requirements::PlayerFoundedNoReligion */
    using pointer = GameEffects::Requirements::PlayerFoundedNoReligion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > >;
    // XP2 declaration 0x25bf2d0
    Allocator();
    // XP2 declaration 0x25bf500
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> &);
    // XP2 declaration 0x25bf310
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerFoundedNoReligion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerFoundedNoReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> {
public:
    /* template argument T = GameEffects::Requirements::PlayerFoundedOurReligion */
    using pointer = GameEffects::Requirements::PlayerFoundedOurReligion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > >;
    // XP2 declaration 0x251cf20
    Allocator();
    // XP2 declaration 0x251d150
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> &);
    // XP2 declaration 0x251cf60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerFoundedOurReligion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerFoundedOurReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> {
public:
    /* template argument T = GameEffects::Requirements::PlayerFoundedReligionWithBelief */
    using pointer = GameEffects::Requirements::PlayerFoundedReligionWithBelief *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > >;
    // XP2 declaration 0x251d730
    Allocator();
    // XP2 declaration 0x251d960
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> &);
    // XP2 declaration 0x251d770
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerFoundedReligionWithBelief *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> {
public:
    /* template argument T = GameEffects::Requirements::PlayerGotFirstPlaceInEmergency */
    using pointer = GameEffects::Requirements::PlayerGotFirstPlaceInEmergency *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > >;
    // XP2 declaration 0x262f9a0
    Allocator();
    // XP2 declaration 0x262fbd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> &);
    // XP2 declaration 0x262f9e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerGotFirstPlaceInEmergency *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerGotGreatPerson> {
public:
    /* template argument T = GameEffects::Requirements::PlayerGotGreatPerson */
    using pointer = GameEffects::Requirements::PlayerGotGreatPerson *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > >;
    // XP2 declaration 0x25bfae0
    Allocator();
    // XP2 declaration 0x25bfd00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> &);
    // XP2 declaration 0x25bfdf0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerGotGreatPerson *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerGotGreatPerson>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> {
public:
    /* template argument T = GameEffects::Requirements::PlayerGotHighTierScoreInEmergency */
    using pointer = GameEffects::Requirements::PlayerGotHighTierScoreInEmergency *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > >;
    // XP2 declaration 0x2630180
    Allocator();
    // XP2 declaration 0x26303b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> &);
    // XP2 declaration 0x26301c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerGotHighTierScoreInEmergency *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> {
public:
    /* template argument T = GameEffects::Requirements::PlayerGotLowTierScoreInEmergency */
    using pointer = GameEffects::Requirements::PlayerGotLowTierScoreInEmergency *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > >;
    // XP2 declaration 0x2630960
    Allocator();
    // XP2 declaration 0x2630b80
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> &);
    // XP2 declaration 0x2630c70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerGotLowTierScoreInEmergency *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHandicapAtOrAbove */
    using pointer = GameEffects::Requirements::PlayerHandicapAtOrAbove *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > >;
    // XP2 declaration 0x251e140
    Allocator();
    // XP2 declaration 0x251e360
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> &);
    // XP2 declaration 0x251e180
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHandicapAtOrAbove *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHappinessLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHappinessLead */
    using pointer = GameEffects::Requirements::PlayerHappinessLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > >;
    // XP2 declaration 0x25c02f0
    Allocator();
    // XP2 declaration 0x25c0530
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> &);
    // XP2 declaration 0x25c0620
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHappinessLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHappinessLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel */
    using pointer = GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > >;
    // XP2 declaration 0x25c0b90
    Allocator();
    // XP2 declaration 0x25c0dd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> &);
    // XP2 declaration 0x25c0bd0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasAtLeastNumBuildings */
    using pointer = GameEffects::Requirements::PlayerHasAtLeastNumBuildings *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > >;
    // XP2 declaration 0x251e930
    Allocator();
    // XP2 declaration 0x251eb60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> &);
    // XP2 declaration 0x251ec50
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasAtLeastNumBuildings *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasAtLeastNumCities */
    using pointer = GameEffects::Requirements::PlayerHasAtLeastNumCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > >;
    // XP2 declaration 0x25c1400
    Allocator();
    // XP2 declaration 0x25c1630
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> &);
    // XP2 declaration 0x25c1720
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasAtLeastNumCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits */
    using pointer = GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > >;
    // XP2 declaration 0x251f190
    Allocator();
    // XP2 declaration 0x251f3b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> &);
    // XP2 declaration 0x251f4a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasBuilding> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasBuilding */
    using pointer = GameEffects::Requirements::PlayerHasBuilding *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > >;
    // XP2 declaration 0x25c1c70
    Allocator();
    // XP2 declaration 0x25c1ea0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> &);
    // XP2 declaration 0x25c1cb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasBuilding *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasBuilding>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent */
    using pointer = GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > >;
    // XP2 declaration 0x25c2480
    Allocator();
    // XP2 declaration 0x25c26b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> &);
    // XP2 declaration 0x25c24c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasCivic> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasCivic */
    using pointer = GameEffects::Requirements::PlayerHasCivic *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > >;
    // XP2 declaration 0x251f9b0
    Allocator();
    // XP2 declaration 0x251fbd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> &);
    // XP2 declaration 0x251fcc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasCivic *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasCivic>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait */
    using pointer = GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > >;
    // XP2 declaration 0x2520dc0
    Allocator();
    // XP2 declaration 0x2520fd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> &);
    // XP2 declaration 0x25210c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasCompStompVictory */
    using pointer = GameEffects::Requirements::PlayerHasCompStompVictory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > >;
    // XP2 declaration 0x2521850
    Allocator();
    // XP2 declaration 0x2521a90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> &);
    // XP2 declaration 0x2521890
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasCompStompVictory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasCompStompVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasCompletedProject> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasCompletedProject */
    using pointer = GameEffects::Requirements::PlayerHasCompletedProject *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > >;
    // XP2 declaration 0x2522a20
    Allocator();
    // XP2 declaration 0x2522c50
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> &);
    // XP2 declaration 0x2522d40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasCompletedProject *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasCompletedProject>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasDarkAge> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasDarkAge */
    using pointer = GameEffects::Requirements::PlayerHasDarkAge *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > >;
    // XP2 declaration 0x25c2c90
    Allocator();
    // XP2 declaration 0x25c2eb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> &);
    // XP2 declaration 0x25c2fa0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasDarkAge *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasDarkAge>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasDesiredLuxury */
    using pointer = GameEffects::Requirements::PlayerHasDesiredLuxury *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > >;
    // XP2 declaration 0x2523450
    Allocator();
    // XP2 declaration 0x2523650
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> &);
    // XP2 declaration 0x2523740
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasDesiredLuxury *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasDistrict> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasDistrict */
    using pointer = GameEffects::Requirements::PlayerHasDistrict *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > >;
    // XP2 declaration 0x25c36a0
    Allocator();
    // XP2 declaration 0x25c38c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> &);
    // XP2 declaration 0x25c39b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasDistrict *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer */
    using pointer = GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > >;
    // XP2 declaration 0x25c3eb0
    Allocator();
    // XP2 declaration 0x25c40e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> &);
    // XP2 declaration 0x25c3ef0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasFeature> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasFeature */
    using pointer = GameEffects::Requirements::PlayerHasFeature *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > >;
    // XP2 declaration 0x2523d20
    Allocator();
    // XP2 declaration 0x2523f60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> &);
    // XP2 declaration 0x2523d60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasFeature *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasFeature>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > > &);
    // XP2 declaration 0x256dda0
    void Allocator<GameEffects::Collections::PlayerDistricts>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > > &);
    // XP2 declaration 0x256ddf0
    ~Allocator();
    // XP2 declaration 0x256ddb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x256df70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > > &);
    // XP2 declaration 0x256e680
    void Allocator<GameEffects::Collections::PlayerGovernors>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > > &);
    // XP2 declaration 0x256e6d0
    ~Allocator();
    // XP2 declaration 0x256e690
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x256e820
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerGovernors, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > > &);
    // XP2 declaration 0x25be390
    void Allocator<GameEffects::Requirements::PlayerDistrictThreshold>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > > &);
    // XP2 declaration 0x25be3e0
    ~Allocator();
    // XP2 declaration 0x25be3a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25be5a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDistrictThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDistrictThreshold> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > > &);
    // XP2 declaration 0x25bec40
    void Allocator<GameEffects::Requirements::PlayerDominationVictory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > > &);
    // XP2 declaration 0x25bec90
    ~Allocator();
    // XP2 declaration 0x25bec50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25bee50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerDominationVictory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > > &);
    // XP2 declaration 0x251a490
    void Allocator<GameEffects::Requirements::PlayerEnvironment>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > > &);
    // XP2 declaration 0x251a4e0
    ~Allocator();
    // XP2 declaration 0x251a4a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251a640
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEnvironment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEnvironment> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > > &);
    // XP2 declaration 0x251ac90
    void Allocator<GameEffects::Requirements::PlayerEraAtLeast>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > > &);
    // XP2 declaration 0x251ace0
    ~Allocator();
    // XP2 declaration 0x251aca0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251ae50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerEraAtLeast, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerEraAtLeast> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > > &);
    // XP2 declaration 0x251b4b0
    void Allocator<GameEffects::Requirements::PlayerExploitation>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > > &);
    // XP2 declaration 0x251b500
    ~Allocator();
    // XP2 declaration 0x251b4c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251b670
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExploitation, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExploitation> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > > &);
    // XP2 declaration 0x251bcd0
    void Allocator<GameEffects::Requirements::PlayerExplorationLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > > &);
    // XP2 declaration 0x251bd20
    ~Allocator();
    // XP2 declaration 0x251bce0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251be80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerExplorationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerExplorationLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > > &);
    // XP2 declaration 0x262f380
    void Allocator<GameEffects::Requirements::PlayerFavorLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > > &);
    // XP2 declaration 0x262f3d0
    ~Allocator();
    // XP2 declaration 0x262f390
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x262f530
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFavorLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFavorLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > > &);
    // XP2 declaration 0x251c4d0
    void Allocator<GameEffects::Requirements::PlayerFinishedResearch>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > > &);
    // XP2 declaration 0x251c520
    ~Allocator();
    // XP2 declaration 0x251c4e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251c6a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFinishedResearch, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFinishedResearch> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > > &);
    // XP2 declaration 0x25bf4c0
    void Allocator<GameEffects::Requirements::PlayerFoundedNoReligion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > > &);
    // XP2 declaration 0x25bf510
    ~Allocator();
    // XP2 declaration 0x25bf4d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25bf670
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedNoReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedNoReligion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > > &);
    // XP2 declaration 0x251d110
    void Allocator<GameEffects::Requirements::PlayerFoundedOurReligion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > > &);
    // XP2 declaration 0x251d160
    ~Allocator();
    // XP2 declaration 0x251d120
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251d2c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedOurReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedOurReligion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > > &);
    // XP2 declaration 0x251d920
    void Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > > &);
    // XP2 declaration 0x251d970
    ~Allocator();
    // XP2 declaration 0x251d930
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251dad0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerFoundedReligionWithBelief, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerFoundedReligionWithBelief> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > > &);
    // XP2 declaration 0x262fb90
    void Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > > &);
    // XP2 declaration 0x262fbe0
    ~Allocator();
    // XP2 declaration 0x262fba0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x262fd10
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > > &);
    // XP2 declaration 0x25bfcc0
    void Allocator<GameEffects::Requirements::PlayerGotGreatPerson>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > > &);
    // XP2 declaration 0x25bfd10
    ~Allocator();
    // XP2 declaration 0x25bfcd0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25bfe80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotGreatPerson> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > > &);
    // XP2 declaration 0x2630370
    void Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > > &);
    // XP2 declaration 0x26303c0
    ~Allocator();
    // XP2 declaration 0x2630380
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x26304f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotHighTierScoreInEmergency> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > > &);
    // XP2 declaration 0x2630b40
    void Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > > &);
    // XP2 declaration 0x2630b90
    ~Allocator();
    // XP2 declaration 0x2630b50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2630cd0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerGotLowTierScoreInEmergency> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > > &);
    // XP2 declaration 0x251e320
    void Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > > &);
    // XP2 declaration 0x251e370
    ~Allocator();
    // XP2 declaration 0x251e330
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251e4a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHandicapAtOrAbove, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHandicapAtOrAbove> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > > &);
    // XP2 declaration 0x25c04f0
    void Allocator<GameEffects::Requirements::PlayerHappinessLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > > &);
    // XP2 declaration 0x25c0540
    ~Allocator();
    // XP2 declaration 0x25c0500
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c0720
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHappinessLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHappinessLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > > &);
    // XP2 declaration 0x25c0d90
    void Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > > &);
    // XP2 declaration 0x25c0de0
    ~Allocator();
    // XP2 declaration 0x25c0da0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c0f80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > > &);
    // XP2 declaration 0x251eb20
    void Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > > &);
    // XP2 declaration 0x251eb70
    ~Allocator();
    // XP2 declaration 0x251eb30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251ed20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumBuildings, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumBuildings> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > > &);
    // XP2 declaration 0x25c15f0
    void Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > > &);
    // XP2 declaration 0x25c1640
    ~Allocator();
    // XP2 declaration 0x25c1600
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c1800
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > > &);
    // XP2 declaration 0x251f370
    void Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > > &);
    // XP2 declaration 0x251f3c0
    ~Allocator();
    // XP2 declaration 0x251f380
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251f540
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > > &);
    // XP2 declaration 0x25c1e60
    void Allocator<GameEffects::Requirements::PlayerHasBuilding>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > > &);
    // XP2 declaration 0x25c1eb0
    ~Allocator();
    // XP2 declaration 0x25c1e70
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c2010
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasBuilding, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasBuilding> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > > &);
    // XP2 declaration 0x25c2670
    void Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > > &);
    // XP2 declaration 0x25c26c0
    ~Allocator();
    // XP2 declaration 0x25c2680
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c2820
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > > &);
    // XP2 declaration 0x251fb90
    void Allocator<GameEffects::Requirements::PlayerHasCivic>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > > &);
    // XP2 declaration 0x251fbe0
    ~Allocator();
    // XP2 declaration 0x251fba0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x251fd50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivic, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivic> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > > &);
    // XP2 declaration 0x2520f90
    void Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > > &);
    // XP2 declaration 0x2520fe0
    ~Allocator();
    // XP2 declaration 0x2520fa0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2521120
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > > &);
    // XP2 declaration 0x2521a50
    void Allocator<GameEffects::Requirements::PlayerHasCompStompVictory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > > &);
    // XP2 declaration 0x2521aa0
    ~Allocator();
    // XP2 declaration 0x2521a60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2521c10
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompStompVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompStompVictory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > > &);
    // XP2 declaration 0x2522c10
    void Allocator<GameEffects::Requirements::PlayerHasCompletedProject>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > > &);
    // XP2 declaration 0x2522c60
    ~Allocator();
    // XP2 declaration 0x2522c20
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2522dd0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasCompletedProject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasCompletedProject> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > > &);
    // XP2 declaration 0x25c2e70
    void Allocator<GameEffects::Requirements::PlayerHasDarkAge>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > > &);
    // XP2 declaration 0x25c2ec0
    ~Allocator();
    // XP2 declaration 0x25c2e80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c3030
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDarkAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDarkAge> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > > &);
    // XP2 declaration 0x2523610
    void Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > > &);
    // XP2 declaration 0x2523660
    ~Allocator();
    // XP2 declaration 0x2523620
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25238b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDesiredLuxury, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDesiredLuxury> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > > &);
    // XP2 declaration 0x25c3880
    void Allocator<GameEffects::Requirements::PlayerHasDistrict>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > > &);
    // XP2 declaration 0x25c38d0
    ~Allocator();
    // XP2 declaration 0x25c3890
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c3a40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasDistrict, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasDistrict> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > > &);
    // XP2 declaration 0x25c40a0
    void Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > > &);
    // XP2 declaration 0x25c40f0
    ~Allocator();
    // XP2 declaration 0x25c40b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c4250
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > > &);
    // XP2 declaration 0x2523f20
    void Allocator<GameEffects::Requirements::PlayerHasFeature>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > > &);
    // XP2 declaration 0x2523f70
    ~Allocator();
    // XP2 declaration 0x2523f30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2524110
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasFeature, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasFeature> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
