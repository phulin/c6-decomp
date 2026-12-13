#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllDistricts> {
public:
    /* template argument T = GameEffects::Collections::AllDistricts */
    using pointer = GameEffects::Collections::AllDistricts *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > >;
    // XP2 declaration 0x2560ef0
    Allocator();
    // XP2 declaration 0x25611e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> &);
    // XP2 declaration 0x25612d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllDistricts *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyCapitalCities> {
public:
    /* template argument T = GameEffects::Collections::EmergencyCapitalCities */
    using pointer = GameEffects::Collections::EmergencyCapitalCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > >;
    // XP2 declaration 0x2566e20
    Allocator();
    // XP2 declaration 0x2567120
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> &);
    // XP2 declaration 0x2566f40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::EmergencyCapitalCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyCapitalCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyCities> {
public:
    /* template argument T = GameEffects::Collections::EmergencyCities */
    using pointer = GameEffects::Collections::EmergencyCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > >;
    // XP2 declaration 0x2567710
    Allocator();
    // XP2 declaration 0x2567a00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> &);
    // XP2 declaration 0x2567af0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::EmergencyCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyCombats> {
public:
    /* template argument T = GameEffects::Collections::EmergencyCombats */
    using pointer = GameEffects::Collections::EmergencyCombats *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > >;
    // XP2 declaration 0x2567fe0
    Allocator();
    // XP2 declaration 0x25682d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> &);
    // XP2 declaration 0x25683c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::EmergencyCombats *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::EmergencyCombats>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCombats, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AllDistrictsCultureBomb> {
public:
    /* template argument T = GameEffects::Effects::AllDistrictsCultureBomb */
    using pointer = GameEffects::Effects::AllDistrictsCultureBomb *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > >;
    // XP2 declaration 0x26166c0
    Allocator();
    // XP2 declaration 0x2616810
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> &);
    // XP2 declaration 0x2616900
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AllDistrictsCultureBomb *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AllDistrictsCultureBomb>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyArchaeology>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyBrokenPledge> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyBrokenPledge */
    using pointer = GameEffects::Effects::DiplomacyBrokenPledge *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > >;
    // XP2 declaration 0x259c9a0
    Allocator();
    // XP2 declaration 0x259cb40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> &);
    // XP2 declaration 0x259cc40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyBrokenPledge *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyBrokenPledge>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyBrokenPromise> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyBrokenPromise */
    using pointer = GameEffects::Effects::DiplomacyBrokenPromise *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > >;
    // XP2 declaration 0x24dc2a0
    Allocator();
    // XP2 declaration 0x24dc440
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> &);
    // XP2 declaration 0x24dc540
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyBrokenPromise *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyBrokenPromise>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyConvertCity> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyConvertCity */
    using pointer = GameEffects::Effects::DiplomacyConvertCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > >;
    // XP2 declaration 0x24dc860
    Allocator();
    // XP2 declaration 0x24dca00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> &);
    // XP2 declaration 0x24dcb00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyConvertCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyConvertCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyCulturalId> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyCulturalId */
    using pointer = GameEffects::Effects::DiplomacyCulturalId *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > >;
    // XP2 declaration 0x259b830
    Allocator();
    // XP2 declaration 0x259b9e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> &);
    // XP2 declaration 0x259bae0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyCulturalId *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyCulturalId>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyEspionage> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyEspionage */
    using pointer = GameEffects::Effects::DiplomacyEspionage *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > >;
    // XP2 declaration 0x24dce20
    Allocator();
    // XP2 declaration 0x24dcfd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> &);
    // XP2 declaration 0x24dce60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyEspionage *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyEspionage>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyForceIncursion> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyForceIncursion */
    using pointer = GameEffects::Effects::DiplomacyForceIncursion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > >;
    // XP2 declaration 0x24dd3e0
    Allocator();
    // XP2 declaration 0x24dd590
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> &);
    // XP2 declaration 0x24dd690
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyForceIncursion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyForceIncursion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyGovernments> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyGovernments */
    using pointer = GameEffects::Effects::DiplomacyGovernments *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > >;
    // XP2 declaration 0x24dd9b0
    Allocator();
    // XP2 declaration 0x24ddb70
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> &);
    // XP2 declaration 0x24dd9f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyGovernments *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyGovernments>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyKeptPledge> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyKeptPledge */
    using pointer = GameEffects::Effects::DiplomacyKeptPledge *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > >;
    // XP2 declaration 0x259cf60
    Allocator();
    // XP2 declaration 0x259d110
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> &);
    // XP2 declaration 0x259cfa0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyKeptPledge *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyKeptPledge>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyKeptPromise> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyKeptPromise */
    using pointer = GameEffects::Effects::DiplomacyKeptPromise *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > >;
    // XP2 declaration 0x24ddf80
    Allocator();
    // XP2 declaration 0x24de130
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> &);
    // XP2 declaration 0x24ddfc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyKeptPromise *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyKeptPromise>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyNewWarmonger> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyNewWarmonger */
    using pointer = GameEffects::Effects::DiplomacyNewWarmonger *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > >;
    // XP2 declaration 0x261c160
    Allocator();
    // XP2 declaration 0x261c300
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> &);
    // XP2 declaration 0x261c400
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyNewWarmonger *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyNewWarmonger>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyNoPledge> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyNoPledge */
    using pointer = GameEffects::Effects::DiplomacyNoPledge *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > >;
    // XP2 declaration 0x259d520
    Allocator();
    // XP2 declaration 0x259d6d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> &);
    // XP2 declaration 0x259d560
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyNoPledge *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyNoPledge>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyNoPromise> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyNoPromise */
    using pointer = GameEffects::Effects::DiplomacyNoPromise *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > >;
    // XP2 declaration 0x24de540
    Allocator();
    // XP2 declaration 0x24de6f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> &);
    // XP2 declaration 0x24de580
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyNoPromise *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyNoPromise>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyOneSidedTrades */
    using pointer = GameEffects::Effects::DiplomacyOneSidedTrades *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > >;
    // XP2 declaration 0x24deb00
    Allocator();
    // XP2 declaration 0x24deca0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> &);
    // XP2 declaration 0x24deda0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyOneSidedTrades *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyOneSidedTrades>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyRandomEffect> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyRandomEffect */
    using pointer = GameEffects::Effects::DiplomacyRandomEffect *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > >;
    // XP2 declaration 0x259dae0
    Allocator();
    // XP2 declaration 0x259dc80
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> &);
    // XP2 declaration 0x259dd80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyRandomEffect *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyRandomEffect>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacySettledCities> {
