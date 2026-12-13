#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerImprovements> {
public:
    /* template argument T = GameEffects::Collections::PlayerImprovements */
    using pointer = GameEffects::Collections::PlayerImprovements *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > >;
    // XP2 declaration 0x2462d70
    Allocator();
    // XP2 declaration 0x2463090
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> &);
    // XP2 declaration 0x2462e90
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerImprovements *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerImprovements>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasGivenInfluenceTokens */
    using pointer = GameEffects::Requirements::PlayerHasGivenInfluenceTokens *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > >;
    // XP2 declaration 0x25c46c0
    Allocator();
    // XP2 declaration 0x25c48f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> &);
    // XP2 declaration 0x25c4700
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasGivenInfluenceTokens *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasGoldenAge> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasGoldenAge */
    using pointer = GameEffects::Requirements::PlayerHasGoldenAge *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > >;
    // XP2 declaration 0x25c4ed0
    Allocator();
    // XP2 declaration 0x25c50f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> &);
    // XP2 declaration 0x25c51e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasGoldenAge *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasGoldenAge>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasGoldenHordeVictory */
    using pointer = GameEffects::Requirements::PlayerHasGoldenHordeVictory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > >;
    // XP2 declaration 0x2524590
    Allocator();
    // XP2 declaration 0x25247b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> &);
    // XP2 declaration 0x25248a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasGoldenHordeVictory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasGreatPerson> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasGreatPerson */
    using pointer = GameEffects::Requirements::PlayerHasGreatPerson *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > >;
    // XP2 declaration 0x25c56f0
    Allocator();
    // XP2 declaration 0x25c5930
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> &);
    // XP2 declaration 0x25c5730
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasGreatPerson *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasGreatPerson>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasHighestRankInAnyVictory */
    using pointer = GameEffects::Requirements::PlayerHasHighestRankInAnyVictory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > >;
    // XP2 declaration 0x25c6190
    Allocator();
    // XP2 declaration 0x25c63b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> &);
    // XP2 declaration 0x25c64a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasHighestRankInAnyVictory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasHighestScore> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasHighestScore */
    using pointer = GameEffects::Requirements::PlayerHasHighestScore *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > >;
    // XP2 declaration 0x2524da0
    Allocator();
    // XP2 declaration 0x2524fc0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> &);
    // XP2 declaration 0x25250b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasHighestScore *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasHighestScore>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasImprovement> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasImprovement */
    using pointer = GameEffects::Requirements::PlayerHasImprovement *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > >;
    // XP2 declaration 0x25259f0
    Allocator();
    // XP2 declaration 0x2525c30
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> &);
    // XP2 declaration 0x2525a30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasImprovement *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasImprovement>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasManyAlliances> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasManyAlliances */
    using pointer = GameEffects::Requirements::PlayerHasManyAlliances *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > >;
    // XP2 declaration 0x25c69a0
    Allocator();
    // XP2 declaration 0x25c6bc0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> &);
    // XP2 declaration 0x25c6cb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasManyAlliances *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasManyAlliances>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasMet> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasMet */
    using pointer = GameEffects::Requirements::PlayerHasMet *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > >;
    // XP2 declaration 0x2526280
    Allocator();
    // XP2 declaration 0x25264b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> &);
    // XP2 declaration 0x25262c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasMet *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasMostPromotionClass */
    using pointer = GameEffects::Requirements::PlayerHasMostPromotionClass *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > >;
    // XP2 declaration 0x2526a90
    Allocator();
    // XP2 declaration 0x2526cd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> &);
    // XP2 declaration 0x2526ad0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasMostPromotionClass *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasMostReligionFollowers */
    using pointer = GameEffects::Requirements::PlayerHasMostReligionFollowers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > >;
    // XP2 declaration 0x2527710
    Allocator();
    // XP2 declaration 0x2527930
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> &);
    // XP2 declaration 0x2527a20
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasMostReligionFollowers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasMostWMDCityHits */
    using pointer = GameEffects::Requirements::PlayerHasMostWMDCityHits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > >;
    // XP2 declaration 0x2527f40
    Allocator();
    // XP2 declaration 0x2528170
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> &);
    // XP2 declaration 0x2527f80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasMostWMDCityHits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasPantheon> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasPantheon */
    using pointer = GameEffects::Requirements::PlayerHasPantheon *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > >;
    // XP2 declaration 0x2528990
    Allocator();
    // XP2 declaration 0x2528bb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> &);
    // XP2 declaration 0x2528ca0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasPantheon *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasPantheon>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasResourceImproved> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasResourceImproved */
    using pointer = GameEffects::Requirements::PlayerHasResourceImproved *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > >;
    // XP2 declaration 0x2631140
    Allocator();
    // XP2 declaration 0x2631360
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> &);
    // XP2 declaration 0x2631450
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasResourceImproved *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasResourceImproved>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasResourceOwned> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasResourceOwned */
    using pointer = GameEffects::Requirements::PlayerHasResourceOwned *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > >;
    // XP2 declaration 0x25c71b0
    Allocator();
    // XP2 declaration 0x25c73d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> &);
    // XP2 declaration 0x25c74c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasResourceOwned *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasResourceOwned>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasResourceVisibility */
    using pointer = GameEffects::Requirements::PlayerHasResourceVisibility *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > >;
    // XP2 declaration 0x25291b0
    Allocator();
    // XP2 declaration 0x25293d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> &);
    // XP2 declaration 0x25294c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasResourceVisibility *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasResourceVisibility>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasSameGovernment> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasSameGovernment */
    using pointer = GameEffects::Requirements::PlayerHasSameGovernment *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > >;
    // XP2 declaration 0x2529bd0
    Allocator();
    // XP2 declaration 0x2529e00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> &);
    // XP2 declaration 0x2529c10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasSameGovernment *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasSameGovernment>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasScienceVP> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasScienceVP */
    using pointer = GameEffects::Requirements::PlayerHasScienceVP *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > >;
    // XP2 declaration 0x2631960
    Allocator();
    // XP2 declaration 0x2631b80
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> &);
    // XP2 declaration 0x2631c70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasScienceVP *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasScienceVP>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasTechnology> {
