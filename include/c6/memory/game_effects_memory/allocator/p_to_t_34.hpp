#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllPlotYields> {
public:
    /* template argument T = GameEffects::Collections::AllPlotYields */
    using pointer = GameEffects::Collections::AllPlotYields *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > >;
    // XP2 declaration 0x2459790
    Allocator();
    // XP2 declaration 0x2459a90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> &);
    // XP2 declaration 0x24598b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::AllPlotYields *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::AllPlotYields>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::SinglePlotYields> {
public:
    /* template argument T = GameEffects::Collections::SinglePlotYields */
    using pointer = GameEffects::Collections::SinglePlotYields *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > >;
    // XP2 declaration 0x2464e50
    Allocator();
    // XP2 declaration 0x2465140
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> &);
    // XP2 declaration 0x2465230
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::SinglePlotYields *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::SinglePlotYields>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamCapitalCities> {
public:
    /* template argument T = GameEffects::Collections::TeamCapitalCities */
    using pointer = GameEffects::Collections::TeamCapitalCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > >;
    // XP2 declaration 0x2465720
    Allocator();
    // XP2 declaration 0x2465a10
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> &);
    // XP2 declaration 0x2465b00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::TeamCapitalCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamCapitalCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamCapturedCities> {
public:
    /* template argument T = GameEffects::Collections::TeamCapturedCities */
    using pointer = GameEffects::Collections::TeamCapturedCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > >;
    // XP2 declaration 0x2465ff0
    Allocator();
    // XP2 declaration 0x24662e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> &);
    // XP2 declaration 0x24663d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::TeamCapturedCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamCapturedCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamCities> {
public:
    /* template argument T = GameEffects::Collections::TeamCities */
    using pointer = GameEffects::Collections::TeamCities *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > >;
    // XP2 declaration 0x25700d0
    Allocator();
    // XP2 declaration 0x25703d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> &);
    // XP2 declaration 0x25701f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::TeamCities *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamCities>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamDistricts> {
public:
    /* template argument T = GameEffects::Collections::TeamDistricts */
    using pointer = GameEffects::Collections::TeamDistricts *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > >;
    // XP2 declaration 0x25709a0
    Allocator();
    // XP2 declaration 0x2570c90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> &);
    // XP2 declaration 0x2570d80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::TeamDistricts *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamDistricts>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamPlayers> {
public:
    /* template argument T = GameEffects::Collections::TeamPlayers */
    using pointer = GameEffects::Collections::TeamPlayers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > >;
    // XP2 declaration 0x2466990
    Allocator();
    // XP2 declaration 0x2466ca0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> &);
    // XP2 declaration 0x2466ab0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Collections::TeamPlayers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Collections::TeamPlayers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PurchaseProductionInCity> {
public:
    /* template argument T = GameEffects::Effects::PurchaseProductionInCity */
    using pointer = GameEffects::Effects::PurchaseProductionInCity *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > >;
    // XP2 declaration 0x24f99c0
    Allocator();
    // XP2 declaration 0x24f9b20
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> &);
    // XP2 declaration 0x24f9a00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::PurchaseProductionInCity *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::PurchaseProductionInCity>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> {
public:
    /* template argument T = GameEffects::Effects::ReplaceGovernmentSlotType */
    using pointer = GameEffects::Effects::ReplaceGovernmentSlotType *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > >;
    // XP2 declaration 0x25a27e0
    Allocator();
    // XP2 declaration 0x25a2940
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> &);
    // XP2 declaration 0x25a2820
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::ReplaceGovernmentSlotType *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::ReplaceGovernmentSlotType>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::RestoreUnitMovement> {
public:
    /* template argument T = GameEffects::Effects::RestoreUnitMovement */
    using pointer = GameEffects::Effects::RestoreUnitMovement *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > >;
    // XP2 declaration 0x24f9f20
    Allocator();
    // XP2 declaration 0x24fa080
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> &);
    // XP2 declaration 0x24f9f60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::RestoreUnitMovement *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::RestoreUnitMovement>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::RiverAdjacency> {