public:
    /* template argument T = GameEffects::Effects::DiplomacySettledCities */
    using pointer = GameEffects::Effects::DiplomacySettledCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > >;
    // XP2 declaration 0x24df0c0
    Allocator();
    // XP2 declaration 0x24df280
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> &);
    // XP2 declaration 0x24df100
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacySettledCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacySettledCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacySimpleEffect> {
public:
    /* template argument T = GameEffects::Effects::DiplomacySimpleEffect */
    using pointer = GameEffects::Effects::DiplomacySimpleEffect *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > >;
    // XP2 declaration 0x24df690
    Allocator();
    // XP2 declaration 0x24df820
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> &);
    // XP2 declaration 0x24df6d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacySimpleEffect *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacySimpleEffect>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyTension> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyTension */
    using pointer = GameEffects::Effects::DiplomacyTension *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > >;
    // XP2 declaration 0x261c720
    Allocator();
    // XP2 declaration 0x261c8e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> &);
    // XP2 declaration 0x261c760
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyTension *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyTension>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyThirdPartyEffects */
    using pointer = GameEffects::Effects::DiplomacyThirdPartyEffects *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > >;
    // XP2 declaration 0x24dfc10
    Allocator();
    // XP2 declaration 0x24dfdc0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> &);
    // XP2 declaration 0x24dfec0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyThirdPartyEffects *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyThirdPartyWarmonger */
    using pointer = GameEffects::Effects::DiplomacyThirdPartyWarmonger *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > >;
    // XP2 declaration 0x261ccf0
    Allocator();
    // XP2 declaration 0x261cea0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> &);
    // XP2 declaration 0x261cd30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyThirdPartyWarmonger *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyTradeRelations> {
public:
    /* template argument T = GameEffects::Effects::DiplomacyTradeRelations */
    using pointer = GameEffects::Effects::DiplomacyTradeRelations *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > >;
    // XP2 declaration 0x259e0a0
    Allocator();
    // XP2 declaration 0x259e250
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> &);
    // XP2 declaration 0x259e350
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DiplomacyTradeRelations *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DiplomacyTradeRelations>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DisableGrievanceDecay> {
public:
    /* template argument T = GameEffects::Effects::DisableGrievanceDecay */
    using pointer = GameEffects::Effects::DisableGrievanceDecay *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > >;
    // XP2 declaration 0x261d2b0
    Allocator();
    // XP2 declaration 0x261d400
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> &);
    // XP2 declaration 0x261d4f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DisableGrievanceDecay *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DisableGrievanceDecay>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DistrictAdjacency> {
