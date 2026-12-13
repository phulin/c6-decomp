#pragma once

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllArtifactExtractions> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllArtifactExtractions */
public:
    // XP2 declaration 0x2456ab0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions> &&);
    // XP2 declaration 0x2456be0
    // XP2 declaration 0x2456c10
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2456c30
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2456c40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2456c50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2456c60
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2456de0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2456ec0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllCapitalCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllCapitalCities */
public:
    // XP2 declaration 0x2457570
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities> &&);
    // XP2 declaration 0x24576a0
    // XP2 declaration 0x24576d0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x24576f0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2457700
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2457710
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2457720
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x24578a0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2457980
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllCapturedCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllCapturedCities */
public:
    // XP2 declaration 0x2458120
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities> &&);
    // XP2 declaration 0x2458250
    // XP2 declaration 0x2458280
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x24582a0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24582b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24582c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24582d0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2458450
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2458530
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllCities */
public:
    // XP2 declaration 0x2560250
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities> &&);
    // XP2 declaration 0x2560380
    // XP2 declaration 0x25603b0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x25603d0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25603e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25603f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2560400
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2560580
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2560660
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllDistricts> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllDistricts */
public:
    // XP2 declaration 0x2560b20
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts> &&);
    // XP2 declaration 0x2560c50
    // XP2 declaration 0x2560c80
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2560ca0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2560cb0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2560cc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2560cd0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2560e50
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2560f30
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllPlayers> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllPlayers */
public:
    // XP2 declaration 0x2458ac0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers> &&);
    // XP2 declaration 0x2458bf0
    // XP2 declaration 0x2458c20
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2458c40
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2458c50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2458c60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2458c70
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2458df0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2458ed0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllPlotYields> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllPlotYields */
public:
    // XP2 declaration 0x24593c0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields> &&);
    // XP2 declaration 0x24594f0
    // XP2 declaration 0x2459520
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2459540
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2459550
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2459560
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2459570
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x24596f0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x24597d0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllTeams> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllTeams */
public:
    // XP2 declaration 0x2459e60
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams> &&);
    // XP2 declaration 0x2459f90
    // XP2 declaration 0x2459fc0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2459fe0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2459ff0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x245a000
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x245a010
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x245a190
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x245a270
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllUnitDeaths> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllUnitDeaths */
public:
    // XP2 declaration 0x245a820
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths> &&);
    // XP2 declaration 0x245a950
    // XP2 declaration 0x245a980
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x245a9a0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x245a9b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x245a9c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x245a9d0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x245ab50
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x245ac30
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllUnits> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllUnits */
public:
    // XP2 declaration 0x245b1b0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits> &&);
    // XP2 declaration 0x245b2e0
    // XP2 declaration 0x245b310
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x245b330
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x245b340
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x245b350
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x245b360
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x245b4e0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x245b5c0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllianceCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllianceCities */
public:
    // XP2 declaration 0x2561600
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities> &&);
    // XP2 declaration 0x2561730
    // XP2 declaration 0x2561760
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2561780
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2561790
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25617a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25617b0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2561930
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2561a10
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllianceCombats> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllianceCombats */
public:
    // XP2 declaration 0x2561ef0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats> &&);
    // XP2 declaration 0x2562020
    // XP2 declaration 0x2562050
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2562070
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2562080
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2562090
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25620a0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2562220
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2562300
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllianceDistricts> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllianceDistricts */
public:
    // XP2 declaration 0x2562960
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts> &&);
    // XP2 declaration 0x2562a90
    // XP2 declaration 0x2562ac0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2562ae0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2562af0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2562b00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2562b10
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2562c90
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2562d70
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AlliancePlayers> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AlliancePlayers */
public:
    // XP2 declaration 0x2563230
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers> &&);
    // XP2 declaration 0x2563360
    // XP2 declaration 0x2563390
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x25633b0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25633c0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25633d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25633e0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2563560
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2563640
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllianceTradeRoutes> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllianceTradeRoutes */
public:
    // XP2 declaration 0x2563b00
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes> &&);
    // XP2 declaration 0x2563c30
    // XP2 declaration 0x2563c60
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2563c80
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2563c90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2563ca0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2563cb0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2563e30
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2563f10
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllianceTrainedUnits> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllianceTrainedUnits */
public:
    // XP2 declaration 0x2564660
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits> &&);
    // XP2 declaration 0x2564790
    // XP2 declaration 0x25647c0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x25647e0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25647f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2564800
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2564810
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2564990
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2564a70
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::AllianceUnits> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::AllianceUnits */
public:
    // XP2 declaration 0x2565000
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits> &&);
    // XP2 declaration 0x2565130
    // XP2 declaration 0x2565160
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2565180
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2565190
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25651a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25651b0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2565330
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2565410
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::CityDistricts> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::CityDistricts */
public:
    // XP2 declaration 0x25658d0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts> &&);
    // XP2 declaration 0x2565a00
    // XP2 declaration 0x2565a30
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2565a50
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2565a60
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2565a70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2565a80
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2565c00
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2565ce0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::CityPlotYields> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::CityPlotYields */
public:
    // XP2 declaration 0x245bc80
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields> &&);
    // XP2 declaration 0x245bdb0
    // XP2 declaration 0x245bde0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x245be00
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x245be10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x245be20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x245be30
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x245bfb0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x245c090
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::CityTrainedUnits> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::CityTrainedUnits */
public:
    // XP2 declaration 0x25661a0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits> &&);
    // XP2 declaration 0x25662d0
    // XP2 declaration 0x2566300
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2566320
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2566330
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2566340
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2566350
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x25664d0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x25665b0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::CombatResults> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::CombatResults */
public:
    // XP2 declaration 0x245c540
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults> &&);
    // XP2 declaration 0x245c670
    // XP2 declaration 0x245c6a0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x245c6c0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x245c6d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x245c6e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x245c6f0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x245c870
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x245c950
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::EmergencyCapitalCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::EmergencyCapitalCities */
public:
    // XP2 declaration 0x2566a50
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities> &&);
    // XP2 declaration 0x2566b80
    // XP2 declaration 0x2566bb0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2566bd0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2566be0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2566bf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2566c00
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2566d80
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2566e60
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::EmergencyCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::EmergencyCities */
public:
    // XP2 declaration 0x2567340
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities> &&);
    // XP2 declaration 0x2567470
    // XP2 declaration 0x25674a0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x25674c0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x25674d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x25674e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x25674f0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2567670
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2567750
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::EmergencyCombats> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::EmergencyCombats */
public:
    // XP2 declaration 0x2567c10
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats> &&);
    // XP2 declaration 0x2567d40
    // XP2 declaration 0x2567d70
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2567d90
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2567da0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2567db0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2567dc0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2567f40
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2568020
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::EmergencyDistricts> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::EmergencyDistricts */
public:
    // XP2 declaration 0x25684e0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts> &&);
    // XP2 declaration 0x2568610
    // XP2 declaration 0x2568640
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2568660
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2568670
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2568680
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2568690
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2568810
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x25688f0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::EmergencyPlayers> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::EmergencyPlayers */
public:
    // XP2 declaration 0x2568db0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers> &&);
    // XP2 declaration 0x2568ee0
    // XP2 declaration 0x2568f10
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2568f30
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2568f40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2568f50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2568f60
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x25690e0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x25691c0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::EmergencyTradeRoutes */
public:
    // XP2 declaration 0x2569680
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes> &&);
    // XP2 declaration 0x25697b0
    // XP2 declaration 0x25697e0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2569800
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2569810
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2569820
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2569830
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x25699b0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2569a90
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::EmergencyUnits> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::EmergencyUnits */
public:
    // XP2 declaration 0x2569fd0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits> &&);
    // XP2 declaration 0x256a100
    // XP2 declaration 0x256a130
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256a150
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256a160
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256a170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256a180
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x256a300
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x256a3e0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::MajorOpposingPlayers> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::MajorOpposingPlayers */
public:
    // XP2 declaration 0x245ce10
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers> &&);
    // XP2 declaration 0x245cf40
    // XP2 declaration 0x245cf70
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x245cf90
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x245cfa0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x245cfb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x245cfc0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x245d140
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x245d220
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::MajorOpposingTeams> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::MajorOpposingTeams */
public:
    // XP2 declaration 0x245d720
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams> &&);
    // XP2 declaration 0x245d850
    // XP2 declaration 0x245d880
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x245d8a0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x245d8b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x245d8c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x245d8d0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x245da50
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x245db30
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::MajorPlayers> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::MajorPlayers */
public:
    // XP2 declaration 0x245ec40
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers> &&);
    // XP2 declaration 0x245ed70
    // XP2 declaration 0x245eda0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x245edc0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x245edd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x245ede0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x245edf0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x245ef70
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x245f050
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::MajorTeams> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::MajorTeams */
public:
    // XP2 declaration 0x245f540
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams> &&);
    // XP2 declaration 0x245f670
    // XP2 declaration 0x245f6a0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x245f6c0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x245f6d0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x245f6e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x245f6f0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x245f870
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x245f950
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::Owner> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::Owner */
public:
    // XP2 declaration 0x243de70
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner> &&);
    // XP2 declaration 0x243e140
    // XP2 declaration 0x243e170
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x243e190
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x243e1a0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x243e1b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x243e1c0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x243e400
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x243e4e0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::OwnerCity> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::OwnerCity */
public:
    // XP2 declaration 0x245fe40
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity> &&);
    // XP2 declaration 0x245ff70
    // XP2 declaration 0x245ffa0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x245ffc0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x245ffd0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x245ffe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x245fff0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2460170
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2460250
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::OwnerPlayer> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::OwnerPlayer */
public:
    // XP2 declaration 0x24606d0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer> &&);
    // XP2 declaration 0x2460800
    // XP2 declaration 0x2460830
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2460850
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2460860
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2460870
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2460880
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2460a00
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2460ae0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::OwnerUnit> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::OwnerUnit */
public:
    // XP2 declaration 0x2460f60
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit> &&);
    // XP2 declaration 0x2461090
    // XP2 declaration 0x24610c0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x24610e0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24610f0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2461100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2461110
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2461290
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2461370
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerAlliances> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerAlliances */
public:
    // XP2 declaration 0x256a8a0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances> &&);
    // XP2 declaration 0x256a9d0
    // XP2 declaration 0x256aa00
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256aa20
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256aa30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256aa40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256aa50
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x256abd0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x256acb0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerBuiltCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerBuiltCities */
public:
    // XP2 declaration 0x256b170
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities> &&);
    // XP2 declaration 0x256b2a0
    // XP2 declaration 0x256b2d0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256b2f0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256b300
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256b310
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256b320
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x256b4a0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x256b580
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerCapitalCity> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerCapitalCity */
public:
    // XP2 declaration 0x24617f0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity> &&);
    // XP2 declaration 0x2461920
    // XP2 declaration 0x2461950
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2461970
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2461980
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2461990
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x24619a0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2461b20
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2461c00
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerCapturedCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerCapturedCities */
public:
    // XP2 declaration 0x256bb10
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities> &&);
    // XP2 declaration 0x256bc40
    // XP2 declaration 0x256bc70
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256bc90
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256bca0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256bcb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256bcc0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x256be40
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x256bf20
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerCities */
public:
    // XP2 declaration 0x256c4f0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities> &&);
    // XP2 declaration 0x256c620
    // XP2 declaration 0x256c650
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256c670
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256c680
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256c690
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256c6a0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x256c820
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x256c900
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerCityStateUnits> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerCityStateUnits */
public:
    // XP2 declaration 0x256cdc0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits> &&);
    // XP2 declaration 0x256cef0
    // XP2 declaration 0x256cf20
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256cf40
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256cf50
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256cf60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256cf70
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x256d0f0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x256d1d0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerCombat> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerCombat */
public:
    // XP2 declaration 0x24620d0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat> &&);
    // XP2 declaration 0x2462200
    // XP2 declaration 0x2462230
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2462250
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2462260
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2462270
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2462280
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2462400
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x24624e0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerDistricts> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerDistricts */
public:
    // XP2 declaration 0x256d720
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts> &&);
    // XP2 declaration 0x256d850
    // XP2 declaration 0x256d880
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256d8a0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256d8b0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256d8c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256d8d0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x256da50
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x256db30
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerGovernors> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerGovernors */
public:
    // XP2 declaration 0x256dff0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors> &&);
    // XP2 declaration 0x256e120
    // XP2 declaration 0x256e150
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256e170
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256e180
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256e190
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256e1a0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x256e320
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x256e400
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerImprovements> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerImprovements */
public:
    // XP2 declaration 0x24629a0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements> &&);
    // XP2 declaration 0x2462ad0
    // XP2 declaration 0x2462b00
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2462b20
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2462b30
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2462b40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2462b50
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2462cd0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2462db0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerPlotYields> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerPlotYields */
public:
    // XP2 declaration 0x24638f0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields> &&);
    // XP2 declaration 0x2463a20
    // XP2 declaration 0x2463a50
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2463a70
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2463a80
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2463a90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2463aa0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2463c20
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2463d00
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerTrainedUnits> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerTrainedUnits */
public:
    // XP2 declaration 0x256eab0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits> &&);
    // XP2 declaration 0x256ebe0
    // XP2 declaration 0x256ec10
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256ec30
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256ec40
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256ec50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256ec60
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x256ede0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x256eec0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerUnitCombatResults */
public:
    // XP2 declaration 0x256f370
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults> &&);
    // XP2 declaration 0x256f4a0
    // XP2 declaration 0x256f4d0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256f4f0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256f500
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256f510
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256f520
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x256f6a0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x256f780
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::PlayerUnits> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::PlayerUnits */
public:
    // XP2 declaration 0x24641b0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits> &&);
    // XP2 declaration 0x24642e0
    // XP2 declaration 0x2464310
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2464330
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2464340
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2464350
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2464360
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x24644e0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x24645c0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::SinglePlotYields> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::SinglePlotYields */
public:
    // XP2 declaration 0x2464a80
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields> &&);
    // XP2 declaration 0x2464bb0
    // XP2 declaration 0x2464be0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2464c00
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2464c10
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2464c20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2464c30
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2464db0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2464e90
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::TeamCapitalCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::TeamCapitalCities */
public:
    // XP2 declaration 0x2465350
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities> &&);
    // XP2 declaration 0x2465480
    // XP2 declaration 0x24654b0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x24654d0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x24654e0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x24654f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2465500
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2465680
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2465760
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::TeamCapturedCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::TeamCapturedCities */
public:
    // XP2 declaration 0x2465c20
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities> &&);
    // XP2 declaration 0x2465d50
    // XP2 declaration 0x2465d80
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2465da0
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2465db0
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2465dc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2465dd0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2465f50
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2466030
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::TeamCities> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::TeamCities */
public:
    // XP2 declaration 0x256fd00
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities> &&);
    // XP2 declaration 0x256fe30
    // XP2 declaration 0x256fe60
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x256fe80
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x256fe90
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x256fea0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x256feb0
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2570030
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2570110
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::TeamDistricts> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::TeamDistricts */
public:
    // XP2 declaration 0x25705d0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts> &&);
    // XP2 declaration 0x2570700
    // XP2 declaration 0x2570730
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2570750
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2570760
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2570770
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2570780
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2570900
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x25709e0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::TeamPlayers> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::TeamPlayers */
public:
    // XP2 declaration 0x24665c0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers> &&);
    // XP2 declaration 0x24666f0
    // XP2 declaration 0x2466720
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2466740
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2466750
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2466760
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2466770
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x24668f0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x24669d0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::TeamUnits> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::TeamUnits */
public:
    // XP2 declaration 0x2466ec0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits> &&);
    // XP2 declaration 0x2466ff0
    // XP2 declaration 0x2467020
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2467040
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2467050
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2467060
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2467070
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x24671f0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x24672d0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::UnitCombat> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::UnitCombat */
public:
    // XP2 declaration 0x2467790
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat> &&);
    // XP2 declaration 0x24678c0
    // XP2 declaration 0x24678f0
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2467910
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2467920
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2467930
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2467940
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x2467ac0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x2467ba0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>
namespace GameEffects::Factories {
class CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity> : public GameEffects::IModifierCollectionFactory {
private:
    /* template argument CollectionType = GameEffects::Collections::UnitNearestOwnerCity */
public:
    // XP2 declaration 0x2570ea0
    CollectionFactory();
    // No separate body
    CollectionFactory(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity> &);
    // No separate body
    CollectionFactory(GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity> &&);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity> & operator=(const GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity> &);
    // No separate body
    GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity> & operator=(GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity> &&);
    // XP2 declaration 0x2570fd0
    // XP2 declaration 0x2571000
    virtual ~CollectionFactory();  // virtual slot 0
    // XP2 declaration 0x2571020
    virtual GameEffects::CollectionTypeId GetTypeId() const;  // virtual slot 2
    // XP2 declaration 0x2571030
    virtual const char * GetTypeName() const;  // virtual slot 3
    // XP2 declaration 0x2571040
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;  // virtual slot 4
    // XP2 declaration 0x2571050
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters & params);  // virtual slot 5
private:
    // XP2 declaration 0x25711d0
    GameEffects::ModifierCollectionReference GetExistingCollection(int ownerId) const;
    // XP2 declaration 0x25712b0
    void RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId);
    GameEffects::CollectionTypeId m_TypeId;  // offset 0x8
    std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > > m_Collections;  // offset 0x10
};
}
#endif // XP2 scaffold
