#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllUnits> {
public:
    /* template argument T = GameEffects::Collections::AllUnits */
    using pointer = GameEffects::Collections::AllUnits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > >;
    // XP2 declaration 0x245b580
    Allocator();
    // XP2 declaration 0x245b870
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> &);
    // XP2 declaration 0x245b960
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllUnits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllUnits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::UnitNearestOwnerCity> {
public:
    /* template argument T = GameEffects::Collections::UnitNearestOwnerCity */
    using pointer = GameEffects::Collections::UnitNearestOwnerCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > >;
    // XP2 declaration 0x2571270
    Allocator();
    // XP2 declaration 0x2571570
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> &);
    // XP2 declaration 0x2571390
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::UnitNearestOwnerCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::UnitNearestOwnerCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::UnitTeleport> {
public:
    /* template argument T = GameEffects::Effects::UnitTeleport */
    using pointer = GameEffects::Effects::UnitTeleport *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > >;
    // XP2 declaration 0x24fb620
    Allocator();
    // XP2 declaration 0x24fb770
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> &);
    // XP2 declaration 0x24fb660
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::UnitTeleport *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::UnitTeleport>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> {
public:
    /* template argument T = GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier */
    using pointer = GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > >;
    // XP2 declaration 0x24fbd60
    Allocator();
    // XP2 declaration 0x24fbed0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> &);
    // XP2 declaration 0x24fbda0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::Ally>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::Ally> {
public:
    /* template argument T = GameEffects::Requirements::Ally */
    using pointer = GameEffects::Requirements::Ally *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > >;
    // XP2 declaration 0x24fc430
    Allocator();
    // XP2 declaration 0x24fc650
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> &);
    // XP2 declaration 0x24fc740
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::Ally>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::Ally *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::Ally>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::Ally>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitInEnemyTerritory> {
public:
    /* template argument T = GameEffects::Requirements::UnitInEnemyTerritory */
    using pointer = GameEffects::Requirements::UnitInEnemyTerritory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > >;
    // XP2 declaration 0x255aaf0
    Allocator();
    // XP2 declaration 0x255ad20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> &);
    // XP2 declaration 0x255ab30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitInEnemyTerritory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitInEnemyTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitInFormation> {
public:
    /* template argument T = GameEffects::Requirements::UnitInFormation */
    using pointer = GameEffects::Requirements::UnitInFormation *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > >;
    // XP2 declaration 0x255b300
    Allocator();
    // XP2 declaration 0x255b530
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> &);
    // XP2 declaration 0x255b340
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitInFormation *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitInFormation>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitInOwnerTerritory> {
public:
    /* template argument T = GameEffects::Requirements::UnitInOwnerTerritory */
    using pointer = GameEffects::Requirements::UnitInOwnerTerritory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > >;
    // XP2 declaration 0x255bb10
    Allocator();
    // XP2 declaration 0x255bd40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> &);
    // XP2 declaration 0x255be30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitInOwnerTerritory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitInOwnerTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitIsBarbarian> {
public:
    /* template argument T = GameEffects::Requirements::UnitIsBarbarian */
    using pointer = GameEffects::Requirements::UnitIsBarbarian *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > >;
    // XP2 declaration 0x255c350
    Allocator();
    // XP2 declaration 0x255c570
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> &);
    // XP2 declaration 0x255c660
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitIsBarbarian *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitIsBarbarian>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitIsCombat> {
public:
    /* template argument T = GameEffects::Requirements::UnitIsCombat */
    using pointer = GameEffects::Requirements::UnitIsCombat *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > >;
    // XP2 declaration 0x255cb30
    Allocator();
    // XP2 declaration 0x255cd60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> &);
    // XP2 declaration 0x255cb70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitIsCombat *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitIsCombat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitIsLevied> {
public:
    /* template argument T = GameEffects::Requirements::UnitIsLevied */
    using pointer = GameEffects::Requirements::UnitIsLevied *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > >;
    // XP2 declaration 0x26343c0
    Allocator();
    // XP2 declaration 0x26345e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> &);
    // XP2 declaration 0x26346d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitIsLevied *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitIsLevied>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitNearReligiousCity> {
public:
    /* template argument T = GameEffects::Requirements::UnitNearReligiousCity */
    using pointer = GameEffects::Requirements::UnitNearReligiousCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > >;
    // XP2 declaration 0x255d310
    Allocator();
    // XP2 declaration 0x255d540
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> &);
    // XP2 declaration 0x255d630
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitNearReligiousCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitNearReligiousCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitOnCoast> {
public:
    /* template argument T = GameEffects::Requirements::UnitOnCoast */
    using pointer = GameEffects::Requirements::UnitOnCoast *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > >;
    // XP2 declaration 0x255db70
    Allocator();
    // XP2 declaration 0x255dda0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> &);
    // XP2 declaration 0x255dbb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitOnCoast *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitOnCoast>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitOnHomeContinent> {
public:
    /* template argument T = GameEffects::Requirements::UnitOnHomeContinent */
    using pointer = GameEffects::Requirements::UnitOnHomeContinent *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > >;
    // XP2 declaration 0x255e380
    Allocator();
    // XP2 declaration 0x255e5b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> &);
    // XP2 declaration 0x255e3c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitOnHomeContinent *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitOnHomeContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> {
public:
    /* template argument T = GameEffects::Requirements::UnitPlotHasNationalPark */
    using pointer = GameEffects::Requirements::UnitPlotHasNationalPark *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > >;
    // XP2 declaration 0x2634bd0
    Allocator();
    // XP2 declaration 0x2634e00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> &);
    // XP2 declaration 0x2634ef0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitPlotHasNationalPark *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitPlotHasNationalPark>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitPromotionClassMatches> {
public:
    /* template argument T = GameEffects::Requirements::UnitPromotionClassMatches */
    using pointer = GameEffects::Requirements::UnitPromotionClassMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > >;
    // XP2 declaration 0x255eb90
    Allocator();
    // XP2 declaration 0x255edb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> &);
    // XP2 declaration 0x255eea0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitPromotionClassMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitPromotionClassMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitTagMatches> {
public:
    /* template argument T = GameEffects::Requirements::UnitTagMatches */
    using pointer = GameEffects::Requirements::UnitTagMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > >;
    // XP2 declaration 0x255f370
    Allocator();
    // XP2 declaration 0x255f5a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> &);
    // XP2 declaration 0x255f3b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitTagMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitTagMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::UnitTypeMatches */
    using pointer = GameEffects::Requirements::UnitTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > >;
    // XP2 declaration 0x255fb50
    Allocator();
    // XP2 declaration 0x255fd70
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> &);
    // XP2 declaration 0x255fe60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::UnitTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::UnitTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > > &);
    // XP2 declaration 0x245b830
    void Allocator<GameEffects::Collections::AllUnits>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > > &);
    // XP2 declaration 0x245b880
    ~Allocator();
    // XP2 declaration 0x245b840
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x245ba00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllUnits, GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > > &);
    // XP2 declaration 0x2571530
    void Allocator<GameEffects::Collections::UnitNearestOwnerCity>(const GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > > &);
    // XP2 declaration 0x2571580
    ~Allocator();
    // XP2 declaration 0x2571540
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25716f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::UnitNearestOwnerCity, GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > > &);
    // XP2 declaration 0x24fb730
    void Allocator<GameEffects::Effects::UnitTeleport>(const GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > > &);
    // XP2 declaration 0x24fb790
    ~Allocator();
    // XP2 declaration 0x24fb740
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24fb890
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTeleport, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTeleport> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > > &);
    // XP2 declaration 0x24fbe90
    void Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier>(const GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > > &);
    // XP2 declaration 0x24fbef0
    ~Allocator();
    // XP2 declaration 0x24fbea0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24fc030
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier, GameEffects::Memory::Allocator<GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > > &);
    // XP2 declaration 0x24fc610
    void Allocator<GameEffects::Requirements::Ally>(const GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > > &);
    // XP2 declaration 0x24fc660
    ~Allocator();
    // XP2 declaration 0x24fc620
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24fc7d0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::Ally, GameEffects::Memory::Allocator<GameEffects::Requirements::Ally> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > > &);
    // XP2 declaration 0x25de900
    void Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > > &);
    // XP2 declaration 0x25de950
    ~Allocator();
    // XP2 declaration 0x25de910
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25deac0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEmergencyTargetTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEmergencyTargetTerritory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > > &);
    // XP2 declaration 0x255ace0
    void Allocator<GameEffects::Requirements::UnitInEnemyTerritory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > > &);
    // XP2 declaration 0x255ad30
    ~Allocator();
    // XP2 declaration 0x255acf0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255ae90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInEnemyTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInEnemyTerritory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > > &);
    // XP2 declaration 0x255b4f0
    void Allocator<GameEffects::Requirements::UnitInFormation>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > > &);
    // XP2 declaration 0x255b540
    ~Allocator();
    // XP2 declaration 0x255b500
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255b6a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInFormation, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInFormation> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > > &);
    // XP2 declaration 0x255bd00
    void Allocator<GameEffects::Requirements::UnitInOwnerTerritory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > > &);
    // XP2 declaration 0x255bd50
    ~Allocator();
    // XP2 declaration 0x255bd10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255bed0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitInOwnerTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitInOwnerTerritory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > > &);
    // XP2 declaration 0x255c530
    void Allocator<GameEffects::Requirements::UnitIsBarbarian>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > > &);
    // XP2 declaration 0x255c580
    ~Allocator();
    // XP2 declaration 0x255c540
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255c6c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsBarbarian, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsBarbarian> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > > &);
    // XP2 declaration 0x255cd20
    void Allocator<GameEffects::Requirements::UnitIsCombat>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > > &);
    // XP2 declaration 0x255cd70
    ~Allocator();
    // XP2 declaration 0x255cd30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255cea0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsCombat, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsCombat> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > > &);
    // XP2 declaration 0x26345a0
    void Allocator<GameEffects::Requirements::UnitIsLevied>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > > &);
    // XP2 declaration 0x26345f0
    ~Allocator();
    // XP2 declaration 0x26345b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2634760
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitIsLevied, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitIsLevied> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > > &);
    // XP2 declaration 0x255d500
    void Allocator<GameEffects::Requirements::UnitNearReligiousCity>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > > &);
    // XP2 declaration 0x255d550
    ~Allocator();
    // XP2 declaration 0x255d510
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255d700
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitNearReligiousCity, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitNearReligiousCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > > &);
    // XP2 declaration 0x255dd60
    void Allocator<GameEffects::Requirements::UnitOnCoast>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > > &);
    // XP2 declaration 0x255ddb0
    ~Allocator();
    // XP2 declaration 0x255dd70
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255df10
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnCoast, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnCoast> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > > &);
    // XP2 declaration 0x255e570
    void Allocator<GameEffects::Requirements::UnitOnHomeContinent>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > > &);
    // XP2 declaration 0x255e5c0
    ~Allocator();
    // XP2 declaration 0x255e580
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255e720
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitOnHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitOnHomeContinent> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > > &);
    // XP2 declaration 0x2634dc0
    void Allocator<GameEffects::Requirements::UnitPlotHasNationalPark>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > > &);
    // XP2 declaration 0x2634e10
    ~Allocator();
    // XP2 declaration 0x2634dd0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2634fc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPlotHasNationalPark, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPlotHasNationalPark> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > > &);
    // XP2 declaration 0x255ed70
    void Allocator<GameEffects::Requirements::UnitPromotionClassMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > > &);
    // XP2 declaration 0x255edc0
    ~Allocator();
    // XP2 declaration 0x255ed80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255ef00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitPromotionClassMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitPromotionClassMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > > &);
    // XP2 declaration 0x255f560
    void Allocator<GameEffects::Requirements::UnitTagMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > > &);
    // XP2 declaration 0x255f5b0
    ~Allocator();
    // XP2 declaration 0x255f570
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255f6e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTagMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > > &);
    // XP2 declaration 0x255fd30
    void Allocator<GameEffects::Requirements::UnitTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > > &);
    // XP2 declaration 0x255fd80
    ~Allocator();
    // XP2 declaration 0x255fd40
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x255fec0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::UnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::UnitTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
