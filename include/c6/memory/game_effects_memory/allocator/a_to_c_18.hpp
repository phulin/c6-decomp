#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>
namespace GameEffects::Memory {
struct Allocator<GameEffects::ArgumentDefinition> {
public:
    /* template argument T = GameEffects::ArgumentDefinition */
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using pointer = GameEffects::ArgumentDefinition *;
    using const_pointer = const GameEffects::ArgumentDefinition *;
    // XP2 declaration 0x25dff50
    Allocator();
    // XP2 declaration 0x24420e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> & operator=(const GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> &);
    // XP2 declaration 0x2442030
    ~Allocator();
    // XP2 declaration 0x2440480
    GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2439c20
    void deallocate(GameEffects::ArgumentDefinition * ptr, size_type n);
    // XP2 declaration 0x2440250
    void construct<GameEffects::ArgumentDefinition, const char *, const char *>(GameEffects::ArgumentDefinition * p, const char *&& args, const char *&& args);
    // XP2 declaration 0x24404a0
    void construct<GameEffects::ArgumentDefinition, GameEffects::ArgumentDefinition>(GameEffects::ArgumentDefinition * p, GameEffects::ArgumentDefinition && args);
    // XP2 declaration 0x24420f0
    void construct<GameEffects::ArgumentDefinition, GameEffects::ArgumentDefinition &>(GameEffects::ArgumentDefinition * p, GameEffects::ArgumentDefinition & args);
    // XP2 declaration 0x25e0070
    void construct<GameEffects::ArgumentDefinition, std::__1::basic_string<char>, std::__1::basic_string<char>, std::__1::basic_string<char>, std::__1::basic_string<char>, std::__1::basic_string<char> >(GameEffects::ArgumentDefinition * p, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > && args);
    // XP2 declaration 0x262ae50
    void construct<GameEffects::ArgumentDefinition, char const (&)[17], std::__1::basic_string<char> &>(GameEffects::ArgumentDefinition * p, const char (& args)[17], std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > & args);
    // XP2 declaration 0x26369a0
    void construct<GameEffects::ArgumentDefinition>(GameEffects::ArgumentDefinition * p);
    // XP2 declaration 0x2439bd0
    void destroy<GameEffects::ArgumentDefinition>(GameEffects::ArgumentDefinition * p);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>
namespace GameEffects::Memory {
struct Allocator<GameEffects::ArgumentFunction *> {
public:
    /* template argument T = GameEffects::ArgumentFunction * */
    using size_type = size_t;
    using pointer = GameEffects::ArgumentFunction **;
    using const_pointer = GameEffects::ArgumentFunction *const *;
    // XP2 declaration 0x243d7a0
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *> &);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *> & operator=(const GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *> &);
    // XP2 declaration 0x2438e90
    ~Allocator();
    // XP2 declaration 0x243da00
    GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *>::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2438eb0
    void deallocate(GameEffects::ArgumentFunction ** ptr, size_type n);
    // XP2 declaration 0x243d890
    void construct<GameEffects::ArgumentFunction *, GameEffects::ArgumentFunction *const &>(GameEffects::ArgumentFunction ** p, GameEffects::ArgumentFunction *const & args);
    // XP2 declaration 0x243da30
    void construct<GameEffects::ArgumentFunction *, GameEffects::ArgumentFunction *>(GameEffects::ArgumentFunction ** p, GameEffects::ArgumentFunction *&& args);
    // XP2 declaration 0x2438ea0
    void destroy<GameEffects::ArgumentFunction *>(GameEffects::ArgumentFunction ** p);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllArtifactExtractions> {
public:
    /* template argument T = GameEffects::Collections::AllArtifactExtractions */
    using pointer = GameEffects::Collections::AllArtifactExtractions *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >;
    // XP2 declaration 0x2456e80
    Allocator();
    // XP2 declaration 0x2457180
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> &);
    // XP2 declaration 0x2456fa0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllArtifactExtractions *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllArtifactExtractions>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllCapitalCities> {
public:
    /* template argument T = GameEffects::Collections::AllCapitalCities */
    using pointer = GameEffects::Collections::AllCapitalCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >;
    // XP2 declaration 0x2457940
    Allocator();
    // XP2 declaration 0x2457c30
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> &);
    // XP2 declaration 0x2457d20
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllCapitalCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllCapitalCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllCapturedCities> {
public:
    /* template argument T = GameEffects::Collections::AllCapturedCities */
    using pointer = GameEffects::Collections::AllCapturedCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >;
    // XP2 declaration 0x24584f0
    Allocator();
    // XP2 declaration 0x24587e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> &);
    // XP2 declaration 0x24588d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllCapturedCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllCapturedCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllCities> {
public:
    /* template argument T = GameEffects::Collections::AllCities */
    using pointer = GameEffects::Collections::AllCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >;
    // XP2 declaration 0x2560620
    Allocator();
    // XP2 declaration 0x2560910
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> &);
    // XP2 declaration 0x2560a00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::CityDistricts> {
public:
    /* template argument T = GameEffects::Collections::CityDistricts */
    using pointer = GameEffects::Collections::CityDistricts *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >;
    // XP2 declaration 0x2565ca0
    Allocator();
    // XP2 declaration 0x2565f90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> &);
    // XP2 declaration 0x2566080
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::CityDistricts *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::CityDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustWonderProduction> {
public:
    /* template argument T = GameEffects::Effects::AdjustWonderProduction */
    using pointer = GameEffects::Effects::AdjustWonderProduction *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >;
    // XP2 declaration 0x24cd970
    Allocator();
    // XP2 declaration 0x24cdad0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> &);
    // XP2 declaration 0x24cd9b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustWonderProduction *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustWonderProduction>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustWonderYieldChange> {
public:
    /* template argument T = GameEffects::Effects::AdjustWonderYieldChange */
    using pointer = GameEffects::Effects::AdjustWonderYieldChange *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >;
    // XP2 declaration 0x24cded0
    Allocator();
    // XP2 declaration 0x24ce030
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> &);
    // XP2 declaration 0x24cdf10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustWonderYieldChange *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustWonderYieldChange>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> {
public:
    /* template argument T = GameEffects::Effects::AdjustYieldByNumberOfResources */
    using pointer = GameEffects::Effects::AdjustYieldByNumberOfResources *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >;
    // XP2 declaration 0x24ce430
    Allocator();
    // XP2 declaration 0x24ce590
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> &);
    // XP2 declaration 0x24ce470
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustYieldByNumberOfResources *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> {
public:
    /* template argument T = GameEffects::Effects::AdjustYieldPerTourismBomb */
    using pointer = GameEffects::Effects::AdjustYieldPerTourismBomb *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >;
    // XP2 declaration 0x2616170
    Allocator();
    // XP2 declaration 0x26162d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> &);
    // XP2 declaration 0x26161b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustYieldPerTourismBomb *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> {
public:
    /* template argument T = GameEffects::Effects::AdoptAllyFoundedReligions */
    using pointer = GameEffects::Effects::AdoptAllyFoundedReligions *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >;
    // XP2 declaration 0x24ce990
    Allocator();
    // XP2 declaration 0x24ceae0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> &);
    // XP2 declaration 0x24cebd0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdoptAllyFoundedReligions *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AssignCityProperty> {
public:
    /* template argument T = GameEffects::Effects::AssignCityProperty */
    using pointer = GameEffects::Effects::AssignCityProperty *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >;
    // XP2 declaration 0x24ceef0
    Allocator();
    // XP2 declaration 0x24cf040
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> &);
    // XP2 declaration 0x24cf140
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AssignCityProperty *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AssignCityProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AssignDistrictProperty> {
public:
    /* template argument T = GameEffects::Effects::AssignDistrictProperty */
    using pointer = GameEffects::Effects::AssignDistrictProperty *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >;
    // XP2 declaration 0x24cf470
    Allocator();
    // XP2 declaration 0x24cf5c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> &);
    // XP2 declaration 0x24cf6c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AssignDistrictProperty *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AssignDistrictProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AssignGameProperty> {
public:
    /* template argument T = GameEffects::Effects::AssignGameProperty */
    using pointer = GameEffects::Effects::AssignGameProperty *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >;
    // XP2 declaration 0x24cf9f0
    Allocator();
    // XP2 declaration 0x24cfb40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> &);
    // XP2 declaration 0x24cfc40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AssignGameProperty *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AssignGameProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AssignPlayerProperty> {
public:
    /* template argument T = GameEffects::Effects::AssignPlayerProperty */
    using pointer = GameEffects::Effects::AssignPlayerProperty *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >;
    // XP2 declaration 0x24cff70
    Allocator();
    // XP2 declaration 0x24d00d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> &);
    // XP2 declaration 0x24cffb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AssignPlayerProperty *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AssignPlayerProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AssignUnitProperty> {
public:
    /* template argument T = GameEffects::Effects::AssignUnitProperty */
    using pointer = GameEffects::Effects::AssignUnitProperty *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >;
    // XP2 declaration 0x24d04f0
    Allocator();
    // XP2 declaration 0x24d0640
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> &);
    // XP2 declaration 0x24d0740
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AssignUnitProperty *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AssignUnitProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierEffect> {
public:
    /* template argument T = GameEffects::Effects::AttachModifierEffect */
    using pointer = GameEffects::Effects::AttachModifierEffect *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >;
    // XP2 declaration 0x24d0a70
    Allocator();
    // XP2 declaration 0x24d0c00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> &);
    // XP2 declaration 0x24d0ab0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AttachModifierEffect *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierEffect>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> {
public:
    /* template argument T = GameEffects::Effects::AttachModifierIfPromotionClassMatches */
    using pointer = GameEffects::Effects::AttachModifierIfPromotionClassMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >;
    // XP2 declaration 0x2616c20
    Allocator();
    // XP2 declaration 0x2616d80
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> &);
    // XP2 declaration 0x2616c60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AttachModifierIfPromotionClassMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> {
public:
    /* template argument T = GameEffects::Effects::AttachModifierPlotUnitsEffect */
    using pointer = GameEffects::Effects::AttachModifierPlotUnitsEffect *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >;
    // XP2 declaration 0x259acf0
    Allocator();
    // XP2 declaration 0x259ae70
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> &);
    // XP2 declaration 0x259af70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AttachModifierPlotUnitsEffect *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> {