public:
    /* template argument T = GameEffects::Effects::RiverAdjacency */
    using pointer = GameEffects::Effects::RiverAdjacency *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > >;
    // XP2 declaration 0x25a2d40
    Allocator();
    // XP2 declaration 0x25a2ec0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> &);
    // XP2 declaration 0x25a2fc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::RiverAdjacency *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::RiverAdjacency>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> {
public:
    /* template argument T = GameEffects::Effects::StealPopOnPlotToCreateUnit */
    using pointer = GameEffects::Effects::StealPopOnPlotToCreateUnit *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > >;
    // XP2 declaration 0x24fa480
    Allocator();
    // XP2 declaration 0x24fa5f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> &);
    // XP2 declaration 0x24fa4c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::StealPopOnPlotToCreateUnit *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::PlotYields> {
public:
    /* template argument T = GameEffects::Objects::PlotYields */
    using pointer = GameEffects::Objects::PlotYields *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > >;
    // XP2 declaration 0x24301b0
    Allocator();
    // XP2 declaration 0x262b210
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> &);
    // XP2 declaration 0x24301f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::PlotYields *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::PlotYields>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::PotentialTradeRoute> {
public:
    /* template argument T = GameEffects::Objects::PotentialTradeRoute */
    using pointer = GameEffects::Objects::PotentialTradeRoute *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > >;
    // XP2 declaration 0x26247f0
    Allocator();
    // XP2 declaration 0x26249d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> &);
    // XP2 declaration 0x2624800
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::PotentialTradeRoute *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::PotentialTradeRoute>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::ProposedCombat> {
public:
    /* template argument T = GameEffects::Objects::ProposedCombat */
    using pointer = GameEffects::Objects::ProposedCombat *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > >;
    // XP2 declaration 0x242a8a0
    Allocator();
    // XP2 declaration 0x25df100
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> &);
    // XP2 declaration 0x25df1f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::ProposedCombat *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::ProposedCombat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Team>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Team> {
public:
    /* template argument T = GameEffects::Objects::Team */
    using pointer = GameEffects::Objects::Team *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > >;
    // XP2 declaration 0x2622e70
    Allocator();
    // XP2 declaration 0x2623040
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Objects::Team> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Team> & operator=(const GameEffects::Memory::Allocator<GameEffects::Objects::Team> &);
    // XP2 declaration 0x2622e80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Objects::Team>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Objects::Team *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Objects::Team>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Objects::Team>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotUnitFlanked>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotUnitTypeMatches> {
