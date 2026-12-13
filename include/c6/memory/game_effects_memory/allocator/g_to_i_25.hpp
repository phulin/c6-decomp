#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameCore::Message::Handle>
namespace GameEffects::Memory {
struct Allocator<GameCore::Message::Handle> {
public:
    /* template argument T = GameCore::Message::Handle */
    using size_type = size_t;
    using pointer = GameCore::Message::Handle *;
    using const_pointer = const GameCore::Message::Handle *;
    // XP2 declaration 0x244c4c0
    Allocator();
    // XP2 declaration 0x244cd20
    Allocator(const GameEffects::Memory::Allocator<GameCore::Message::Handle> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameCore::Message::Handle> & operator=(const GameEffects::Memory::Allocator<GameCore::Message::Handle> &);
    // XP2 declaration 0x243a2c0
    ~Allocator();
    // XP2 declaration 0x244c7e0
    GameEffects::Memory::Allocator<GameCore::Message::Handle>::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x243a2e0
    void deallocate(GameCore::Message::Handle * ptr, size_type n);
    // XP2 declaration 0x244c810
    void construct<GameCore::Message::Handle, GameCore::Message::Handle>(GameCore::Message::Handle * p, GameCore::Message::Handle && args);
    // XP2 declaration 0x243a2d0
    void destroy<GameCore::Message::Handle>(GameCore::Message::Handle * p);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> {
public:
    /* template argument T = GameEffects::Effects::GrantPlayerSpecificTechnology */
    using pointer = GameEffects::Effects::GrantPlayerSpecificTechnology *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > >;
    // XP2 declaration 0x24eb520
    Allocator();
    // XP2 declaration 0x24eb680
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> &);
    // XP2 declaration 0x24eb560
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantPlayerSpecificTechnology *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> {
public:
    /* template argument T = GameEffects::Effects::GrantPlayerYieldUnitCost */
    using pointer = GameEffects::Effects::GrantPlayerYieldUnitCost *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > >;
    // XP2 declaration 0x24eba80
    Allocator();
    // XP2 declaration 0x24ebbe0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> &);
    // XP2 declaration 0x24ebac0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantPlayerYieldUnitCost *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantPlot> {
public:
    /* template argument T = GameEffects::Effects::GrantPlot */
    using pointer = GameEffects::Effects::GrantPlot *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > >;
    // XP2 declaration 0x24ebfc0
    Allocator();
    // XP2 declaration 0x24ec120
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> &);
    // XP2 declaration 0x24ec000
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantPlot *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantPlot>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantProductionInCity> {
public:
    /* template argument T = GameEffects::Effects::GrantProductionInCity */
    using pointer = GameEffects::Effects::GrantProductionInCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > >;
    // XP2 declaration 0x24ec520
    Allocator();
    // XP2 declaration 0x24ec670
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> &);
    // XP2 declaration 0x24ec760
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantProductionInCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantProductionInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantPromotion> {
public:
    /* template argument T = GameEffects::Effects::GrantPromotion */
    using pointer = GameEffects::Effects::GrantPromotion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > >;
    // XP2 declaration 0x24eca80
    Allocator();
    // XP2 declaration 0x24ecc00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> &);
    // XP2 declaration 0x24ecd00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantPromotion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantPromotion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> {
public:
    /* template argument T = GameEffects::Effects::GrantRandomCivicBoostByEra */
    using pointer = GameEffects::Effects::GrantRandomCivicBoostByEra *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > >;
    // XP2 declaration 0x24ed210
    Allocator();
    // XP2 declaration 0x24ed370
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> &);
    // XP2 declaration 0x24ed250
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantRandomCivicBoostByEra *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> {
public:
    /* template argument T = GameEffects::Effects::GrantRandomCivicBoostsOnNewEra */
    using pointer = GameEffects::Effects::GrantRandomCivicBoostsOnNewEra *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > >;
    // XP2 declaration 0x24ed770
    Allocator();
    // XP2 declaration 0x24ed8c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> &);
    // XP2 declaration 0x24ed9b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantRandomCivicBoostsOnNewEra *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> {
public:
    /* template argument T = GameEffects::Effects::GrantRandomTechnologyBoostByEra */
    using pointer = GameEffects::Effects::GrantRandomTechnologyBoostByEra *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > >;
    // XP2 declaration 0x24edcd0
    Allocator();
    // XP2 declaration 0x24ede20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> &);
    // XP2 declaration 0x24edf10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantRandomTechnologyBoostByEra *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> {
public:
    /* template argument T = GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra */
    using pointer = GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > >;
    // XP2 declaration 0x24ee230
    Allocator();
    // XP2 declaration 0x24ee380
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> &);
    // XP2 declaration 0x24ee470
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRelic> {
public:
    /* template argument T = GameEffects::Effects::GrantRelic */
    using pointer = GameEffects::Effects::GrantRelic *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > >;
    // XP2 declaration 0x24ee790
    Allocator();
    // XP2 declaration 0x24ee8f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> &);
    // XP2 declaration 0x24ee7d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantRelic *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRelic>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> {
public:
    /* template argument T = GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers */
    using pointer = GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > >;
    // XP2 declaration 0x25a17c0
    Allocator();
    // XP2 declaration 0x25a1900
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> &);
    // XP2 declaration 0x25a1a00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRouteInRadius> {
public:
    /* template argument T = GameEffects::Effects::GrantRouteInRadius */
    using pointer = GameEffects::Effects::GrantRouteInRadius *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > >;
    // XP2 declaration 0x261f830
    Allocator();
    // XP2 declaration 0x261f980
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> &);
    // XP2 declaration 0x261fa70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantRouteInRadius *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantRouteInRadius>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantSpy> {
public:
    /* template argument T = GameEffects::Effects::GrantSpy */
    using pointer = GameEffects::Effects::GrantSpy *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > >;
    // XP2 declaration 0x24eecf0
    Allocator();
    // XP2 declaration 0x24eee40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> &);
    // XP2 declaration 0x24eef30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantSpy *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantSpy>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> {
public:
    /* template argument T = GameEffects::Effects::GrantStrengthPerAdjacentUnitType */
    using pointer = GameEffects::Effects::GrantStrengthPerAdjacentUnitType *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > >;
    // XP2 declaration 0x24ef250
    Allocator();
    // XP2 declaration 0x24ef3b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> &);
    // XP2 declaration 0x24ef4b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantStrengthPerAdjacentUnitType *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> {
public:
    /* template argument T = GameEffects::Effects::GrantTourismPerExcessLuxuries */
    using pointer = GameEffects::Effects::GrantTourismPerExcessLuxuries *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > >;
    // XP2 declaration 0x24ef7e0
    Allocator();
    // XP2 declaration 0x24ef930
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> &);
    // XP2 declaration 0x24efa20
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantTourismPerExcessLuxuries *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> {
public:
    /* template argument T = GameEffects::Effects::GrantUnitByClassAndApplyAbility */
    using pointer = GameEffects::Effects::GrantUnitByClassAndApplyAbility *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > >;
    // XP2 declaration 0x24efd40
    Allocator();
    // XP2 declaration 0x24efea0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> &);
    // XP2 declaration 0x24efd80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantUnitByClassAndApplyAbility *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitFeatureYield> {
public:
    /* template argument T = GameEffects::Effects::GrantUnitFeatureYield */
    using pointer = GameEffects::Effects::GrantUnitFeatureYield *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > >;
    // XP2 declaration 0x24f02c0
    Allocator();
    // XP2 declaration 0x24f0410
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> &);
    // XP2 declaration 0x24f0500
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantUnitFeatureYield *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitFeatureYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitInEachDistrict> {
public:
    /* template argument T = GameEffects::Effects::GrantUnitInEachDistrict */
    using pointer = GameEffects::Effects::GrantUnitInEachDistrict *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > >;
    // XP2 declaration 0x24f0820
    Allocator();
    // XP2 declaration 0x24f0970
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> &);
    // XP2 declaration 0x24f0a60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantUnitInEachDistrict *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitInEachDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> {
public:
    /* template argument T = GameEffects::Effects::GrantUnitNaturalWonderYield */
    using pointer = GameEffects::Effects::GrantUnitNaturalWonderYield *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > >;
    // XP2 declaration 0x24f0d80
    Allocator();
    // XP2 declaration 0x24f0ed0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> &);
    // XP2 declaration 0x24f0fc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantUnitNaturalWonderYield *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitTerrainYield> {
public:
    /* template argument T = GameEffects::Effects::GrantUnitTerrainYield */
    using pointer = GameEffects::Effects::GrantUnitTerrainYield *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > >;
    // XP2 declaration 0x24f12e0
    Allocator();
    // XP2 declaration 0x24f1440
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> &);
    // XP2 declaration 0x24f1320
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantUnitTerrainYield *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitTerrainYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> {
public:
    /* template argument T = GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices */
    using pointer = GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > >;
    // XP2 declaration 0x24f1840
    Allocator();
    // XP2 declaration 0x24f1990
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> &);
    // XP2 declaration 0x24f1a80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitWithExperience> {