public:
    /* template argument T = GameEffects::Effects::AttachModifierToAdjacentPlotUnits */
    using pointer = GameEffects::Effects::AttachModifierToAdjacentPlotUnits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >;
    // XP2 declaration 0x259a740
    Allocator();
    // XP2 declaration 0x259a8d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> &);
    // XP2 declaration 0x259a780
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AttachModifierToAdjacentPlotUnits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> {
public:
    /* template argument T = GameEffects::Effects::AttachModifierToMinorCivBonusType */
    using pointer = GameEffects::Effects::AttachModifierToMinorCivBonusType *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >;
    // XP2 declaration 0x26171a0
    Allocator();
    // XP2 declaration 0x2617300
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> &);
    // XP2 declaration 0x26171e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AttachModifierToMinorCivBonusType *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierToPlayerType> {
public:
    /* template argument T = GameEffects::Effects::AttachModifierToPlayerType */
    using pointer = GameEffects::Effects::AttachModifierToPlayerType *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >;
    // XP2 declaration 0x2617720
    Allocator();
    // XP2 declaration 0x2617870
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> &);
    // XP2 declaration 0x2617970
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AttachModifierToPlayerType *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachModifierToPlayerType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachUnitModifier> {
public:
    /* template argument T = GameEffects::Effects::AttachUnitModifier */
    using pointer = GameEffects::Effects::AttachUnitModifier *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >;
    // XP2 declaration 0x259b2a0
    Allocator();
    // XP2 declaration 0x259b400
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> &);
    // XP2 declaration 0x259b500
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AttachUnitModifier *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AttachUnitModifier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::BecomeCitySuzerain> {
public:
    /* template argument T = GameEffects::Effects::BecomeCitySuzerain */
    using pointer = GameEffects::Effects::BecomeCitySuzerain *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >;
    // XP2 declaration 0x24d1280
    Allocator();
    // XP2 declaration 0x24d13d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> &);
    // XP2 declaration 0x24d14c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::BecomeCitySuzerain *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::BecomeCitySuzerain>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> {
public:
    /* template argument T = GameEffects::Effects::ChangeUnitOperationAvailable */
    using pointer = GameEffects::Effects::ChangeUnitOperationAvailable *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >;
    // XP2 declaration 0x2617ca0
    Allocator();
    // XP2 declaration 0x2617e00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> &);
    // XP2 declaration 0x2617ce0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::ChangeUnitOperationAvailable *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> {
public:
    /* template argument T = GameEffects::Effects::CityAdjustBuildingFeatureYieldChange */
    using pointer = GameEffects::Effects::CityAdjustBuildingFeatureYieldChange *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >;
    // XP2 declaration 0x24d1800
    Allocator();
    // XP2 declaration 0x24d1950
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> &);
    // XP2 declaration 0x24d1a40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::CityAdjustBuildingFeatureYieldChange *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::ArtifactExtraction> {
