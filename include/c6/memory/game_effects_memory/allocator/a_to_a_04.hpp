#pragma once

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityInnerDefense> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityInnerDefense */
    using pointer = GameEffects::Effects::AdjustCityInnerDefense *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > >;
    // XP2 declaration 0x2475070
    Allocator();
    // XP2 declaration 0x24751d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> &);
    // XP2 declaration 0x24750b0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityInnerDefense *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityInnerDefense>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityNationalParkTourism */
    using pointer = GameEffects::Effects::AdjustCityNationalParkTourism *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > >;
    // XP2 declaration 0x25ebd70
    Allocator();
    // XP2 declaration 0x25ebed0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> &);
    // XP2 declaration 0x25ebdb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityNationalParkTourism *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityNationalParkTourism>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityOuterDefense> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityOuterDefense */
    using pointer = GameEffects::Effects::AdjustCityOuterDefense *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > >;
    // XP2 declaration 0x24755d0
    Allocator();
    // XP2 declaration 0x2475730
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> &);
    // XP2 declaration 0x2475610
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityOuterDefense *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityOuterDefense>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityPopulation> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityPopulation */
    using pointer = GameEffects::Effects::AdjustCityPopulation *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > >;
    // XP2 declaration 0x2475b30
    Allocator();
    // XP2 declaration 0x2475c90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> &);
    // XP2 declaration 0x2475b70
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityPopulation *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityPopulation>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityPopulationCreateUnit */
    using pointer = GameEffects::Effects::AdjustCityPopulationCreateUnit *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > >;
    // XP2 declaration 0x25ec2d0
    Allocator();
    // XP2 declaration 0x25ec420
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> &);
    // XP2 declaration 0x25ec510
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityPopulationCreateUnit *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityPreventBypassOuterDefenses */
    using pointer = GameEffects::Effects::AdjustCityPreventBypassOuterDefenses *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > >;
    // XP2 declaration 0x25ec810
    Allocator();
    // XP2 declaration 0x25ec970
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> &);
    // XP2 declaration 0x25ec850
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityPreventBypassOuterDefenses *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses */
    using pointer = GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > >;
    // XP2 declaration 0x25ecd50
    Allocator();
    // XP2 declaration 0x25ecea0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> &);
    // XP2 declaration 0x25ecf90
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityProductionBuilding> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityProductionBuilding */
    using pointer = GameEffects::Effects::AdjustCityProductionBuilding *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > >;
    // XP2 declaration 0x2476090
    Allocator();
    // XP2 declaration 0x24761f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> &);
    // XP2 declaration 0x24760d0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityProductionBuilding *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityProductionBuilding>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityProductionDistrict> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityProductionDistrict */
    using pointer = GameEffects::Effects::AdjustCityProductionDistrict *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > >;
    // XP2 declaration 0x24765f0
    Allocator();
    // XP2 declaration 0x2476740
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> &);
    // XP2 declaration 0x2476830
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityProductionDistrict *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityProductionDistrict>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityProductionUnit> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityProductionUnit */
    using pointer = GameEffects::Effects::AdjustCityProductionUnit *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > >;
    // XP2 declaration 0x2476b50
    Allocator();
    // XP2 declaration 0x2476cb0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> &);
    // XP2 declaration 0x2476b90
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityProductionUnit *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityProductionUnit>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityProperty> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityProperty */
    using pointer = GameEffects::Effects::AdjustCityProperty *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > >;
    // XP2 declaration 0x24770b0
    Allocator();
    // XP2 declaration 0x2477210
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> &);
    // XP2 declaration 0x24770f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityProperty *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityProperty>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityRangedStrike> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityRangedStrike */
    using pointer = GameEffects::Effects::AdjustCityRangedStrike *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > >;
    // XP2 declaration 0x2477780
    Allocator();
    // XP2 declaration 0x24778e0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> &);
    // XP2 declaration 0x24777c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityRangedStrike *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityRangedStrike>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityReligionExtraPromotions */
    using pointer = GameEffects::Effects::AdjustCityReligionExtraPromotions *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > >;
    // XP2 declaration 0x2477ce0
    Allocator();
    // XP2 declaration 0x2477e30
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> &);
    // XP2 declaration 0x2477f20
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityReligionExtraPromotions *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityReligionIgnoreCombat */
    using pointer = GameEffects::Effects::AdjustCityReligionIgnoreCombat *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > >;
    // XP2 declaration 0x257c080
    Allocator();
    // XP2 declaration 0x257c1d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> &);
    // XP2 declaration 0x257c2c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityReligionIgnoreCombat *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityReligionIgnorePressure */
    using pointer = GameEffects::Effects::AdjustCityReligionIgnorePressure *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > >;
    // XP2 declaration 0x257c5e0
    Allocator();
    // XP2 declaration 0x257c740
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> &);
    // XP2 declaration 0x257c620
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityReligionIgnorePressure *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityReligionOnCapture */
    using pointer = GameEffects::Effects::AdjustCityReligionOnCapture *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > >;
    // XP2 declaration 0x2478240
    Allocator();
    // XP2 declaration 0x2478390
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> &);
    // XP2 declaration 0x2478480
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityReligionOnCapture *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligionOnCapture>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligionPressure> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityReligionPressure */
    using pointer = GameEffects::Effects::AdjustCityReligionPressure *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > >;
    // XP2 declaration 0x257cb40
    Allocator();
    // XP2 declaration 0x257cc90
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> &);
    // XP2 declaration 0x257cd80
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityReligionPressure *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligionPressure>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityReligiousCombatBonus */
    using pointer = GameEffects::Effects::AdjustCityReligiousCombatBonus *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > >;
    // XP2 declaration 0x257d0a0
    Allocator();
    // XP2 declaration 0x257d1f0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> &);
    // XP2 declaration 0x257d2e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityReligiousCombatBonus *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligiousHeal> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityReligiousHeal */
    using pointer = GameEffects::Effects::AdjustCityReligiousHeal *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > >;
    // XP2 declaration 0x257d600
    Allocator();
    // XP2 declaration 0x257d760
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> &);
    // XP2 declaration 0x257d640
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityReligiousHeal *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityReligiousHeal>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityRequiredPower> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityRequiredPower */
    using pointer = GameEffects::Effects::AdjustCityRequiredPower *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > >;
    // XP2 declaration 0x25ed2b0
    Allocator();
    // XP2 declaration 0x25ed410
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> &);
    // XP2 declaration 0x25ed2f0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityRequiredPower *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityRequiredPower>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityResourceHarvestBonus */
    using pointer = GameEffects::Effects::AdjustCityResourceHarvestBonus *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > >;
    // XP2 declaration 0x257db60
    Allocator();
    // XP2 declaration 0x257dcc0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> &);
    // XP2 declaration 0x257dba0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityResourceHarvestBonus *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> {