public:
    /* template argument T = GameEffects::Requirements::PlayerHasTechnology */
    using pointer = GameEffects::Requirements::PlayerHasTechnology *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > >;
    // XP2 declaration 0x252a5f0
    Allocator();
    // XP2 declaration 0x252a820
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> &);
    // XP2 declaration 0x252a630
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerHasTechnology *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerHasTechnology>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerInJointEmergency> {
public:
    /* template argument T = GameEffects::Requirements::PlayerInJointEmergency */
    using pointer = GameEffects::Requirements::PlayerInJointEmergency *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > >;
    // XP2 declaration 0x2632170
    Allocator();
    // XP2 declaration 0x26323a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> &);
    // XP2 declaration 0x2632490
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerInJointEmergency *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerInJointEmergency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIncomeLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIncomeLead */
    using pointer = GameEffects::Requirements::PlayerIncomeLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > >;
    // XP2 declaration 0x252ba10
    Allocator();
    // XP2 declaration 0x252bc30
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> &);
    // XP2 declaration 0x252bd20
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIncomeLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIncomeLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsAtPeace> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsAtPeace */
    using pointer = GameEffects::Requirements::PlayerIsAtPeace *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > >;
    // XP2 declaration 0x25c79c0
    Allocator();
    // XP2 declaration 0x25c7c00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> &);
    // XP2 declaration 0x25c7a00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsAtPeace *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsAtPeace>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors */
    using pointer = GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > >;
    // XP2 declaration 0x25c8230
    Allocator();
    // XP2 declaration 0x25c8460
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> &);
    // XP2 declaration 0x25c8550
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsAtWar> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsAtWar */
    using pointer = GameEffects::Requirements::PlayerIsAtWar *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > >;
    // XP2 declaration 0x25c8a90
    Allocator();
    // XP2 declaration 0x25c8cb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> &);
    // XP2 declaration 0x25c8da0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsAtWar *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsAtWar>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsAttacking> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsAttacking */
    using pointer = GameEffects::Requirements::PlayerIsAttacking *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > >;
    // XP2 declaration 0x252c220
    Allocator();
    // XP2 declaration 0x252c440
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> &);
    // XP2 declaration 0x252c530
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsAttacking *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsAttacking>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsBarbarian> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsBarbarian */
    using pointer = GameEffects::Requirements::PlayerIsBarbarian *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > >;
    // XP2 declaration 0x252ca00
    Allocator();
    // XP2 declaration 0x252cc20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> &);
    // XP2 declaration 0x252cd10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsBarbarian *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsBarbarian>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsCloseToVictory */
    using pointer = GameEffects::Requirements::PlayerIsCloseToVictory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > >;
    // XP2 declaration 0x252d1e0
    Allocator();
    // XP2 declaration 0x252d400
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> &);
    // XP2 declaration 0x252d4f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsCloseToVictory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsCloseToVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsDifferentSecretSociety */
    using pointer = GameEffects::Requirements::PlayerIsDifferentSecretSociety *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > >;
    // XP2 declaration 0x25c92b0
    Allocator();
    // XP2 declaration 0x25c94f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> &);
    // XP2 declaration 0x25c92f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsDifferentSecretSociety *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsEmergencyMemberWithScore */
    using pointer = GameEffects::Requirements::PlayerIsEmergencyMemberWithScore *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > >;
    // XP2 declaration 0x26329a0
    Allocator();
    // XP2 declaration 0x2632bd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> &);
    // XP2 declaration 0x26329e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsEmergencyMemberWithScore *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsEmergencyTarget */
    using pointer = GameEffects::Requirements::PlayerIsEmergencyTarget *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > >;
    // XP2 declaration 0x25c9b10
    Allocator();
    // XP2 declaration 0x25c9d40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> &);
    // XP2 declaration 0x25c9b50
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsEmergencyTarget *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsHuman> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsHuman */
    using pointer = GameEffects::Requirements::PlayerIsHuman *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > >;
    // XP2 declaration 0x252d9f0
    Allocator();
    // XP2 declaration 0x252dc30
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> &);
    // XP2 declaration 0x252da30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsHuman *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsHuman>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsMajor> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsMajor */
    using pointer = GameEffects::Requirements::PlayerIsMajor *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > >;
    // XP2 declaration 0x252e220
    Allocator();
    // XP2 declaration 0x252e440
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> &);
    // XP2 declaration 0x252e530
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsMajor *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsMajor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsMinor> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsMinor */
    using pointer = GameEffects::Requirements::PlayerIsMinor *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > >;
    // XP2 declaration 0x252ea00
    Allocator();
    // XP2 declaration 0x252ec30
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> &);
    // XP2 declaration 0x252ea40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsMinor *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > > &);
    // XP2 declaration 0x2463050
    void Allocator<GameEffects::Collections::PlayerImprovements>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > > &);
    // XP2 declaration 0x24630a0
    ~Allocator();
    // XP2 declaration 0x2463060
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2463270
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerImprovements, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > > &);
    // XP2 declaration 0x25c48b0
    void Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > > &);
    // XP2 declaration 0x25c4900
    ~Allocator();
    // XP2 declaration 0x25c48c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c4a60
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGivenInfluenceTokens, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGivenInfluenceTokens> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > > &);
    // XP2 declaration 0x25c50b0
    void Allocator<GameEffects::Requirements::PlayerHasGoldenAge>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > > &);
    // XP2 declaration 0x25c5100
    ~Allocator();
    // XP2 declaration 0x25c50c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c5270
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenAge, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenAge> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > > &);
    // XP2 declaration 0x2524770
    void Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > > &);
    // XP2 declaration 0x25247c0
    ~Allocator();
    // XP2 declaration 0x2524780
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2524930
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGoldenHordeVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGoldenHordeVictory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > > &);
    // XP2 declaration 0x25c58f0
    void Allocator<GameEffects::Requirements::PlayerHasGreatPerson>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > > &);
    // XP2 declaration 0x25c5940
    ~Allocator();
    // XP2 declaration 0x25c5900
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c5af0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasGreatPerson, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasGreatPerson> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > > &);
    // XP2 declaration 0x25c6370
    void Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > > &);
    // XP2 declaration 0x25c63c0
    ~Allocator();
    // XP2 declaration 0x25c6380
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c6530
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > > &);
    // XP2 declaration 0x2524f80
    void Allocator<GameEffects::Requirements::PlayerHasHighestScore>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > > &);
    // XP2 declaration 0x2524fd0
    ~Allocator();
    // XP2 declaration 0x2524f90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2525140
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasHighestScore> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > > &);
    // XP2 declaration 0x2525bf0
    void Allocator<GameEffects::Requirements::PlayerHasImprovement>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > > &);
    // XP2 declaration 0x2525c40
    ~Allocator();
    // XP2 declaration 0x2525c00
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2525df0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasImprovement, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasImprovement> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > > &);
    // XP2 declaration 0x25c6b80
    void Allocator<GameEffects::Requirements::PlayerHasManyAlliances>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > > &);
    // XP2 declaration 0x25c6bd0
    ~Allocator();
    // XP2 declaration 0x25c6b90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c6d40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasManyAlliances, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasManyAlliances> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > > &);
    // XP2 declaration 0x2526470
    void Allocator<GameEffects::Requirements::PlayerHasMet>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > > &);
    // XP2 declaration 0x25264c0
    ~Allocator();
    // XP2 declaration 0x2526480
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2526620
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMet, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMet> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > > &);
    // XP2 declaration 0x2526c90
    void Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > > &);
    // XP2 declaration 0x2526ce0
    ~Allocator();
    // XP2 declaration 0x2526ca0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2526ea0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostPromotionClass> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > > &);
    // XP2 declaration 0x25278f0
    void Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > > &);
    // XP2 declaration 0x2527940
    ~Allocator();
    // XP2 declaration 0x2527900
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2527ad0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostReligionFollowers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > > &);
    // XP2 declaration 0x2528130
    void Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > > &);
    // XP2 declaration 0x2528180
    ~Allocator();
    // XP2 declaration 0x2528140
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2528300
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasMostWMDCityHits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > > &);
    // XP2 declaration 0x2528b70
    void Allocator<GameEffects::Requirements::PlayerHasPantheon>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > > &);
    // XP2 declaration 0x2528bc0
    ~Allocator();
    // XP2 declaration 0x2528b80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2528d30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasPantheon, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasPantheon> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > > &);
    // XP2 declaration 0x2631320
    void Allocator<GameEffects::Requirements::PlayerHasResourceImproved>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > > &);
    // XP2 declaration 0x2631370
    ~Allocator();
    // XP2 declaration 0x2631330
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x26314e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceImproved, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceImproved> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > > &);
    // XP2 declaration 0x25c7390
    void Allocator<GameEffects::Requirements::PlayerHasResourceOwned>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > > &);
    // XP2 declaration 0x25c73e0
    ~Allocator();
    // XP2 declaration 0x25c73a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c7550
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceOwned, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceOwned> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > > &);
    // XP2 declaration 0x2529390
    void Allocator<GameEffects::Requirements::PlayerHasResourceVisibility>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > > &);
    // XP2 declaration 0x25293e0
    ~Allocator();
    // XP2 declaration 0x25293a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2529550
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasResourceVisibility, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasResourceVisibility> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > > &);
    // XP2 declaration 0x2529dc0
    void Allocator<GameEffects::Requirements::PlayerHasSameGovernment>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > > &);
    // XP2 declaration 0x2529e10
    ~Allocator();
    // XP2 declaration 0x2529dd0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2529f70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasSameGovernment, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasSameGovernment> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > > &);
    // XP2 declaration 0x2631b40
    void Allocator<GameEffects::Requirements::PlayerHasScienceVP>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > > &);
    // XP2 declaration 0x2631b90
    ~Allocator();
    // XP2 declaration 0x2631b50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2631d00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasScienceVP, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasScienceVP> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > > &);
    // XP2 declaration 0x252a7e0
    void Allocator<GameEffects::Requirements::PlayerHasTechnology>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > > &);
    // XP2 declaration 0x252a830
    ~Allocator();
    // XP2 declaration 0x252a7f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x252a990
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerHasTechnology, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerHasTechnology> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > > &);
    // XP2 declaration 0x2632360
    void Allocator<GameEffects::Requirements::PlayerInJointEmergency>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > > &);
    // XP2 declaration 0x26323b0
    ~Allocator();
    // XP2 declaration 0x2632370
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2632530
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerInJointEmergency, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerInJointEmergency> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > > &);
    // XP2 declaration 0x252bbf0
    void Allocator<GameEffects::Requirements::PlayerIncomeLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > > &);
    // XP2 declaration 0x252bc40
    ~Allocator();
    // XP2 declaration 0x252bc00
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x252bdb0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIncomeLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIncomeLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > > &);
    // XP2 declaration 0x25c7bc0
    void Allocator<GameEffects::Requirements::PlayerIsAtPeace>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > > &);
    // XP2 declaration 0x25c7c10
    ~Allocator();
    // XP2 declaration 0x25c7bd0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c7dc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeace, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeace> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > > &);
    // XP2 declaration 0x25c8420
    void Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > > &);
    // XP2 declaration 0x25c8470
    ~Allocator();
    // XP2 declaration 0x25c8430
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c8620
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > > &);
    // XP2 declaration 0x25c8c70
    void Allocator<GameEffects::Requirements::PlayerIsAtWar>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > > &);
    // XP2 declaration 0x25c8cc0
    ~Allocator();
    // XP2 declaration 0x25c8c80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c8e40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAtWar, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAtWar> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > > &);
    // XP2 declaration 0x252c400
    void Allocator<GameEffects::Requirements::PlayerIsAttacking>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > > &);
    // XP2 declaration 0x252c450
    ~Allocator();
    // XP2 declaration 0x252c410
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x252c590
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsAttacking, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsAttacking> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > > &);
    // XP2 declaration 0x252cbe0
    void Allocator<GameEffects::Requirements::PlayerIsBarbarian>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > > &);
    // XP2 declaration 0x252cc30
    ~Allocator();
    // XP2 declaration 0x252cbf0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x252cd70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsBarbarian> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > > &);
    // XP2 declaration 0x252d3c0
    void Allocator<GameEffects::Requirements::PlayerIsCloseToVictory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > > &);
    // XP2 declaration 0x252d410
    ~Allocator();
    // XP2 declaration 0x252d3d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x252d580
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsCloseToVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsCloseToVictory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > > &);
    // XP2 declaration 0x25c94b0
    void Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > > &);
    // XP2 declaration 0x25c9500
    ~Allocator();
    // XP2 declaration 0x25c94c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c96a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsDifferentSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsDifferentSecretSociety> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > > &);
    // XP2 declaration 0x2632b90
    void Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > > &);
    // XP2 declaration 0x2632be0
    ~Allocator();
    // XP2 declaration 0x2632ba0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2632d10
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > > &);
    // XP2 declaration 0x25c9d00
    void Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > > &);
    // XP2 declaration 0x25c9d50
    ~Allocator();
    // XP2 declaration 0x25c9d10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25c9e80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsEmergencyTarget, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsEmergencyTarget> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > > &);
    // XP2 declaration 0x252dbf0
    void Allocator<GameEffects::Requirements::PlayerIsHuman>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > > &);
    // XP2 declaration 0x252dc40
    ~Allocator();
    // XP2 declaration 0x252dc00
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x252ddb0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsHuman, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsHuman> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > > &);
    // XP2 declaration 0x252e400
    void Allocator<GameEffects::Requirements::PlayerIsMajor>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > > &);
    // XP2 declaration 0x252e450
    ~Allocator();
    // XP2 declaration 0x252e410
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x252e590
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMajor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMajor> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
