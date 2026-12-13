#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerPlotYields> {
public:
    /* template argument T = GameEffects::Collections::PlayerPlotYields */
    using pointer = GameEffects::Collections::PlayerPlotYields *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > >;
    // XP2 declaration 0x2463cc0
    Allocator();
    // XP2 declaration 0x2463fc0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> &);
    // XP2 declaration 0x2463de0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::PlayerPlotYields *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::PlayerPlotYields>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> {
public:
    /* template argument T = GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType */
    using pointer = GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > >;
    // XP2 declaration 0x2620f30
    Allocator();
    // XP2 declaration 0x26210b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> &);
    // XP2 declaration 0x26211a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsMinor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsNeighbor> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsNeighbor */
    using pointer = GameEffects::Requirements::PlayerIsNeighbor *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > >;
    // XP2 declaration 0x252f1e0
    Allocator();
    // XP2 declaration 0x252f420
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> &);
    // XP2 declaration 0x252f220
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsNeighbor *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsNeighbor>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsNotWarmonger */
    using pointer = GameEffects::Requirements::PlayerIsNotWarmonger *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > >;
    // XP2 declaration 0x252fa10
    Allocator();
    // XP2 declaration 0x252fc00
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> &);
    // XP2 declaration 0x252fcf0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsNotWarmonger *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsNotWarmonger>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsReligionFounder> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsReligionFounder */
    using pointer = GameEffects::Requirements::PlayerIsReligionFounder *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > >;
    // XP2 declaration 0x2530230
    Allocator();
    // XP2 declaration 0x2530460
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> &);
    // XP2 declaration 0x2530270
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsReligionFounder *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsReligionFounder>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSameReligion> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsSameReligion */
    using pointer = GameEffects::Requirements::PlayerIsSameReligion *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > >;
    // XP2 declaration 0x25ca2f0
    Allocator();
    // XP2 declaration 0x25ca520
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> &);
    // XP2 declaration 0x25ca330
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsSameReligion *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSameReligion>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsSameSecretSociety */
    using pointer = GameEffects::Requirements::PlayerIsSameSecretSociety *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > >;
    // XP2 declaration 0x25cab00
    Allocator();
    // XP2 declaration 0x25cad40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> &);
    // XP2 declaration 0x25cab40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsSameSecretSociety *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSameSex> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsSameSex */
    using pointer = GameEffects::Requirements::PlayerIsSameSex *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > >;
    // XP2 declaration 0x25cb330
    Allocator();
    // XP2 declaration 0x25cb550
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> &);
    // XP2 declaration 0x25cb640
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsSameSex *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSameSex>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSharingInfo> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsSharingInfo */
    using pointer = GameEffects::Requirements::PlayerIsSharingInfo *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > >;
    // XP2 declaration 0x25cbb10
    Allocator();
    // XP2 declaration 0x25cbd20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> &);
    // XP2 declaration 0x25cbb50
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsSharingInfo *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSharingInfo>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSuzerain> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsSuzerain */
    using pointer = GameEffects::Requirements::PlayerIsSuzerain *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > >;
    // XP2 declaration 0x25cc3e0
    Allocator();
    // XP2 declaration 0x25cc610
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> &);
    // XP2 declaration 0x25cc700
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsSuzerain *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSuzerain>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsSuzerainBonusEnabled */
    using pointer = GameEffects::Requirements::PlayerIsSuzerainBonusEnabled *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > >;
    // XP2 declaration 0x2633180
    Allocator();
    // XP2 declaration 0x26333b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> &);
    // XP2 declaration 0x26331c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsSuzerainBonusEnabled *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsSuzerainOfX */
    using pointer = GameEffects::Requirements::PlayerIsSuzerainOfX *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > >;
    // XP2 declaration 0x2530a10
    Allocator();
    // XP2 declaration 0x2530c40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> &);
    // XP2 declaration 0x2530a50
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsSuzerainOfX *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsSuzerainXType */
    using pointer = GameEffects::Requirements::PlayerIsSuzerainXType *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > >;
    // XP2 declaration 0x25ccc50
    Allocator();
    // XP2 declaration 0x25cce80
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> &);
    // XP2 declaration 0x25ccc90
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsSuzerainXType *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsSuzerainXType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsTeamMember> {
public:
    /* template argument T = GameEffects::Requirements::PlayerIsTeamMember */
    using pointer = GameEffects::Requirements::PlayerIsTeamMember *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > >;
    // XP2 declaration 0x2531430
    Allocator();
    // XP2 declaration 0x2531660
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> &);
    // XP2 declaration 0x2531470
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerIsTeamMember *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerIsTeamMember>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlayerLeaderTagMatches */
    using pointer = GameEffects::Requirements::PlayerLeaderTagMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > >;
    // XP2 declaration 0x2531c20
    Allocator();
    // XP2 declaration 0x2531e50
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> &);
    // XP2 declaration 0x2531c60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerLeaderTagMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerLeaderTagMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlayerLeaderTypeMatches */
    using pointer = GameEffects::Requirements::PlayerLeaderTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > >;
    // XP2 declaration 0x2532410
    Allocator();
    // XP2 declaration 0x2532630
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> &);
    // XP2 declaration 0x2532720
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerLeaderTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> {
public:
    /* template argument T = GameEffects::Requirements::PlayerMajorityReligionIsOwner */
    using pointer = GameEffects::Requirements::PlayerMajorityReligionIsOwner *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > >;
    // XP2 declaration 0x2532bf0
    Allocator();
    // XP2 declaration 0x2532e20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> &);
    // XP2 declaration 0x2532c30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerMajorityReligionIsOwner *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> {
public:
    /* template argument T = GameEffects::Requirements::PlayerMeetsScoreThreshold */
    using pointer = GameEffects::Requirements::PlayerMeetsScoreThreshold *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > >;
    // XP2 declaration 0x2533400
    Allocator();
    // XP2 declaration 0x2533630
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> &);
    // XP2 declaration 0x2533720
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerMeetsScoreThreshold *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> {
public:
    /* template argument T = GameEffects::Requirements::PlayerMetXTurnsAgo */
    using pointer = GameEffects::Requirements::PlayerMetXTurnsAgo *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > >;
    // XP2 declaration 0x2533c20
    Allocator();
    // XP2 declaration 0x2533e40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> &);
    // XP2 declaration 0x2533f30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerMetXTurnsAgo *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerMilitaryStrengthLead */
    using pointer = GameEffects::Requirements::PlayerMilitaryStrengthLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > >;
    // XP2 declaration 0x2534440
    Allocator();
    // XP2 declaration 0x2534680
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> &);
    // XP2 declaration 0x2534480
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerMilitaryStrengthLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerMountainCities> {
public:
    /* template argument T = GameEffects::Requirements::PlayerMountainCities */
    using pointer = GameEffects::Requirements::PlayerMountainCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > >;
    // XP2 declaration 0x25cd470
    Allocator();
    // XP2 declaration 0x25cd6c0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> &);
    // XP2 declaration 0x25cd4b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerMountainCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerMountainCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> {
public:
    /* template argument T = GameEffects::Requirements::PlayerNotCompetingMinors */
    using pointer = GameEffects::Requirements::PlayerNotCompetingMinors *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > >;
    // XP2 declaration 0x25cdcf0
    Allocator();
    // XP2 declaration 0x25cdf20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> &);
    // XP2 declaration 0x25cdd30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerNotCompetingMinors *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerNotCompetingMinors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> {
public:
    /* template argument T = GameEffects::Requirements::PlayerNotInvolvedMinors */
    using pointer = GameEffects::Requirements::PlayerNotInvolvedMinors *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > >;
    // XP2 declaration 0x25ce510
    Allocator();
    // XP2 declaration 0x25ce750
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> &);
    // XP2 declaration 0x25ce550
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerNotInvolvedMinors *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerNukeLover> {
public:
    /* template argument T = GameEffects::Requirements::PlayerNukeLover */
    using pointer = GameEffects::Requirements::PlayerNukeLover *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > >;
    // XP2 declaration 0x2534c60
    Allocator();
    // XP2 declaration 0x2534e90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> &);
    // XP2 declaration 0x2534f80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerNukeLover *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerNukeLover>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> {
public:
    /* template argument T = GameEffects::Requirements::PlayerOnNonHomeContinent */
    using pointer = GameEffects::Requirements::PlayerOnNonHomeContinent *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > >;
    // XP2 declaration 0x25ced80
    Allocator();
    // XP2 declaration 0x25cefc0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> &);
    // XP2 declaration 0x25cedc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerOnNonHomeContinent *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerOwnsObject> {
public:
    /* template argument T = GameEffects::Requirements::PlayerOwnsObject */
    using pointer = GameEffects::Requirements::PlayerOwnsObject *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > >;
    // XP2 declaration 0x2535480
    Allocator();
    // XP2 declaration 0x25356b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> &);
    // XP2 declaration 0x25354c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerOwnsObject *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerOwnsObject>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> {
public:
    /* template argument T = GameEffects::Requirements::PlayerPeacefulOnContinent */
    using pointer = GameEffects::Requirements::PlayerPeacefulOnContinent *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > >;
    // XP2 declaration 0x25cf5f0
    Allocator();
    // XP2 declaration 0x25cf810
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> &);
    // XP2 declaration 0x25cf900
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerPeacefulOnContinent *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerPillageLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerPillageLead */
    using pointer = GameEffects::Requirements::PlayerPillageLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > >;
    // XP2 declaration 0x25cfe00
    Allocator();
    // XP2 declaration 0x25d0030
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> &);
    // XP2 declaration 0x25cfe40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerPillageLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerPillageLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerPopulationLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerPopulationLead */
    using pointer = GameEffects::Requirements::PlayerPopulationLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > >;
    // XP2 declaration 0x25d0610
    Allocator();
    // XP2 declaration 0x25d0840
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> &);
    // XP2 declaration 0x25d0650
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerPopulationLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerPopulationLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerReligionNotReceived> {
public:
    /* template argument T = GameEffects::Requirements::PlayerReligionNotReceived */
    using pointer = GameEffects::Requirements::PlayerReligionNotReceived *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > >;
    // XP2 declaration 0x2535c60
    Allocator();
    // XP2 declaration 0x2535e90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> &);
    // XP2 declaration 0x2535ca0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerReligionNotReceived *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerReligionNotReceived>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerReligionReceived> {
public:
    /* template argument T = GameEffects::Requirements::PlayerReligionReceived */
    using pointer = GameEffects::Requirements::PlayerReligionReceived *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > >;
    // XP2 declaration 0x2536470
    Allocator();
    // XP2 declaration 0x25366a0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> &);
    // XP2 declaration 0x25364b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerReligionReceived *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerReligionReceived>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> {
public:
    /* template argument T = GameEffects::Requirements::PlayerSharesHomeContinent */
    using pointer = GameEffects::Requirements::PlayerSharesHomeContinent *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > >;
    // XP2 declaration 0x25d0e30
    Allocator();
    // XP2 declaration 0x25d1070
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> &);
    // XP2 declaration 0x25d0e70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerSharesHomeContinent *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerSharesHomeContinent>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerStandingArmyLead> {