public:
    /* template argument T = GameEffects::Effects::DistrictAdjacency */
    using pointer = GameEffects::Effects::DistrictAdjacency *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > >;
    // XP2 declaration 0x259e670
    Allocator();
    // XP2 declaration 0x259e7f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> &);
    // XP2 declaration 0x259e8f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DistrictAdjacency *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DistrictAdjacency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DoNothing> {
public:
    /* template argument T = GameEffects::Effects::DoNothing */
    using pointer = GameEffects::Effects::DoNothing *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > >;
    // XP2 declaration 0x243fba0
    Allocator();
    // XP2 declaration 0x243fcf0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> &);
    // XP2 declaration 0x243fde0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::DoNothing *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::DoNothing>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Factories::DynamicModifierFactory> {
public:
    /* template argument T = GameEffects::Factories::DynamicModifierFactory */
    using pointer = GameEffects::Factories::DynamicModifierFactory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > >;
    // XP2 declaration 0x241b8c0
    Allocator();
    // XP2 declaration 0x2440b50
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> &);
    // XP2 declaration 0x2440c40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Factories::DynamicModifierFactory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Factories::DynamicModifierFactory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Modifiers::DynamicModifier> {
public:
    /* template argument T = GameEffects::Modifiers::DynamicModifier */
    using pointer = GameEffects::Modifiers::DynamicModifier *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > >;
    // XP2 declaration 0x241b790
    Allocator();
    // XP2 declaration 0x2440020
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> & operator=(const GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> &);
    // XP2 declaration 0x2440110
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Modifiers::DynamicModifier *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Modifiers::DynamicModifier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::District>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::District> {
public:
    /* template argument T = GameEffects::Objects::District */
    using pointer = GameEffects::Objects::District *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > >;
    // XP2 declaration 0x26223e0
    Allocator();
    // XP2 declaration 0x26225c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::District> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::District> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::District> &);
    // XP2 declaration 0x26223f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::District>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::District *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::District>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::District>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Emergency>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Emergency> {
public:
    /* template argument T = GameEffects::Objects::Emergency */
    using pointer = GameEffects::Objects::Emergency *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > >;
    // XP2 declaration 0x2624040
    Allocator();
    // XP2 declaration 0x2624210
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> &);
    // XP2 declaration 0x2624050
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Emergency>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::Emergency *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Emergency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Emergency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::DistrictTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::DistrictTypeMatches */
    using pointer = GameEffects::Requirements::DistrictTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > >;
    // XP2 declaration 0x250c080
    Allocator();
    // XP2 declaration 0x250c2b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> &);
    // XP2 declaration 0x250c0c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::DistrictTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::DistrictTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > > &);
    // XP2 declaration 0x25611a0
    void Allocator<GameEffects::Collections::AllDistricts>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > > &);
    // XP2 declaration 0x25611f0
    ~Allocator();
    // XP2 declaration 0x25611b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2561370
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > > &);
    // XP2 declaration 0x25670e0
    void Allocator<GameEffects::Collections::EmergencyCapitalCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > > &);
    // XP2 declaration 0x2567130
    ~Allocator();
    // XP2 declaration 0x25670f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25672a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > > &);
    // XP2 declaration 0x25679c0
    void Allocator<GameEffects::Collections::EmergencyCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > > &);
    // XP2 declaration 0x2567a10
    ~Allocator();
    // XP2 declaration 0x25679d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2567b90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::EmergencyCities, GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > > &);
    // XP2 declaration 0x26167d0
    void Allocator<GameEffects::Effects::AllDistrictsCultureBomb>(const GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > > &);
    // XP2 declaration 0x2616830
    ~Allocator();
    // XP2 declaration 0x26167e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2616960
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AllDistrictsCultureBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AllDistrictsCultureBomb> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > > &);
    // XP2 declaration 0x24dbe40
    void Allocator<GameEffects::Effects::DiplomacyArchaeology>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > > &);
    // XP2 declaration 0x24dbea0
    ~Allocator();
    // XP2 declaration 0x24dbe50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24dbfe0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyArchaeology, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyArchaeology> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > > &);
    // XP2 declaration 0x259cb00
    void Allocator<GameEffects::Effects::DiplomacyBrokenPledge>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > > &);
    // XP2 declaration 0x259cb60
    ~Allocator();
    // XP2 declaration 0x259cb10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259cca0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPledge> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > > &);
    // XP2 declaration 0x24dc400
    void Allocator<GameEffects::Effects::DiplomacyBrokenPromise>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > > &);
    // XP2 declaration 0x24dc460
    ~Allocator();
    // XP2 declaration 0x24dc410
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24dc5a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyBrokenPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyBrokenPromise> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > > &);
    // XP2 declaration 0x24dc9c0
    void Allocator<GameEffects::Effects::DiplomacyConvertCity>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > > &);
    // XP2 declaration 0x24dca20
    ~Allocator();
    // XP2 declaration 0x24dc9d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24dcb60
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyConvertCity, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyConvertCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > > &);
    // XP2 declaration 0x259b9a0
    void Allocator<GameEffects::Effects::DiplomacyCulturalId>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > > &);
    // XP2 declaration 0x259ba00
    ~Allocator();
    // XP2 declaration 0x259b9b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259bb40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyCulturalId, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyCulturalId> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > > &);
    // XP2 declaration 0x24dcf90
    void Allocator<GameEffects::Effects::DiplomacyEspionage>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > > &);
    // XP2 declaration 0x24dcff0
    ~Allocator();
    // XP2 declaration 0x24dcfa0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24dd120
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyEspionage, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyEspionage> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > > &);
    // XP2 declaration 0x24dd550
    void Allocator<GameEffects::Effects::DiplomacyForceIncursion>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > > &);
    // XP2 declaration 0x24dd5b0
    ~Allocator();
    // XP2 declaration 0x24dd560
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24dd6f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyForceIncursion, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyForceIncursion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > > &);
    // XP2 declaration 0x24ddb30
    void Allocator<GameEffects::Effects::DiplomacyGovernments>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > > &);
    // XP2 declaration 0x24ddb90
    ~Allocator();
    // XP2 declaration 0x24ddb40
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ddcc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyGovernments, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyGovernments> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > > &);
    // XP2 declaration 0x259d0d0
    void Allocator<GameEffects::Effects::DiplomacyKeptPledge>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > > &);
    // XP2 declaration 0x259d130
    ~Allocator();
    // XP2 declaration 0x259d0e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259d260
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPledge> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > > &);
    // XP2 declaration 0x24de0f0
    void Allocator<GameEffects::Effects::DiplomacyKeptPromise>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > > &);
    // XP2 declaration 0x24de150
    ~Allocator();
    // XP2 declaration 0x24de100
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24de280
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyKeptPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyKeptPromise> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > > &);
    // XP2 declaration 0x261c2c0
    void Allocator<GameEffects::Effects::DiplomacyNewWarmonger>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > > &);
    // XP2 declaration 0x261c320
    ~Allocator();
    // XP2 declaration 0x261c2d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x261c460
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNewWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNewWarmonger> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > > &);
    // XP2 declaration 0x259d690
    void Allocator<GameEffects::Effects::DiplomacyNoPledge>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > > &);
    // XP2 declaration 0x259d6f0
    ~Allocator();
    // XP2 declaration 0x259d6a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259d820
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPledge, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPledge> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > > &);
    // XP2 declaration 0x24de6b0
    void Allocator<GameEffects::Effects::DiplomacyNoPromise>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > > &);
    // XP2 declaration 0x24de710
    ~Allocator();
    // XP2 declaration 0x24de6c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24de840
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyNoPromise, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyNoPromise> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > > &);
    // XP2 declaration 0x24dec60
    void Allocator<GameEffects::Effects::DiplomacyOneSidedTrades>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > > &);
    // XP2 declaration 0x24decc0
    ~Allocator();
    // XP2 declaration 0x24dec70
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24dee00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyOneSidedTrades, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyOneSidedTrades> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > > &);
    // XP2 declaration 0x259dc40
    void Allocator<GameEffects::Effects::DiplomacyRandomEffect>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > > &);
    // XP2 declaration 0x259dca0
    ~Allocator();
    // XP2 declaration 0x259dc50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259dde0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyRandomEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyRandomEffect> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > > &);
    // XP2 declaration 0x24df240
    void Allocator<GameEffects::Effects::DiplomacySettledCities>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > > &);
    // XP2 declaration 0x24df2a0
    ~Allocator();
    // XP2 declaration 0x24df250
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24df3d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySettledCities, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySettledCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > > &);
    // XP2 declaration 0x24df7e0
    void Allocator<GameEffects::Effects::DiplomacySimpleEffect>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > > &);
    // XP2 declaration 0x24df840
    ~Allocator();
    // XP2 declaration 0x24df7f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24df950
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacySimpleEffect, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacySimpleEffect> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > > &);
    // XP2 declaration 0x261c8a0
    void Allocator<GameEffects::Effects::DiplomacyTension>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > > &);
    // XP2 declaration 0x261c900
    ~Allocator();
    // XP2 declaration 0x261c8b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x261ca30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTension, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTension> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > > &);
    // XP2 declaration 0x24dfd80
    void Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > > &);
    // XP2 declaration 0x24dfde0
    ~Allocator();
    // XP2 declaration 0x24dfd90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24dff20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyEffects, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyEffects> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > > &);
    // XP2 declaration 0x261ce60
    void Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > > &);
    // XP2 declaration 0x261cec0
    ~Allocator();
    // XP2 declaration 0x261ce70
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x261cff0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyThirdPartyWarmonger, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyThirdPartyWarmonger> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > > &);
    // XP2 declaration 0x259e210
    void Allocator<GameEffects::Effects::DiplomacyTradeRelations>(const GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > > &);
    // XP2 declaration 0x259e270
    ~Allocator();
    // XP2 declaration 0x259e220
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259e3b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DiplomacyTradeRelations, GameEffects::Memory::Allocator<GameEffects::Effects::DiplomacyTradeRelations> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > > &);
    // XP2 declaration 0x261d3c0
    void Allocator<GameEffects::Effects::DisableGrievanceDecay>(const GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > > &);
    // XP2 declaration 0x261d420
    ~Allocator();
    // XP2 declaration 0x261d3d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x261d550
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DisableGrievanceDecay, GameEffects::Memory::Allocator<GameEffects::Effects::DisableGrievanceDecay> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > > &);
    // XP2 declaration 0x259e7c0
    void Allocator<GameEffects::Effects::DistrictAdjacency>(const GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > > &);
    // XP2 declaration 0x259e810
    ~Allocator();
    // XP2 declaration 0x259e7d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259e970
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DistrictAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::DistrictAdjacency> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > > &);
    // XP2 declaration 0x243fcb0
    void Allocator<GameEffects::Effects::DoNothing>(const GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > > &);
    // XP2 declaration 0x243fd10
    ~Allocator();
    // XP2 declaration 0x243fcc0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x243fe40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::DoNothing, GameEffects::Memory::Allocator<GameEffects::Effects::DoNothing> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > > &);
    // XP2 declaration 0x2440b20
    void Allocator<GameEffects::Factories::DynamicModifierFactory>(const GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > > &);
    // XP2 declaration 0x2440b70
    ~Allocator();
    // XP2 declaration 0x2440b30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2440c80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Factories::DynamicModifierFactory, GameEffects::Memory::Allocator<GameEffects::Factories::DynamicModifierFactory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > > &);
    // XP2 declaration 0x243ffe0
    void Allocator<GameEffects::Modifiers::DynamicModifier>(const GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > > &);
    // XP2 declaration 0x2440030
    ~Allocator();
    // XP2 declaration 0x243fff0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2440150
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Modifiers::DynamicModifier, GameEffects::Memory::Allocator<GameEffects::Modifiers::DynamicModifier> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > > &);
    // XP2 declaration 0x2622580
    void Allocator<GameEffects::Objects::District>(const GameEffects::Memory::Allocator<GameEffects::Objects::District> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > > &);
    // XP2 declaration 0x26225d0
    ~Allocator();
    // XP2 declaration 0x2622590
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x26226e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::District, GameEffects::Memory::Allocator<GameEffects::Objects::District> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > > &);
    // XP2 declaration 0x26241d0
    void Allocator<GameEffects::Objects::Emergency>(const GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > > &);
    // XP2 declaration 0x2624220
    ~Allocator();
    // XP2 declaration 0x26241e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2624330
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Emergency, GameEffects::Memory::Allocator<GameEffects::Objects::Emergency> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > > &);
    // XP2 declaration 0x250c270
    void Allocator<GameEffects::Requirements::DistrictTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > > &);
    // XP2 declaration 0x250c2c0
    ~Allocator();
    // XP2 declaration 0x250c280
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x250c3f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::DistrictTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::DistrictTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