public:
    /* template argument T = GameEffects::Objects::ArtifactExtraction */
    using pointer = GameEffects::Objects::ArtifactExtraction *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >;
    // XP2 declaration 0x2621ab0
    Allocator();
    // XP2 declaration 0x2621c90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> &);
    // XP2 declaration 0x2621d80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::ArtifactExtraction *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::ArtifactExtraction>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Belief>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Belief> {
public:
    /* template argument T = GameEffects::Objects::Belief */
    using pointer = GameEffects::Objects::Belief *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >;
    // XP2 declaration 0x2623740
    Allocator();
    // XP2 declaration 0x2623910
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Belief> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Belief> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::Belief> &);
    // XP2 declaration 0x2623750
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Belief>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::Belief *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Belief>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Belief>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::City>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::City> {
public:
    /* template argument T = GameEffects::Objects::City */
    using pointer = GameEffects::Objects::City *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >;
    // XP2 declaration 0x26220d0
    Allocator();
    // XP2 declaration 0x26222a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::City> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::City> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::City> &);
    // XP2 declaration 0x2622390
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::City>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::City *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::City>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::City>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AlwaysMet> {
public:
    /* template argument T = GameEffects::Requirements::AlwaysMet */
    using pointer = GameEffects::Requirements::AlwaysMet *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >;
    // XP2 declaration 0x2450510
    Allocator();
    // XP2 declaration 0x2450740
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> &);
    // XP2 declaration 0x2450550
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::AlwaysMet *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AlwaysMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> {
public:
    /* template argument T = GameEffects::Requirements::AttackerPlotImprovementDefenseStrength */
    using pointer = GameEffects::Requirements::AttackerPlotImprovementDefenseStrength *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >;
    // XP2 declaration 0x24fcc40
    Allocator();
    // XP2 declaration 0x24fce80
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> &);
    // XP2 declaration 0x24fcf70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::AttackerPlotImprovementDefenseStrength *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::AttackerPlotImprovementTypeMatches */
    using pointer = GameEffects::Requirements::AttackerPlotImprovementTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >;
    // XP2 declaration 0x24fd510
    Allocator();
    // XP2 declaration 0x24fd740
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> &);
    // XP2 declaration 0x24fd830
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::AttackerPlotImprovementTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityConverted> {
public:
    /* template argument T = GameEffects::Requirements::CityConverted */
    using pointer = GameEffects::Requirements::CityConverted *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >;
    // XP2 declaration 0x25a5f20
    Allocator();
    // XP2 declaration 0x25a6140
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> &);
    // XP2 declaration 0x25a6230
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityConverted *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityConverted>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::CityFollowsPantheon> {
public:
    /* template argument T = GameEffects::Requirements::CityFollowsPantheon */
    using pointer = GameEffects::Requirements::CityFollowsPantheon *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityFollowsPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> > >;
    // XP2 declaration 0x24fdff0
    Allocator();
    // XP2 declaration 0x24fe210
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon> &);
    // XP2 declaration 0x24fe300
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::CityFollowsPantheon>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::CityFollowsPantheon *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > > &);
    // XP2 declaration 0x2457140
    void Allocator<GameEffects::Collections::AllArtifactExtractions>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > > &);
    // XP2 declaration 0x2457190
    ~Allocator();
    // XP2 declaration 0x2457150
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24572e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllArtifactExtractions, GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > > &);
    // XP2 declaration 0x2457bf0
    void Allocator<GameEffects::Collections::AllCapitalCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > > &);
    // XP2 declaration 0x2457c40
    ~Allocator();
    // XP2 declaration 0x2457c00
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2457dc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > > &);
    // XP2 declaration 0x24587a0
    void Allocator<GameEffects::Collections::AllCapturedCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > > &);
    // XP2 declaration 0x24587f0
    ~Allocator();
    // XP2 declaration 0x24587b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2458950
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > > &);
    // XP2 declaration 0x25608d0
    void Allocator<GameEffects::Collections::AllCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > > &);
    // XP2 declaration 0x2560920
    ~Allocator();
    // XP2 declaration 0x25608e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2560aa0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllCities, GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > > &);
    // XP2 declaration 0x2565f50
    void Allocator<GameEffects::Collections::CityDistricts>(const GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > > &);
    // XP2 declaration 0x2565fa0
    ~Allocator();
    // XP2 declaration 0x2565f60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2566120
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::CityDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > > &);
    // XP2 declaration 0x24cd530
    void Allocator<GameEffects::Effects::AdjustWonderEraProduction>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > > &);
    // XP2 declaration 0x24cd590
    ~Allocator();
    // XP2 declaration 0x24cd540
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24cd6b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderEraProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderEraProduction> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > > &);
    // XP2 declaration 0x24cda90
    void Allocator<GameEffects::Effects::AdjustWonderProduction>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > > &);
    // XP2 declaration 0x24cdaf0
    ~Allocator();
    // XP2 declaration 0x24cdaa0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24cdc10
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderProduction, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderProduction> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > > &);
    // XP2 declaration 0x24cdff0
    void Allocator<GameEffects::Effects::AdjustWonderYieldChange>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > > &);
    // XP2 declaration 0x24ce050
    ~Allocator();
    // XP2 declaration 0x24ce000
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ce170
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustWonderYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustWonderYieldChange> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > > &);
    // XP2 declaration 0x24ce550
    void Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > > &);
    // XP2 declaration 0x24ce5b0
    ~Allocator();
    // XP2 declaration 0x24ce560
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ce6d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldByNumberOfResources, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldByNumberOfResources> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > > &);
    // XP2 declaration 0x2616290
    void Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > > &);
    // XP2 declaration 0x26162f0
    ~Allocator();
    // XP2 declaration 0x26162a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2616410
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustYieldPerTourismBomb, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustYieldPerTourismBomb> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > > &);
    // XP2 declaration 0x24ceaa0
    void Allocator<GameEffects::Effects::AdoptAllyFoundedReligions>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > > &);
    // XP2 declaration 0x24ceb00
    ~Allocator();
    // XP2 declaration 0x24ceab0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24cec30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdoptAllyFoundedReligions, GameEffects::Memory::Allocator<GameEffects::Effects::AdoptAllyFoundedReligions> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > > &);
    // XP2 declaration 0x24cf010
    void Allocator<GameEffects::Effects::AssignCityProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > > &);
    // XP2 declaration 0x24cf060
    ~Allocator();
    // XP2 declaration 0x24cf020
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24cf1b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignCityProperty> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > > &);
    // XP2 declaration 0x24cf590
    void Allocator<GameEffects::Effects::AssignDistrictProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > > &);
    // XP2 declaration 0x24cf5e0
    ~Allocator();
    // XP2 declaration 0x24cf5a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24cf730
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignDistrictProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignDistrictProperty> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > > &);
    // XP2 declaration 0x24cfb10
    void Allocator<GameEffects::Effects::AssignGameProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > > &);
    // XP2 declaration 0x24cfb60
    ~Allocator();
    // XP2 declaration 0x24cfb20
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24cfcb0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignGameProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignGameProperty> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > > &);
    // XP2 declaration 0x24d00a0
    void Allocator<GameEffects::Effects::AssignPlayerProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > > &);
    // XP2 declaration 0x24d00f0
    ~Allocator();
    // XP2 declaration 0x24d00b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24d0230
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignPlayerProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignPlayerProperty> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > > &);
    // XP2 declaration 0x24d0610
    void Allocator<GameEffects::Effects::AssignUnitProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > > &);
    // XP2 declaration 0x24d0660
    ~Allocator();
    // XP2 declaration 0x24d0620
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24d07b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AssignUnitProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AssignUnitProperty> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > > &);
    // XP2 declaration 0x24d0bd0
    void Allocator<GameEffects::Effects::AttachModifierEffect>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > > &);
    // XP2 declaration 0x24d0c20
    ~Allocator();
    // XP2 declaration 0x24d0be0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24d0d60
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierEffect> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > > &);
    // XP2 declaration 0x2616d40
    void Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > > &);
    // XP2 declaration 0x2616da0
    ~Allocator();
    // XP2 declaration 0x2616d50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2616ee0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierIfPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierIfPromotionClassMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > > &);
    // XP2 declaration 0x259ae40
    void Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > > &);
    // XP2 declaration 0x259ae90
    ~Allocator();
    // XP2 declaration 0x259ae50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259afe0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierPlotUnitsEffect, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierPlotUnitsEffect> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > > &);
    // XP2 declaration 0x259a8a0
    void Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > > &);
    // XP2 declaration 0x259a8f0
    ~Allocator();
    // XP2 declaration 0x259a8b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259aa30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToAdjacentPlotUnits, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToAdjacentPlotUnits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > > &);
    // XP2 declaration 0x26172c0
    void Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > > &);
    // XP2 declaration 0x2617320
    ~Allocator();
    // XP2 declaration 0x26172d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2617460
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToMinorCivBonusType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToMinorCivBonusType> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > > &);
    // XP2 declaration 0x2617830
    void Allocator<GameEffects::Effects::AttachModifierToPlayerType>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > > &);
    // XP2 declaration 0x2617890
    ~Allocator();
    // XP2 declaration 0x2617840
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x26179e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachModifierToPlayerType, GameEffects::Memory::Allocator<GameEffects::Effects::AttachModifierToPlayerType> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > > &);
    // XP2 declaration 0x259b3c0
    void Allocator<GameEffects::Effects::AttachUnitModifier>(const GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > > &);
    // XP2 declaration 0x259b420
    ~Allocator();
    // XP2 declaration 0x259b3d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x259b570
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AttachUnitModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AttachUnitModifier> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > > &);
    // XP2 declaration 0x24d1390
    void Allocator<GameEffects::Effects::BecomeCitySuzerain>(const GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > > &);
    // XP2 declaration 0x24d13f0
    ~Allocator();
    // XP2 declaration 0x24d13a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24d1520
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::BecomeCitySuzerain, GameEffects::Memory::Allocator<GameEffects::Effects::BecomeCitySuzerain> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > > &);
    // XP2 declaration 0x2617dc0
    void Allocator<GameEffects::Effects::ChangeUnitOperationAvailable>(const GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > > &);
    // XP2 declaration 0x2617e20
    ~Allocator();
    // XP2 declaration 0x2617dd0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2617f40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::ChangeUnitOperationAvailable, GameEffects::Memory::Allocator<GameEffects::Effects::ChangeUnitOperationAvailable> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > > &);
    // XP2 declaration 0x24d1910
    void Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange>(const GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > > &);
    // XP2 declaration 0x24d1970
    ~Allocator();
    // XP2 declaration 0x24d1920
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24d1aa0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange, GameEffects::Memory::Allocator<GameEffects::Effects::CityAdjustBuildingFeatureYieldChange> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > > &);
    // XP2 declaration 0x2621c50
    void Allocator<GameEffects::Objects::ArtifactExtraction>(const GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > > &);
    // XP2 declaration 0x2621ca0
    ~Allocator();
    // XP2 declaration 0x2621c60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2621dc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::ArtifactExtraction, GameEffects::Memory::Allocator<GameEffects::Objects::ArtifactExtraction> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > > &);
    // XP2 declaration 0x26238d0
    void Allocator<GameEffects::Objects::Belief>(const GameEffects::Memory::Allocator<GameEffects::Objects::Belief> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > > &);
    // XP2 declaration 0x2623920
    ~Allocator();
    // XP2 declaration 0x26238e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2623a30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Belief, GameEffects::Memory::Allocator<GameEffects::Objects::Belief> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > > &);
    // XP2 declaration 0x2622260
    void Allocator<GameEffects::Objects::City>(const GameEffects::Memory::Allocator<GameEffects::Objects::City> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > > &);
    // XP2 declaration 0x26222b0
    ~Allocator();
    // XP2 declaration 0x2622270
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x26223d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::City, GameEffects::Memory::Allocator<GameEffects::Objects::City> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > > &);
    // XP2 declaration 0x2450700
    void Allocator<GameEffects::Requirements::AlwaysMet>(const GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > > &);
    // XP2 declaration 0x2450750
    ~Allocator();
    // XP2 declaration 0x2450710
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2450880
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::AlwaysMet, GameEffects::Memory::Allocator<GameEffects::Requirements::AlwaysMet> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > > &);
    // XP2 declaration 0x24fce40
    void Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength>(const GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > > &);
    // XP2 declaration 0x24fce90
    ~Allocator();
    // XP2 declaration 0x24fce50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24fd0a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementDefenseStrength> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > > &);
    // XP2 declaration 0x24fd700
    void Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > > &);
    // XP2 declaration 0x24fd750
    ~Allocator();
    // XP2 declaration 0x24fd710
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24fd8d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::AttackerPlotImprovementTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::AttackerPlotImprovementTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > > &);
    // XP2 declaration 0x25a6100
    void Allocator<GameEffects::Requirements::CityConverted>(const GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > > &);
    // XP2 declaration 0x25a6150
    ~Allocator();
    // XP2 declaration 0x25a6110
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a62c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::CityConverted, GameEffects::Memory::Allocator<GameEffects::Requirements::CityConverted> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