public:
    /* template argument T = GameEffects::Effects::AdjustCitySettlerConsumePop */
    using pointer = GameEffects::Effects::AdjustCitySettlerConsumePop *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > >;
    // XP2 declaration 0x257e0c0
    Allocator();
    // XP2 declaration 0x257e210
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> &);
    // XP2 declaration 0x257e300
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCitySettlerConsumePop *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCitySiegeProtection> {
public:
    /* template argument T = GameEffects::Effects::AdjustCitySiegeProtection */
    using pointer = GameEffects::Effects::AdjustCitySiegeProtection *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > >;
    // XP2 declaration 0x257e620
    Allocator();
    // XP2 declaration 0x257e780
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> &);
    // XP2 declaration 0x257e660
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCitySiegeProtection *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCitySiegeProtection>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCitySpyBonus> {
public:
    /* template argument T = GameEffects::Effects::AdjustCitySpyBonus */
    using pointer = GameEffects::Effects::AdjustCitySpyBonus *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > >;
    // XP2 declaration 0x24787a0
    Allocator();
    // XP2 declaration 0x2478900
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> &);
    // XP2 declaration 0x24787e0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCitySpyBonus *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCitySpyBonus>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield */
    using pointer = GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > >;
    // XP2 declaration 0x2478d00
    Allocator();
    // XP2 declaration 0x2478e60
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> &);
    // XP2 declaration 0x2478d40
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityStateTradeRouteFlatYield */
    using pointer = GameEffects::Effects::AdjustCityStateTradeRouteFlatYield *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > >;
    // XP2 declaration 0x2479260
    Allocator();
    // XP2 declaration 0x24793b0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> &);
    // XP2 declaration 0x24794a0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityStateTradeRouteFlatYield *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier */
    using pointer = GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > >;
    // XP2 declaration 0x25ed810
    Allocator();
    // XP2 declaration 0x25ed970
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> &);
    // XP2 declaration 0x25ed850
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTourism> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityTourism */
    using pointer = GameEffects::Effects::AdjustCityTourism *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > >;
    // XP2 declaration 0x257eb80
    Allocator();
    // XP2 declaration 0x257ece0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> &);
    // XP2 declaration 0x257ebc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityTourism *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTourism>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTourismLateEras> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityTourismLateEras */
    using pointer = GameEffects::Effects::AdjustCityTourismLateEras *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > >;
    // XP2 declaration 0x24797c0
    Allocator();
    // XP2 declaration 0x2479910
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> &);
    // XP2 declaration 0x2479a00
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityTourismLateEras *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTourismLateEras>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityTourismPerFeature */
    using pointer = GameEffects::Effects::AdjustCityTourismPerFeature *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > >;
    // XP2 declaration 0x25edd70
    Allocator();
    // XP2 declaration 0x25eded0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> &);
    // XP2 declaration 0x25eddb0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityTourismPerFeature *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTourismPerFeature>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic */
    using pointer = GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > >;
    // XP2 declaration 0x2479d20
    Allocator();
    // XP2 declaration 0x2479e70
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> &);
    // XP2 declaration 0x2479f60
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityTradeRouteYieldForInternational */
    using pointer = GameEffects::Effects::AdjustCityTradeRouteYieldForInternational *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > >;
    // XP2 declaration 0x247a280
    Allocator();
    // XP2 declaration 0x247a3d0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> &);
    // XP2 declaration 0x247a4c0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityTradeRouteYieldForInternational *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational */
    using pointer = GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > >;
    // XP2 declaration 0x247a7e0
    Allocator();
    // XP2 declaration 0x247a960
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> &);
    // XP2 declaration 0x247aa50
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > >
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>::rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > > {
public:
    /* template argument U = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > */
    using other = GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > >;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>
namespace GameEffects::Memory {
struct Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> {
public:
    /* template argument T = GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic */
    using pointer = GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic *;
    struct rebind<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> > >;
    // XP2 declaration 0x247ad80
    Allocator();
    // XP2 declaration 0x247aed0
    Allocator(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> & other);
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> & operator=(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic> &);
    // XP2 declaration 0x247afc0
    ~Allocator();
    // No separate body
    GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>::pointer allocate(size_type, const void *);
    // No separate body
    void deallocate(GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic *, size_type);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > > &);
    // XP2 declaration 0x2475190
    void Allocator<GameEffects::Effects::AdjustCityInnerDefense>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > > &);
    // XP2 declaration 0x24751f0
    ~Allocator();
    // XP2 declaration 0x24751a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2475310
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityInnerDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityInnerDefense> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > > &);
    // XP2 declaration 0x25ebe90
    void Allocator<GameEffects::Effects::AdjustCityNationalParkTourism>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > > &);
    // XP2 declaration 0x25ebef0
    ~Allocator();
    // XP2 declaration 0x25ebea0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ec010
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityNationalParkTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityNationalParkTourism> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > > &);
    // XP2 declaration 0x24756f0
    void Allocator<GameEffects::Effects::AdjustCityOuterDefense>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > > &);
    // XP2 declaration 0x2475750
    ~Allocator();
    // XP2 declaration 0x2475700
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2475870
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityOuterDefense, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityOuterDefense> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > > &);
    // XP2 declaration 0x2475c50
    void Allocator<GameEffects::Effects::AdjustCityPopulation>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > > &);
    // XP2 declaration 0x2475cb0
    ~Allocator();
    // XP2 declaration 0x2475c60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2475dd0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulation, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulation> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > > &);
    // XP2 declaration 0x25ec3e0
    void Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > > &);
    // XP2 declaration 0x25ec440
    ~Allocator();
    // XP2 declaration 0x25ec3f0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ec570
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPopulationCreateUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPopulationCreateUnit> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > > &);
    // XP2 declaration 0x25ec930
    void Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > > &);
    // XP2 declaration 0x25ec990
    ~Allocator();
    // XP2 declaration 0x25ec940
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ecab0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventBypassOuterDefenses> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > > &);
    // XP2 declaration 0x25ece60
    void Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > > &);
    // XP2 declaration 0x25ecec0
    ~Allocator();
    // XP2 declaration 0x25ece70
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ecff0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityPreventMeleeAttackOuterDefenses> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > > &);
    // XP2 declaration 0x24761b0
    void Allocator<GameEffects::Effects::AdjustCityProductionBuilding>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > > &);
    // XP2 declaration 0x2476210
    ~Allocator();
    // XP2 declaration 0x24761c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2476330
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionBuilding, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionBuilding> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > > &);
    // XP2 declaration 0x2476700
    void Allocator<GameEffects::Effects::AdjustCityProductionDistrict>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > > &);
    // XP2 declaration 0x2476760
    ~Allocator();
    // XP2 declaration 0x2476710
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2476890
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionDistrict, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionDistrict> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > > &);
    // XP2 declaration 0x2476c70
    void Allocator<GameEffects::Effects::AdjustCityProductionUnit>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > > &);
    // XP2 declaration 0x2476cd0
    ~Allocator();
    // XP2 declaration 0x2476c80
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2476df0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProductionUnit, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProductionUnit> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > > &);
    // XP2 declaration 0x24771d0
    void Allocator<GameEffects::Effects::AdjustCityProperty>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > > &);
    // XP2 declaration 0x2477230
    ~Allocator();
    // XP2 declaration 0x24771e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2477350
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityProperty, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityProperty> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > > &);
    // XP2 declaration 0x24778a0
    void Allocator<GameEffects::Effects::AdjustCityRangedStrike>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > > &);
    // XP2 declaration 0x2477900
    ~Allocator();
    // XP2 declaration 0x24778b0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2477a20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRangedStrike, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRangedStrike> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > > &);
    // XP2 declaration 0x2477df0
    void Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > > &);
    // XP2 declaration 0x2477e50
    ~Allocator();
    // XP2 declaration 0x2477e00
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2477f80
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionExtraPromotions, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionExtraPromotions> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > > &);
    // XP2 declaration 0x257c190
    void Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > > &);
    // XP2 declaration 0x257c1f0
    ~Allocator();
    // XP2 declaration 0x257c1a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x257c320
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnoreCombat, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnoreCombat> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > > &);
    // XP2 declaration 0x257c700
    void Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > > &);
    // XP2 declaration 0x257c760
    ~Allocator();
    // XP2 declaration 0x257c710
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x257c880
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionIgnorePressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionIgnorePressure> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > > &);
    // XP2 declaration 0x2478350
    void Allocator<GameEffects::Effects::AdjustCityReligionOnCapture>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > > &);
    // XP2 declaration 0x24783b0
    ~Allocator();
    // XP2 declaration 0x2478360
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x24784e0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionOnCapture, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionOnCapture> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > > &);
    // XP2 declaration 0x257cc50
    void Allocator<GameEffects::Effects::AdjustCityReligionPressure>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > > &);
    // XP2 declaration 0x257ccb0
    ~Allocator();
    // XP2 declaration 0x257cc60
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x257cde0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligionPressure, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligionPressure> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > > &);
    // XP2 declaration 0x257d1b0
    void Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > > &);
    // XP2 declaration 0x257d210
    ~Allocator();
    // XP2 declaration 0x257d1c0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x257d340
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousCombatBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousCombatBonus> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > > &);
    // XP2 declaration 0x257d720
    void Allocator<GameEffects::Effects::AdjustCityReligiousHeal>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > > &);
    // XP2 declaration 0x257d780
    ~Allocator();
    // XP2 declaration 0x257d730
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x257d8a0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityReligiousHeal, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityReligiousHeal> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > > &);
    // XP2 declaration 0x25ed3d0
    void Allocator<GameEffects::Effects::AdjustCityRequiredPower>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > > &);
    // XP2 declaration 0x25ed430
    ~Allocator();
    // XP2 declaration 0x25ed3e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ed550
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityRequiredPower, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityRequiredPower> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > > &);
    // XP2 declaration 0x257dc80
    void Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > > &);
    // XP2 declaration 0x257dce0
    ~Allocator();
    // XP2 declaration 0x257dc90
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x257de00
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityResourceHarvestBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityResourceHarvestBonus> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > > &);
    // XP2 declaration 0x257e1d0
    void Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > > &);
    // XP2 declaration 0x257e230
    ~Allocator();
    // XP2 declaration 0x257e1e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x257e360
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySettlerConsumePop, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySettlerConsumePop> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > > &);
    // XP2 declaration 0x257e740
    void Allocator<GameEffects::Effects::AdjustCitySiegeProtection>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > > &);
    // XP2 declaration 0x257e7a0
    ~Allocator();
    // XP2 declaration 0x257e750
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x257e8c0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySiegeProtection, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySiegeProtection> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > > &);
    // XP2 declaration 0x24788c0
    void Allocator<GameEffects::Effects::AdjustCitySpyBonus>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > > &);
    // XP2 declaration 0x2478920
    ~Allocator();
    // XP2 declaration 0x24788d0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2478a40
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCitySpyBonus, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCitySpyBonus> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > > &);
    // XP2 declaration 0x2478e20
    void Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > > &);
    // XP2 declaration 0x2478e80
    ~Allocator();
    // XP2 declaration 0x2478e30
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2478fa0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > > &);
    // XP2 declaration 0x2479370
    void Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > > &);
    // XP2 declaration 0x24793d0
    ~Allocator();
    // XP2 declaration 0x2479380
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2479500
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStateTradeRouteFlatYield> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > > &);
    // XP2 declaration 0x25ed930
    void Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > > &);
    // XP2 declaration 0x25ed990
    ~Allocator();
    // XP2 declaration 0x25ed940
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25edab0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > > &);
    // XP2 declaration 0x257eca0
    void Allocator<GameEffects::Effects::AdjustCityTourism>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > > &);
    // XP2 declaration 0x257ed00
    ~Allocator();
    // XP2 declaration 0x257ecb0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x257ee20
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourism, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourism> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > > &);
    // XP2 declaration 0x24798d0
    void Allocator<GameEffects::Effects::AdjustCityTourismLateEras>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > > &);
    // XP2 declaration 0x2479930
    ~Allocator();
    // XP2 declaration 0x24798e0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2479a60
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismLateEras, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismLateEras> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > > &);
    // XP2 declaration 0x25ede90
    void Allocator<GameEffects::Effects::AdjustCityTourismPerFeature>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > > &);
    // XP2 declaration 0x25edef0
    ~Allocator();
    // XP2 declaration 0x25edea0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x25ee010
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTourismPerFeature, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTourismPerFeature> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > > &);
    // XP2 declaration 0x2479e30
    void Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > > &);
    // XP2 declaration 0x2479e90
    ~Allocator();
    // XP2 declaration 0x2479e40
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x2479fc0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > > &);
    // XP2 declaration 0x247a390
    void Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > > &);
    // XP2 declaration 0x247a3f0
    ~Allocator();
    // XP2 declaration 0x247a3a0
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x247a520
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational> > * ptr, size_type n);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > >
namespace GameEffects::Memory {
struct Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > > {
public:
    /* template argument T = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > */
    using size_type = size_t;
    using pointer = std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > *;
    // No separate body
    Allocator();
    // No separate body
    Allocator(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > > &);
    // XP2 declaration 0x247a920
    void Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>(const GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> & other);
    // No separate body
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > > & operator=(const GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > > &);
    // XP2 declaration 0x247a980
    ~Allocator();
    // XP2 declaration 0x247a930
    GameEffects::Memory::Allocator<std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > >::pointer allocate(size_type n, const void * hint);
    // XP2 declaration 0x247aac0
    void deallocate(std::__1::__shared_ptr_emplace<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational, GameEffects::Memory::Allocator<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational> > * ptr, size_type n);
};
}
#endif // XP2 scaffold