public:
    /* template argument T = GameEffects::Requirements::PlayerStandingArmyLead */
    using pointer = GameEffects::Requirements::PlayerStandingArmyLead *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > >;
    // XP2 declaration 0x2536c80
    Allocator();
    // XP2 declaration 0x2536eb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> &);
    // XP2 declaration 0x2536fa0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlayerStandingArmyLead *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlayerStandingArmyLead>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerStandingArmyLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerStandingArmyLead> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > > &);
    // XP2 declaration 0x2463f80
    void Allocator<GameEffects::Collections::PlayerPlotYields>(const GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > > &);
    // XP2 declaration 0x2463fd0
    ~Allocator();
    // XP2 declaration 0x2463f90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2464120
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::PlayerPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > > &);
    // XP2 declaration 0x2621070
    void Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType>(const GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > > &);
    // XP2 declaration 0x26210d0
    ~Allocator();
    // XP2 declaration 0x2621080
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2621210
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType, GameEffects::Memory::Allocator<GameEffects::Effects::PlayerSendOutGoldToEmergenciesOfType> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > > &);
    // XP2 declaration 0x252ebf0
    void Allocator<GameEffects::Requirements::PlayerIsMinor>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > > &);
    // XP2 declaration 0x252ec40
    ~Allocator();
    // XP2 declaration 0x252ec00
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x252ed70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsMinor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsMinor> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > > &);
    // XP2 declaration 0x252f3e0
    void Allocator<GameEffects::Requirements::PlayerIsNeighbor>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > > &);
    // XP2 declaration 0x252f430
    ~Allocator();
    // XP2 declaration 0x252f3f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x252f5a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNeighbor, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNeighbor> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > > &);
    // XP2 declaration 0x252fbc0
    void Allocator<GameEffects::Requirements::PlayerIsNotWarmonger>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > > &);
    // XP2 declaration 0x252fc10
    ~Allocator();
    // XP2 declaration 0x252fbd0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x252fd80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsNotWarmonger, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsNotWarmonger> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > > &);
    // XP2 declaration 0x2530420
    void Allocator<GameEffects::Requirements::PlayerIsReligionFounder>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > > &);
    // XP2 declaration 0x2530470
    ~Allocator();
    // XP2 declaration 0x2530430
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25305a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsReligionFounder, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsReligionFounder> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > > &);
    // XP2 declaration 0x25ca4e0
    void Allocator<GameEffects::Requirements::PlayerIsSameReligion>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > > &);
    // XP2 declaration 0x25ca530
    ~Allocator();
    // XP2 declaration 0x25ca4f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ca690
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameReligion, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameReligion> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > > &);
    // XP2 declaration 0x25cad00
    void Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > > &);
    // XP2 declaration 0x25cad50
    ~Allocator();
    // XP2 declaration 0x25cad10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25caec0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSecretSociety, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSecretSociety> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > > &);
    // XP2 declaration 0x25cb510
    void Allocator<GameEffects::Requirements::PlayerIsSameSex>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > > &);
    // XP2 declaration 0x25cb560
    ~Allocator();
    // XP2 declaration 0x25cb520
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25cb6a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSameSex, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSameSex> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > > &);
    // XP2 declaration 0x25cbce0
    void Allocator<GameEffects::Requirements::PlayerIsSharingInfo>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > > &);
    // XP2 declaration 0x25cbd30
    ~Allocator();
    // XP2 declaration 0x25cbcf0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25cbf70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSharingInfo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSharingInfo> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > > &);
    // XP2 declaration 0x25cc5d0
    void Allocator<GameEffects::Requirements::PlayerIsSuzerain>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > > &);
    // XP2 declaration 0x25cc620
    ~Allocator();
    // XP2 declaration 0x25cc5e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25cc7e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerain, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerain> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > > &);
    // XP2 declaration 0x2633370
    void Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > > &);
    // XP2 declaration 0x26333c0
    ~Allocator();
    // XP2 declaration 0x2633380
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2633520
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainBonusEnabled> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > > &);
    // XP2 declaration 0x2530c00
    void Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > > &);
    // XP2 declaration 0x2530c50
    ~Allocator();
    // XP2 declaration 0x2530c10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2530dc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainOfX, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainOfX> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > > &);
    // XP2 declaration 0x25cce40
    void Allocator<GameEffects::Requirements::PlayerIsSuzerainXType>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > > &);
    // XP2 declaration 0x25cce90
    ~Allocator();
    // XP2 declaration 0x25cce50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25cd000
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsSuzerainXType, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsSuzerainXType> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > > &);
    // XP2 declaration 0x2531620
    void Allocator<GameEffects::Requirements::PlayerIsTeamMember>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > > &);
    // XP2 declaration 0x2531670
    ~Allocator();
    // XP2 declaration 0x2531630
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25317a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerIsTeamMember, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerIsTeamMember> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > > &);
    // XP2 declaration 0x2531e10
    void Allocator<GameEffects::Requirements::PlayerLeaderTagMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > > &);
    // XP2 declaration 0x2531e60
    ~Allocator();
    // XP2 declaration 0x2531e20
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2531f90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTagMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTagMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > > &);
    // XP2 declaration 0x25325f0
    void Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > > &);
    // XP2 declaration 0x2532640
    ~Allocator();
    // XP2 declaration 0x2532600
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2532780
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerLeaderTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerLeaderTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > > &);
    // XP2 declaration 0x2532de0
    void Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > > &);
    // XP2 declaration 0x2532e30
    ~Allocator();
    // XP2 declaration 0x2532df0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2532f90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMajorityReligionIsOwner, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMajorityReligionIsOwner> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > > &);
    // XP2 declaration 0x25335f0
    void Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > > &);
    // XP2 declaration 0x2533640
    ~Allocator();
    // XP2 declaration 0x2533600
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25337b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMeetsScoreThreshold, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMeetsScoreThreshold> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > > &);
    // XP2 declaration 0x2533e00
    void Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > > &);
    // XP2 declaration 0x2533e50
    ~Allocator();
    // XP2 declaration 0x2533e10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2533fd0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMetXTurnsAgo, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMetXTurnsAgo> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > > &);
    // XP2 declaration 0x2534640
    void Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > > &);
    // XP2 declaration 0x2534690
    ~Allocator();
    // XP2 declaration 0x2534650
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25347f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMilitaryStrengthLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMilitaryStrengthLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > > &);
    // XP2 declaration 0x25cd680
    void Allocator<GameEffects::Requirements::PlayerMountainCities>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > > &);
    // XP2 declaration 0x25cd6d0
    ~Allocator();
    // XP2 declaration 0x25cd690
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25cd880
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerMountainCities, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerMountainCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > > &);
    // XP2 declaration 0x25cdee0
    void Allocator<GameEffects::Requirements::PlayerNotCompetingMinors>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > > &);
    // XP2 declaration 0x25cdf30
    ~Allocator();
    // XP2 declaration 0x25cdef0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ce090
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotCompetingMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotCompetingMinors> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > > &);
    // XP2 declaration 0x25ce710
    void Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > > &);
    // XP2 declaration 0x25ce760
    ~Allocator();
    // XP2 declaration 0x25ce720
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ce900
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNotInvolvedMinors, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNotInvolvedMinors> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > > &);
    // XP2 declaration 0x2534e50
    void Allocator<GameEffects::Requirements::PlayerNukeLover>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > > &);
    // XP2 declaration 0x2534ea0
    ~Allocator();
    // XP2 declaration 0x2534e60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2535010
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerNukeLover, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerNukeLover> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > > &);
    // XP2 declaration 0x25cef80
    void Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > > &);
    // XP2 declaration 0x25cefd0
    ~Allocator();
    // XP2 declaration 0x25cef90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25cf180
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOnNonHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOnNonHomeContinent> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > > &);
    // XP2 declaration 0x2535670
    void Allocator<GameEffects::Requirements::PlayerOwnsObject>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > > &);
    // XP2 declaration 0x25356c0
    ~Allocator();
    // XP2 declaration 0x2535680
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25357f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerOwnsObject, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerOwnsObject> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > > &);
    // XP2 declaration 0x25cf7d0
    void Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > > &);
    // XP2 declaration 0x25cf820
    ~Allocator();
    // XP2 declaration 0x25cf7e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25cf990
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPeacefulOnContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPeacefulOnContinent> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > > &);
    // XP2 declaration 0x25cfff0
    void Allocator<GameEffects::Requirements::PlayerPillageLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > > &);
    // XP2 declaration 0x25d0040
    ~Allocator();
    // XP2 declaration 0x25d0000
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d01a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPillageLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPillageLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > > &);
    // XP2 declaration 0x25d0800
    void Allocator<GameEffects::Requirements::PlayerPopulationLead>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > > &);
    // XP2 declaration 0x25d0850
    ~Allocator();
    // XP2 declaration 0x25d0810
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d09c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerPopulationLead, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerPopulationLead> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > > &);
    // XP2 declaration 0x2535e50
    void Allocator<GameEffects::Requirements::PlayerReligionNotReceived>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > > &);
    // XP2 declaration 0x2535ea0
    ~Allocator();
    // XP2 declaration 0x2535e60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2536000
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionNotReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionNotReceived> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > > &);
    // XP2 declaration 0x2536660
    void Allocator<GameEffects::Requirements::PlayerReligionReceived>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > > &);
    // XP2 declaration 0x25366b0
    ~Allocator();
    // XP2 declaration 0x2536670
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2536810
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerReligionReceived, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerReligionReceived> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > > &);
    // XP2 declaration 0x25d1030
    void Allocator<GameEffects::Requirements::PlayerSharesHomeContinent>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > > &);
    // XP2 declaration 0x25d1080
    ~Allocator();
    // XP2 declaration 0x25d1040
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25d1230
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlayerSharesHomeContinent, GameEffects::Memory::Allocator<GameEffects::Requirements::PlayerSharesHomeContinent> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