public:
    /* template argument T = GameEffects::Requirements::PlotUnitTypeMatches */
    using pointer = GameEffects::Requirements::PlotUnitTypeMatches *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > >;
    // XP2 declaration 0x254d2d0
    Allocator();
    // XP2 declaration 0x254d500
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> &);
    // XP2 declaration 0x254d310
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotUnitTypeMatches *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotUnitTypeMatches>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotWonderEra> {
public:
    /* template argument T = GameEffects::Requirements::PlotWonderEra */
    using pointer = GameEffects::Requirements::PlotWonderEra *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > >;
    // XP2 declaration 0x254daf0
    Allocator();
    // XP2 declaration 0x254dd30
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> &);
    // XP2 declaration 0x254de20
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::PlotWonderEra *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::PlotWonderEra>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::RandomValueLessThan> {
public:
    /* template argument T = GameEffects::Requirements::RandomValueLessThan */
    using pointer = GameEffects::Requirements::RandomValueLessThan *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > >;
    // XP2 declaration 0x254e370
    Allocator();
    // XP2 declaration 0x254e590
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> &);
    // XP2 declaration 0x254e680
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::RandomValueLessThan *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::RandomValueLessThan>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::RequirementSetIsMet> {
public:
    /* template argument T = GameEffects::Requirements::RequirementSetIsMet */
    using pointer = GameEffects::Requirements::RequirementSetIsMet *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > >;
    // XP2 declaration 0x254eb70
    Allocator();
    // XP2 declaration 0x254edb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> &);
    // XP2 declaration 0x254ebb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::RequirementSetIsMet *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::RequirementSetIsMet>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::ResidentEmbassy> {
public:
    /* template argument T = GameEffects::Requirements::ResidentEmbassy */
    using pointer = GameEffects::Requirements::ResidentEmbassy *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > >;
    // XP2 declaration 0x254f3a0
    Allocator();
    // XP2 declaration 0x254f5e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> &);
    // XP2 declaration 0x254f3e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::ResidentEmbassy *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::ResidentEmbassy>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::SpecificLeaderEliminated> {
public:
    /* template argument T = GameEffects::Requirements::SpecificLeaderEliminated */
    using pointer = GameEffects::Requirements::SpecificLeaderEliminated *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > >;
    // XP2 declaration 0x254fbd0
    Allocator();
    // XP2 declaration 0x254fdf0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> &);
    // XP2 declaration 0x254fee0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::SpecificLeaderEliminated *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::SpecificLeaderEliminated>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamConqueredXCityStates> {
public:
    /* template argument T = GameEffects::Requirements::TeamConqueredXCityStates */
    using pointer = GameEffects::Requirements::TeamConqueredXCityStates *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > >;
    // XP2 declaration 0x25503e0
    Allocator();
    // XP2 declaration 0x2550610
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> &);
    // XP2 declaration 0x2550700
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TeamConqueredXCityStates *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamConqueredXCityStates>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamDiplomaticVictory> {
public:
    /* template argument T = GameEffects::Requirements::TeamDiplomaticVictory */
    using pointer = GameEffects::Requirements::TeamDiplomaticVictory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > >;
    // XP2 declaration 0x2633bb0
    Allocator();
    // XP2 declaration 0x2633dd0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> &);
    // XP2 declaration 0x2633ec0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TeamDiplomaticVictory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamDiplomaticVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamDominationVictory> {
public:
    /* template argument T = GameEffects::Requirements::TeamDominationVictory */
    using pointer = GameEffects::Requirements::TeamDominationVictory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > >;
    // XP2 declaration 0x25db720
    Allocator();
    // XP2 declaration 0x25db960
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> &);
    // XP2 declaration 0x25db760
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TeamDominationVictory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamDominationVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> {
public:
    /* template argument T = GameEffects::Requirements::TeamHasAncientRivalsVictory */
    using pointer = GameEffects::Requirements::TeamHasAncientRivalsVictory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > >;
    // XP2 declaration 0x2550c60
    Allocator();
    // XP2 declaration 0x2550e90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> &);
    // XP2 declaration 0x2550ca0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TeamHasAncientRivalsVictory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasHighestScore> {
public:
    /* template argument T = GameEffects::Requirements::TeamHasHighestScore */
    using pointer = GameEffects::Requirements::TeamHasHighestScore *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > >;
    // XP2 declaration 0x2551620
    Allocator();
    // XP2 declaration 0x2551850
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> &);
    // XP2 declaration 0x2551940
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TeamHasHighestScore *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasHighestScore>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> {
public:
    /* template argument T = GameEffects::Requirements::TeamHasMostPromotionClass */
    using pointer = GameEffects::Requirements::TeamHasMostPromotionClass *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > >;
    // XP2 declaration 0x25523d0
    Allocator();
    // XP2 declaration 0x2552610
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> &);
    // XP2 declaration 0x2552700
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TeamHasMostPromotionClass *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasMostPromotionClass>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> {
public:
    /* template argument T = GameEffects::Requirements::TeamHasMostReligionFollowers */
    using pointer = GameEffects::Requirements::TeamHasMostReligionFollowers *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > >;
    // XP2 declaration 0x25530f0
    Allocator();
    // XP2 declaration 0x2553320
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> &);
    // XP2 declaration 0x2553130
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TeamHasMostReligionFollowers *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasMostTerritory> {
public:
    /* template argument T = GameEffects::Requirements::TeamHasMostTerritory */
    using pointer = GameEffects::Requirements::TeamHasMostTerritory *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > >;
    // XP2 declaration 0x2553920
    Allocator();
    // XP2 declaration 0x2553b40
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> &);
    // XP2 declaration 0x2553c30
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TeamHasMostTerritory *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasMostTerritory>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> {
public:
    /* template argument T = GameEffects::Requirements::TeamHasMostWMDCityHits */
    using pointer = GameEffects::Requirements::TeamHasMostWMDCityHits *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > >;
    // XP2 declaration 0x2554130
    Allocator();
    // XP2 declaration 0x2554350
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> & operator=(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> &);
    // XP2 declaration 0x2554440
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Requirements::TeamHasMostWMDCityHits *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>
namespace GameEffects::Memory {
struct Allocator<GameEffects::SimpleRequirementDefinition> {
public:
    /* template argument T = GameEffects::SimpleRequirementDefinition */
    using pointer = GameEffects::SimpleRequirementDefinition *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > >;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > >;
    // XP2 declaration 0x242ab50
    Allocator();
    // XP2 declaration 0x25e04f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> & operator=(const GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> &);
    // XP2 declaration 0x242ab90
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::SimpleRequirementDefinition *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::rebind<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::SimpleRequirementDefinition>::rebind<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::rebind<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::SimpleRequirementDefinition>::rebind<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > > &);
    // XP2 declaration 0x2459a50
    void Allocator<GameEffects::Collections::AllPlotYields>(const GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > > &);
    // XP2 declaration 0x2459aa0
    ~Allocator();
    // XP2 declaration 0x2459a60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2459bf0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::AllPlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > > &);
    // XP2 declaration 0x2465100
    void Allocator<GameEffects::Collections::SinglePlotYields>(const GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > > &);
    // XP2 declaration 0x2465150
    ~Allocator();
    // XP2 declaration 0x2465110
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24652b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::SinglePlotYields, GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > > &);
    // XP2 declaration 0x24659d0
    void Allocator<GameEffects::Collections::TeamCapitalCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > > &);
    // XP2 declaration 0x2465a20
    ~Allocator();
    // XP2 declaration 0x24659e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2465ba0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapitalCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > > &);
    // XP2 declaration 0x24662a0
    void Allocator<GameEffects::Collections::TeamCapturedCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > > &);
    // XP2 declaration 0x24662f0
    ~Allocator();
    // XP2 declaration 0x24662b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2466450
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCapturedCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > > &);
    // XP2 declaration 0x2570390
    void Allocator<GameEffects::Collections::TeamCities>(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > > &);
    // XP2 declaration 0x25703e0
    ~Allocator();
    // XP2 declaration 0x25703a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2570550
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamCities, GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > > &);
    // XP2 declaration 0x2570c50
    void Allocator<GameEffects::Collections::TeamDistricts>(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > > &);
    // XP2 declaration 0x2570ca0
    ~Allocator();
    // XP2 declaration 0x2570c60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2570e20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamDistricts, GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > > &);
    // XP2 declaration 0x2466c60
    void Allocator<GameEffects::Collections::TeamPlayers>(const GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > > &);
    // XP2 declaration 0x2466cb0
    ~Allocator();
    // XP2 declaration 0x2466c70
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2466e40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Collections::TeamPlayers, GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > > &);
    // XP2 declaration 0x24f9ae0
    void Allocator<GameEffects::Effects::PurchaseProductionInCity>(const GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > > &);
    // XP2 declaration 0x24f9b40
    ~Allocator();
    // XP2 declaration 0x24f9af0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24f9c60
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::PurchaseProductionInCity, GameEffects::Memory::Allocator<GameEffects::Effects::PurchaseProductionInCity> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > > &);
    // XP2 declaration 0x25a2900
    void Allocator<GameEffects::Effects::ReplaceGovernmentSlotType>(const GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > > &);
    // XP2 declaration 0x25a2960
    ~Allocator();
    // XP2 declaration 0x25a2910
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a2a80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::ReplaceGovernmentSlotType, GameEffects::Memory::Allocator<GameEffects::Effects::ReplaceGovernmentSlotType> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > > &);
    // XP2 declaration 0x24fa040
    void Allocator<GameEffects::Effects::RestoreUnitMovement>(const GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > > &);
    // XP2 declaration 0x24fa0a0
    ~Allocator();
    // XP2 declaration 0x24fa050
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24fa1c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::RestoreUnitMovement, GameEffects::Memory::Allocator<GameEffects::Effects::RestoreUnitMovement> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > > &);
    // XP2 declaration 0x25a2e90
    void Allocator<GameEffects::Effects::RiverAdjacency>(const GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > > &);
    // XP2 declaration 0x25a2ee0
    ~Allocator();
    // XP2 declaration 0x25a2ea0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25a3040
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::RiverAdjacency, GameEffects::Memory::Allocator<GameEffects::Effects::RiverAdjacency> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > > &);
    // XP2 declaration 0x24fa5b0
    void Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit>(const GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > > &);
    // XP2 declaration 0x24fa610
    ~Allocator();
    // XP2 declaration 0x24fa5c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24fa740
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::StealPopOnPlotToCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::StealPopOnPlotToCreateUnit> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > > &);
    // XP2 declaration 0x262b1d0
    void Allocator<GameEffects::Objects::PlotYields>(const GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > > &);
    // XP2 declaration 0x262b220
    ~Allocator();
    // XP2 declaration 0x262b1e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x262b330
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::PlotYields, GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > > &);
    // XP2 declaration 0x2624990
    void Allocator<GameEffects::Objects::PotentialTradeRoute>(const GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > > &);
    // XP2 declaration 0x26249e0
    ~Allocator();
    // XP2 declaration 0x26249a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2624af0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::PotentialTradeRoute, GameEffects::Memory::Allocator<GameEffects::Objects::PotentialTradeRoute> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > > &);
    // XP2 declaration 0x25df0c0
    void Allocator<GameEffects::Objects::ProposedCombat>(const GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > > &);
    // XP2 declaration 0x25df110
    ~Allocator();
    // XP2 declaration 0x25df0d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25df230
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::ProposedCombat, GameEffects::Memory::Allocator<GameEffects::Objects::ProposedCombat> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > > &);
    // XP2 declaration 0x2623000
    void Allocator<GameEffects::Objects::Team>(const GameEffects::Memory::Allocator<GameEffects::Objects::Team> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > > &);
    // XP2 declaration 0x2623050
    ~Allocator();
    // XP2 declaration 0x2623010
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2623160
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Objects::Team, GameEffects::Memory::Allocator<GameEffects::Objects::Team> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > > &);
    // XP2 declaration 0x254cca0
    void Allocator<GameEffects::Requirements::PlotUnitFlanked>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > > &);
    // XP2 declaration 0x254ccf0
    ~Allocator();
    // XP2 declaration 0x254ccb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x254ce60
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitFlanked, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitFlanked> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > > &);
    // XP2 declaration 0x254d4c0
    void Allocator<GameEffects::Requirements::PlotUnitTypeMatches>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > > &);
    // XP2 declaration 0x254d510
    ~Allocator();
    // XP2 declaration 0x254d4d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x254d670
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotUnitTypeMatches, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotUnitTypeMatches> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > > &);
    // XP2 declaration 0x254dcf0
    void Allocator<GameEffects::Requirements::PlotWonderEra>(const GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > > &);
    // XP2 declaration 0x254dd40
    ~Allocator();
    // XP2 declaration 0x254dd00
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x254def0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::PlotWonderEra, GameEffects::Memory::Allocator<GameEffects::Requirements::PlotWonderEra> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > > &);
    // XP2 declaration 0x254e550
    void Allocator<GameEffects::Requirements::RandomValueLessThan>(const GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > > &);
    // XP2 declaration 0x254e5a0
    ~Allocator();
    // XP2 declaration 0x254e560
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x254e6e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::RandomValueLessThan, GameEffects::Memory::Allocator<GameEffects::Requirements::RandomValueLessThan> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > > &);
    // XP2 declaration 0x254ed70
    void Allocator<GameEffects::Requirements::RequirementSetIsMet>(const GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > > &);
    // XP2 declaration 0x254edc0
    ~Allocator();
    // XP2 declaration 0x254ed80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x254ef30
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::RequirementSetIsMet, GameEffects::Memory::Allocator<GameEffects::Requirements::RequirementSetIsMet> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > > &);
    // XP2 declaration 0x254f5a0
    void Allocator<GameEffects::Requirements::ResidentEmbassy>(const GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > > &);
    // XP2 declaration 0x254f5f0
    ~Allocator();
    // XP2 declaration 0x254f5b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x254f760
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::ResidentEmbassy, GameEffects::Memory::Allocator<GameEffects::Requirements::ResidentEmbassy> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > > &);
    // XP2 declaration 0x254fdb0
    void Allocator<GameEffects::Requirements::SpecificLeaderEliminated>(const GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > > &);
    // XP2 declaration 0x254fe00
    ~Allocator();
    // XP2 declaration 0x254fdc0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x254ff70
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::SpecificLeaderEliminated, GameEffects::Memory::Allocator<GameEffects::Requirements::SpecificLeaderEliminated> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > > &);
    // XP2 declaration 0x25505d0
    void Allocator<GameEffects::Requirements::TeamConqueredXCityStates>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > > &);
    // XP2 declaration 0x2550620
    ~Allocator();
    // XP2 declaration 0x25505e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25507f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamConqueredXCityStates, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamConqueredXCityStates> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > > &);
    // XP2 declaration 0x2633d90
    void Allocator<GameEffects::Requirements::TeamDiplomaticVictory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > > &);
    // XP2 declaration 0x2633de0
    ~Allocator();
    // XP2 declaration 0x2633da0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2633f50
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDiplomaticVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDiplomaticVictory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > > &);
    // XP2 declaration 0x25db920
    void Allocator<GameEffects::Requirements::TeamDominationVictory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > > &);
    // XP2 declaration 0x25db970
    ~Allocator();
    // XP2 declaration 0x25db930
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25dbb20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamDominationVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamDominationVictory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > > &);
    // XP2 declaration 0x2550e50
    void Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > > &);
    // XP2 declaration 0x2550ea0
    ~Allocator();
    // XP2 declaration 0x2550e60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2551000
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasAncientRivalsVictory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasAncientRivalsVictory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > > &);
    // XP2 declaration 0x2551810
    void Allocator<GameEffects::Requirements::TeamHasHighestScore>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > > &);
    // XP2 declaration 0x2551860
    ~Allocator();
    // XP2 declaration 0x2551820
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2551a10
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasHighestScore, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasHighestScore> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > > &);
    // XP2 declaration 0x25525d0
    void Allocator<GameEffects::Requirements::TeamHasMostPromotionClass>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > > &);
    // XP2 declaration 0x2552620
    ~Allocator();
    // XP2 declaration 0x25525e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25527f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostPromotionClass, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostPromotionClass> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > > &);
    // XP2 declaration 0x25532e0
    void Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > > &);
    // XP2 declaration 0x2553330
    ~Allocator();
    // XP2 declaration 0x25532f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25534b0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostReligionFollowers, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostReligionFollowers> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > > &);
    // XP2 declaration 0x2553b00
    void Allocator<GameEffects::Requirements::TeamHasMostTerritory>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > > &);
    // XP2 declaration 0x2553b50
    ~Allocator();
    // XP2 declaration 0x2553b10
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2553cc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostTerritory, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostTerritory> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > > &);
    // XP2 declaration 0x2554310
    void Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits>(const GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > > &);
    // XP2 declaration 0x2554360
    ~Allocator();
    // XP2 declaration 0x2554320
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25544f0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Requirements::TeamHasMostWMDCityHits, GameEffects::Memory::Allocator<GameEffects::Requirements::TeamHasMostWMDCityHits> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > > &);
    // XP2 declaration 0x25e04c0
    void Allocator<GameEffects::SimpleRequirementDefinition>(const GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > > &);
    // XP2 declaration 0x25e0510
    ~Allocator();
    // XP2 declaration 0x25e04d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25e0620
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > > &);
    // XP2 declaration 0x25e0d40
    void Allocator<GameEffects::SimpleRequirementDefinition>(const GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > > &);
    // XP2 declaration 0x25e0d80
    ~Allocator();
    // XP2 declaration 0x25e0d50
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25e0e90
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::SimpleRequirementSetDefinition, GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