public:
    /* template argument T = GameEffects::Effects::GrantUnitWithExperience */
    using pointer = GameEffects::Effects::GrantUnitWithExperience *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > >;
    // XP2 declaration 0x24f1da0
    Allocator();
    // XP2 declaration 0x24f1f00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> &);
    // XP2 declaration 0x24f1de0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantUnitWithExperience *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantUnitWithExperience>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYield> {
public:
    /* template argument T = GameEffects::Effects::GrantYield */
    using pointer = GameEffects::Effects::GrantYield *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > >;
    // XP2 declaration 0x24f2300
    Allocator();
    // XP2 declaration 0x24f2450
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> &);
    // XP2 declaration 0x24f2540
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantYield *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> {
public:
    /* template argument T = GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate */
    using pointer = GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > >;
    // XP2 declaration 0x24f2860
    Allocator();
    // XP2 declaration 0x24f2a00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> &);
    // XP2 declaration 0x24f28a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> {
public:
    /* template argument T = GameEffects::Effects::GrantYieldPerExcessLuxuries */
    using pointer = GameEffects::Effects::GrantYieldPerExcessLuxuries *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > >;
    // XP2 declaration 0x24f2e10
    Allocator();
    // XP2 declaration 0x24f2f60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> &);
    // XP2 declaration 0x24f3050
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantYieldPerExcessLuxuries *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> {
public:
    /* template argument T = GameEffects::Effects::GrantYieldPerFeatureTypeInCity */
    using pointer = GameEffects::Effects::GrantYieldPerFeatureTypeInCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > >;
    // XP2 declaration 0x24f3370
    Allocator();
    // XP2 declaration 0x24f34d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> &);
    // XP2 declaration 0x24f33b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantYieldPerFeatureTypeInCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> {
public:
    /* template argument T = GameEffects::Effects::GrantYieldPerGreatWorkInCity */
    using pointer = GameEffects::Effects::GrantYieldPerGreatWorkInCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > >;
    // XP2 declaration 0x24f38d0
    Allocator();
    // XP2 declaration 0x24f3a20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> &);
    // XP2 declaration 0x24f3b10
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantYieldPerGreatWorkInCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> {
public:
    /* template argument T = GameEffects::Effects::GrantYieldPerResourceTypeInCity */
    using pointer = GameEffects::Effects::GrantYieldPerResourceTypeInCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > >;
    // XP2 declaration 0x24f3e30
    Allocator();
    // XP2 declaration 0x24f3f90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> &);
    // XP2 declaration 0x24f3e70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::GrantYieldPerResourceTypeInCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>
namespace GameEffects::Memory {
struct Allocator<GameEffects::IModifierDefinition> {
public:
    /* template argument T = GameEffects::IModifierDefinition */
    using pointer = GameEffects::IModifierDefinition *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > >;
    // XP2 declaration 0x241bc70
    Allocator();
    // XP2 declaration 0x2442540
    Allocator(const GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> & operator=(const GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> &);
    // XP2 declaration 0x241bcb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::IModifierDefinition *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>::rebind<std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::IModifierDefinition>::rebind<std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GreatPersonTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::GreatPersonTypeMatches */
    using pointer = GameEffects::Requirements::GreatPersonTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > >;
    // XP2 declaration 0x25b4210
    Allocator();
    // XP2 declaration 0x25b4440
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> &);
    // XP2 declaration 0x25b4250
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::GreatPersonTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::GreatPersonTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::HadFriendlyMeeting> {
public:
    /* template argument T = GameEffects::Requirements::HadFriendlyMeeting */
    using pointer = GameEffects::Requirements::HadFriendlyMeeting *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > >;
    // XP2 declaration 0x25112b0
    Allocator();
    // XP2 declaration 0x25114d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> &);
    // XP2 declaration 0x25115c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::HadFriendlyMeeting *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::HadFriendlyMeeting>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > > &);
    // XP2 declaration 0x24eb0b0
    void Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > > &);
    // XP2 declaration 0x24eb100
    ~Allocator();
    // XP2 declaration 0x24eb0c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24eb260
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > > &);
    // XP2 declaration 0x24eb640
    void Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > > &);
    // XP2 declaration 0x24eb6a0
    ~Allocator();
    // XP2 declaration 0x24eb650
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24eb7c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerSpecificTechnology, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerSpecificTechnology> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > > &);
    // XP2 declaration 0x24ebba0
    void Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > > &);
    // XP2 declaration 0x24ebc00
    ~Allocator();
    // XP2 declaration 0x24ebbb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ebd20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlayerYieldUnitCost, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlayerYieldUnitCost> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > > &);
    // XP2 declaration 0x24ec0e0
    void Allocator<GameEffects::Effects::GrantPlot>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > > &);
    // XP2 declaration 0x24ec140
    ~Allocator();
    // XP2 declaration 0x24ec0f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ec260
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPlot, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPlot> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > > &);
    // XP2 declaration 0x24ec630
    void Allocator<GameEffects::Effects::GrantProductionInCity>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > > &);
    // XP2 declaration 0x24ec690
    ~Allocator();
    // XP2 declaration 0x24ec640
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ec7c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantProductionInCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > > &);
    // XP2 declaration 0x24ecbd0
    void Allocator<GameEffects::Effects::GrantPromotion>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > > &);
    // XP2 declaration 0x24ecc20
    ~Allocator();
    // XP2 declaration 0x24ecbe0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ece10
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantPromotion, GameEffects::Memory::Allocator<GameEffects::Effects::GrantPromotion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > > &);
    // XP2 declaration 0x24ed330
    void Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > > &);
    // XP2 declaration 0x24ed390
    ~Allocator();
    // XP2 declaration 0x24ed340
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ed4b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostByEra> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > > &);
    // XP2 declaration 0x24ed880
    void Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > > &);
    // XP2 declaration 0x24ed8e0
    ~Allocator();
    // XP2 declaration 0x24ed890
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24eda10
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > > &);
    // XP2 declaration 0x24edde0
    void Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > > &);
    // XP2 declaration 0x24ede40
    ~Allocator();
    // XP2 declaration 0x24eddf0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24edf70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostByEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostByEra> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > > &);
    // XP2 declaration 0x24ee340
    void Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > > &);
    // XP2 declaration 0x24ee3a0
    ~Allocator();
    // XP2 declaration 0x24ee350
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ee4d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > > &);
    // XP2 declaration 0x24ee8b0
    void Allocator<GameEffects::Effects::GrantRelic>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > > &);
    // XP2 declaration 0x24ee910
    ~Allocator();
    // XP2 declaration 0x24ee8c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24eea30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRelic, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRelic> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > > &);
    // XP2 declaration 0x25a18d0
    void Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > > &);
    // XP2 declaration 0x25a1920
    ~Allocator();
    // XP2 declaration 0x25a18e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a1a60
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers, GameEffects::Memory::Allocator<GameEffects::Effects::GrantReligiousPressureVersusEmergencyMembers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > > &);
    // XP2 declaration 0x261f940
    void Allocator<GameEffects::Effects::GrantRouteInRadius>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > > &);
    // XP2 declaration 0x261f9a0
    ~Allocator();
    // XP2 declaration 0x261f950
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x261fad0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantRouteInRadius, GameEffects::Memory::Allocator<GameEffects::Effects::GrantRouteInRadius> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > > &);
    // XP2 declaration 0x24eee00
    void Allocator<GameEffects::Effects::GrantSpy>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > > &);
    // XP2 declaration 0x24eee60
    ~Allocator();
    // XP2 declaration 0x24eee10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24eef90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantSpy, GameEffects::Memory::Allocator<GameEffects::Effects::GrantSpy> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > > &);
    // XP2 declaration 0x24ef370
    void Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > > &);
    // XP2 declaration 0x24ef3d0
    ~Allocator();
    // XP2 declaration 0x24ef380
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24ef520
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantStrengthPerAdjacentUnitType, GameEffects::Memory::Allocator<GameEffects::Effects::GrantStrengthPerAdjacentUnitType> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > > &);
    // XP2 declaration 0x24ef8f0
    void Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > > &);
    // XP2 declaration 0x24ef950
    ~Allocator();
    // XP2 declaration 0x24ef900
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24efa80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantTourismPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantTourismPerExcessLuxuries> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > > &);
    // XP2 declaration 0x24efe70
    void Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > > &);
    // XP2 declaration 0x24efec0
    ~Allocator();
    // XP2 declaration 0x24efe80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f0000
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitByClassAndApplyAbility, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitByClassAndApplyAbility> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > > &);
    // XP2 declaration 0x24f03d0
    void Allocator<GameEffects::Effects::GrantUnitFeatureYield>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > > &);
    // XP2 declaration 0x24f0430
    ~Allocator();
    // XP2 declaration 0x24f03e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f0560
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitFeatureYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitFeatureYield> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > > &);
    // XP2 declaration 0x24f0930
    void Allocator<GameEffects::Effects::GrantUnitInEachDistrict>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > > &);
    // XP2 declaration 0x24f0990
    ~Allocator();
    // XP2 declaration 0x24f0940
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f0ac0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitInEachDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitInEachDistrict> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > > &);
    // XP2 declaration 0x24f0e90
    void Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > > &);
    // XP2 declaration 0x24f0ef0
    ~Allocator();
    // XP2 declaration 0x24f0ea0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f1020
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitNaturalWonderYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitNaturalWonderYield> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > > &);
    // XP2 declaration 0x24f1400
    void Allocator<GameEffects::Effects::GrantUnitTerrainYield>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > > &);
    // XP2 declaration 0x24f1460
    ~Allocator();
    // XP2 declaration 0x24f1410
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f1580
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTerrainYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTerrainYield> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > > &);
    // XP2 declaration 0x24f1950
    void Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > > &);
    // XP2 declaration 0x24f19b0
    ~Allocator();
    // XP2 declaration 0x24f1960
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f1ae0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > > &);
    // XP2 declaration 0x24f1ec0
    void Allocator<GameEffects::Effects::GrantUnitWithExperience>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > > &);
    // XP2 declaration 0x24f1f20
    ~Allocator();
    // XP2 declaration 0x24f1ed0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f2040
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantUnitWithExperience, GameEffects::Memory::Allocator<GameEffects::Effects::GrantUnitWithExperience> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > > &);
    // XP2 declaration 0x24f2410
    void Allocator<GameEffects::Effects::GrantYield>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > > &);
    // XP2 declaration 0x24f2470
    ~Allocator();
    // XP2 declaration 0x24f2420
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f25a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYield, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYield> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > > &);
    // XP2 declaration 0x24f29c0
    void Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > > &);
    // XP2 declaration 0x24f2a20
    ~Allocator();
    // XP2 declaration 0x24f29d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f2b50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > > &);
    // XP2 declaration 0x24f2f20
    void Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > > &);
    // XP2 declaration 0x24f2f80
    ~Allocator();
    // XP2 declaration 0x24f2f30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f30b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerExcessLuxuries, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerExcessLuxuries> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > > &);
    // XP2 declaration 0x24f3490
    void Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > > &);
    // XP2 declaration 0x24f34f0
    ~Allocator();
    // XP2 declaration 0x24f34a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f3610
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerFeatureTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerFeatureTypeInCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > > &);
    // XP2 declaration 0x24f39e0
    void Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > > &);
    // XP2 declaration 0x24f3a40
    ~Allocator();
    // XP2 declaration 0x24f39f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f3b70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerGreatWorkInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerGreatWorkInCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > > &);
    // XP2 declaration 0x24f3f50
    void Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity>(const GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > > &);
    // XP2 declaration 0x24f3fb0
    ~Allocator();
    // XP2 declaration 0x24f3f60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f40d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::GrantYieldPerResourceTypeInCity, GameEffects::Memory::Allocator<GameEffects::Effects::GrantYieldPerResourceTypeInCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > > &);
    // XP2 declaration 0x25b4400
    void Allocator<GameEffects::Requirements::GreatPersonTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > > &);
    // XP2 declaration 0x25b4450
    ~Allocator();
    // XP2 declaration 0x25b4410
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25b45b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::GreatPersonTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::GreatPersonTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > > &);
    // XP2 declaration 0x2511490
    void Allocator<GameEffects::Requirements::HadFriendlyMeeting>(const GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > > &);
    // XP2 declaration 0x25114e0
    ~Allocator();
    // XP2 declaration 0x25114a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2511650
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::HadFriendlyMeeting, GameEffects::Memory::Allocator<GameEffects::Requirements::HadFriendlyMeeting> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > > &);
    // XP2 declaration 0x2442500
    void Allocator<GameEffects::IModifierDefinition>(const GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > > &);
    // XP2 declaration 0x2442550
    ~Allocator();
    // XP2 declaration 0x2442510
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2442660
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::SimpleModifierDefinition, GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> >
namespace GameEffects::Memory {
struct Allocator<std::__1::shared_ptr<GameEffects::IModifier> > {
public:
    /* template argument T = std::__1::shared_ptr<GameEffects::IModifier> */
    using size_type = size_t;
    using pointer = std::__1::shared_ptr<GameEffects::IModifier> *;
    using const_pointer = const std::__1::shared_ptr<GameEffects::IModifier> *;
    // XP2 declaration 0x2442c40
    Allocator();
    // XP2 declaration 0x2442f10
    Allocator(const GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > & operator=(const GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> > &);
    // XP2 declaration 0x206fc50
    ~Allocator();
    // XP2 declaration 0x2442db0
    GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifier> >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x206fc70
    void deallocate(std::__1::shared_ptr<GameEffects::IModifier> * ptr, size_type n);
    // XP2 declaration 0x2442de0
    void construct<std::__1::shared_ptr<GameEffects::IModifier>, std::__1::shared_ptr<GameEffects::IModifier> >(std::__1::shared_ptr<GameEffects::IModifier> * p, std::__1::shared_ptr<GameEffects::IModifier> && args);
    // XP2 declaration 0x2442ee0
    void construct<std::__1::shared_ptr<GameEffects::IModifier>, const std::__1::shared_ptr<GameEffects::IModifier> &>(std::__1::shared_ptr<GameEffects::IModifier> * p, const std::__1::shared_ptr<GameEffects::IModifier> & args);
    // XP2 declaration 0x206fc60
    void destroy<std::__1::shared_ptr<GameEffects::IModifier> >(std::__1::shared_ptr<GameEffects::IModifier> * p);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >
namespace GameEffects::Memory {
struct Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > {
public:
    /* template argument T = std::__1::shared_ptr<GameEffects::IModifierDefinition> */
    using size_type = size_t;
    using pointer = std::__1::shared_ptr<GameEffects::IModifierDefinition> *;
    using const_pointer = const std::__1::shared_ptr<GameEffects::IModifierDefinition> *;
    // XP2 declaration 0x2441c70
    Allocator();
    // XP2 declaration 0x2441ee0
    Allocator(const GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > & operator=(const GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > &);
    // XP2 declaration 0x203bce0
    ~Allocator();
    // XP2 declaration 0x2115730
    GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x203bd30
    void deallocate(std::__1::shared_ptr<GameEffects::IModifierDefinition> * ptr, size_type n);
    // XP2 declaration 0x2115700
    void construct<std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::__1::shared_ptr<GameEffects::IModifierDefinition> >(std::__1::shared_ptr<GameEffects::IModifierDefinition> * p, std::__1::shared_ptr<GameEffects::IModifierDefinition> && args);
    // XP2 declaration 0x2441ec0
    void construct<std::__1::shared_ptr<GameEffects::IModifierDefinition>, const std::__1::shared_ptr<GameEffects::IModifierDefinition> &>(std::__1::shared_ptr<GameEffects::IModifierDefinition> * p, const std::__1::shared_ptr<GameEffects::IModifierDefinition> & args);
    // XP2 declaration 0x203bcf0
    void destroy<std::__1::shared_ptr<GameEffects::IModifierDefinition> >(std::__1::shared_ptr<GameEffects::IModifierDefinition> * p);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >
namespace GameEffects::Memory {
struct Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > {
public:
    /* template argument T = std::__1::shared_ptr<GameEffects::IModifierObject> */
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using pointer = std::__1::shared_ptr<GameEffects::IModifierObject> *;
    using const_pointer = const std::__1::shared_ptr<GameEffects::IModifierObject> *;
    // XP2 declaration 0x24473b0
    Allocator();
    // XP2 declaration 0x2442710
    Allocator(const GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > & operator=(const GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > &);
    // XP2 declaration 0x2439c30
    ~Allocator();
    // XP2 declaration 0x243ed70
    GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2439c50
    void deallocate(std::__1::shared_ptr<GameEffects::IModifierObject> * ptr, size_type n);
    // XP2 declaration 0x243eda0
    void construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject> * p, std::__1::shared_ptr<GameEffects::IModifierObject> && args);
    // XP2 declaration 0x243eea0
    void construct<std::__1::shared_ptr<GameEffects::IModifierObject>, const std::__1::shared_ptr<GameEffects::IModifierObject> &>(std::__1::shared_ptr<GameEffects::IModifierObject> * p, const std::__1::shared_ptr<GameEffects::IModifierObject> & args);
    // XP2 declaration 0x2442720
    void construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> &>(std::__1::shared_ptr<GameEffects::IModifierObject> * p, std::__1::shared_ptr<GameEffects::IModifierObject> & args);
    // XP2 declaration 0x2636ca0
    void construct<std::__1::shared_ptr<GameEffects::IModifierObject>>(std::__1::shared_ptr<GameEffects::IModifierObject> * p);
    // XP2 declaration 0x2439c40
    void destroy<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject> * p);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> >
namespace GameEffects::Memory {
struct Allocator<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> > {
public:
    /* template argument T = std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> */
    using size_type = size_t;
    using difference_type = ptrdiff_t;
    using pointer = std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> *;
    using const_pointer = const std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> *;
    // XP2 declaration 0x24531a0
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> > &);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> > & operator=(const GameEffects::Memory::Allocator<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> > &);
    // XP2 declaration 0x243a4a0
    ~Allocator();
    // XP2 declaration 0x2453320
    GameEffects::Memory::Allocator<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x243a520
    void deallocate(std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> * ptr, size_type n);
    // XP2 declaration 0x2453350
    void construct<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle>, std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> >(std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> * p, std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> && args);
    // XP2 declaration 0x2453580
    void construct<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle>, std::__1::shared_ptr<GameEffects::IModifierObject> &, nullptr_t, GameCore::Message::Handle>(std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> * p, std::__1::shared_ptr<GameEffects::IModifierObject> & args, std::nullptr_t && args, GameCore::Message::Handle && args);
    // XP2 declaration 0x2453730
    void construct<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle>, std::__1::shared_ptr<GameEffects::IModifierObject> &, std::__1::shared_ptr<GameEffects::IRequirementSet> &, GameCore::Message::Handle>(std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> * p, std::__1::shared_ptr<GameEffects::IModifierObject> & args, std::__1::shared_ptr<GameEffects::IRequirementSet> & args, GameCore::Message::Handle && args);
    // XP2 declaration 0x243a4b0
    void destroy<std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> >(std::__1::tuple<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IRequirementSet>, GameCore::Message::Handle> * p);
};
}
#endif // XP2 scaffold
