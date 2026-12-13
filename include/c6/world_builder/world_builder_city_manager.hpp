#pragma once

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::BaseCommand
namespace GameCore::WorldBuilder::City {
class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
public:
    // XP2 declaration 0x2d5a970
    virtual ~BaseCommand();  // virtual slot 0
    // XP2 declaration 0x2d58520
    BaseCommand();
    // XP2 declaration 0x2d58560
    BaseCommand(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2d585d0
    BaseCommand(GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2d58620
    bool IsValidID() const;
    // XP2 declaration 0x2d58680
    bool IsValidPlayer() const;
    // XP2 declaration 0x2d586b0
    GameCore::Player::Instance * GetPlayer();
    // XP2 declaration 0x2d58700
    GameCore::Player::Cities * GetPlayerCities();
    // XP2 declaration 0x2d58720
    GameCore::City::Instance * GetCity();
protected:
    GameCore::Player::CityID m_eID;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandCreate
namespace GameCore::WorldBuilder::City {
class CommandCreate : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d5a7b0
    // XP2 declaration 0x2d5a7e0
    virtual ~CommandCreate();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = 957288884, };
public:
    // XP2 declaration 0x2d5a800
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d58760
    CommandCreate(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2d587f0
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d588f0
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d58900
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d58800
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d58810
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::PlotCoord m_kLocation;  // offset 0x10
    String::BasicU8 m_szName;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandCreateBuilding
namespace GameCore::WorldBuilder::City {
class CommandCreateBuilding : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d5a8b0
    virtual ~CommandCreateBuilding();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = 1563216868, };
public:
    // XP2 declaration 0x2d5a8d0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d58cf0
    CommandCreateBuilding();
    // XP2 declaration 0x2d58d30
    bool Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d58d90
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d58eb0
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d58ec0
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d58da0
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d58db0
    virtual bool Redo();  // virtual slot 7
    // XP2 declaration 0x2d58de0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults);
protected:
    GameCore::BuildingTypes m_eBuilding;  // offset 0x10
    uint m_uiConstructionPercent;  // offset 0x14
    GameCore::PlotCoord m_kLocation;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandCreateDistrict
namespace GameCore::WorldBuilder::City {
class CommandCreateDistrict : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d5a910
    virtual ~CommandCreateDistrict();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -1920794953, };
public:
    // XP2 declaration 0x2d5a930
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d59150
    CommandCreateDistrict();
    // XP2 declaration 0x2d59190
    bool Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d591f0
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d59310
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d59320
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d59200
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d59210
    virtual bool Redo();  // virtual slot 7
    // XP2 declaration 0x2d59240
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults);
protected:
    GameCore::DistrictTypes m_eDistrict;  // offset 0x10
    uint m_uiConstructionPercent;  // offset 0x14
    GameCore::PlotCoord m_kLocation;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandRemove
namespace GameCore::WorldBuilder::City {
class CommandRemove : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d5a820
    // XP2 declaration 0x2d5a850
    virtual ~CommandRemove();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -564532097, };
public:
    // XP2 declaration 0x2d5a870
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d58920
    CommandRemove(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2d58a10
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d58a50
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d58a60
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d58a20
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d58a30
    virtual bool Redo();  // virtual slot 7
protected:
    GameCore::WorldBuilder::Command::InstanceList m_kCommandList;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandRemoveBuilding
namespace GameCore::WorldBuilder::City {
class CommandRemoveBuilding : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d5a8e0
    virtual ~CommandRemoveBuilding();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = 1063926713, };
public:
    // XP2 declaration 0x2d5a900
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d58ef0
    CommandRemoveBuilding();
    // XP2 declaration 0x2d58f30
    bool Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2d59020
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d59130
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d59140
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d59030
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d59040
    virtual bool Redo();  // virtual slot 7
    // XP2 declaration 0x2d59050
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
protected:
    GameCore::BuildingTypes m_eBuilding;  // offset 0x10
    uint m_uiPrevConstructionPercent;  // offset 0x14
    GameCore::PlotCoord m_kPrevLocation;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandRemoveDistrict
namespace GameCore::WorldBuilder::City {
class CommandRemoveDistrict : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d5a940
    virtual ~CommandRemoveDistrict();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -272363798, };
public:
    // XP2 declaration 0x2d5a960
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d59350
    CommandRemoveDistrict();
    // XP2 declaration 0x2d59390
    bool Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2d59470
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d59570
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d59580
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d59480
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d59490
    virtual bool Redo();  // virtual slot 7
    // XP2 declaration 0x2d594a0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
protected:
    GameCore::DistrictTypes m_eDistrict;  // offset 0x10
    uint m_uiPrevConstructionPercent;  // offset 0x14
    GameCore::PlotCoord m_kPrevLocation;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::CommandSetPlotOwner
namespace GameCore::WorldBuilder::City {
class CommandSetPlotOwner : public GameCore::WorldBuilder::City::BaseCommand {
public:
    // XP2 declaration 0x2d5a880
    virtual ~CommandSetPlotOwner();  // virtual slot 0
private:
    enum class CommandType : uint { COMMAND_TYPE = -783801186, };
public:
    // XP2 declaration 0x2d5a8a0
    virtual uint GetType() const;  // virtual slot 2
    // XP2 declaration 0x2d58af0
    CommandSetPlotOwner(GameCore::Player::CityID ePrevOwner, GameCore::Player::CityID eNewOwner, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d58b90
    virtual const char * GetName() const;  // virtual slot 3
    // XP2 declaration 0x2d58cd0
    virtual bool CanUndo() const;  // virtual slot 4
    // XP2 declaration 0x2d58ce0
    virtual bool Undo();  // virtual slot 5
    // XP2 declaration 0x2d58ba0
    virtual bool CanRedo() const;  // virtual slot 6
    // XP2 declaration 0x2d58bb0
    virtual bool Redo();  // virtual slot 7
    // XP2 declaration 0x2d58bc0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
protected:
    GameCore::Player::CityID m_ePrevOwner;  // offset 0x10
    GameCore::PlotCoord m_kLocation;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::City::Manager
namespace GameCore::WorldBuilder::City {
class Manager {
public:
    // XP2 declaration 0x2d59590
    Manager();
    // XP2 declaration 0x2d595e0
    ~Manager();
    // XP2 declaration 0x2d59660
    void Initialize();
    // XP2 declaration 0x2d59640
    void Uninitialize();
    // XP2 declaration 0x2d59870
    GameCore::Player::CityID Create(GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d599c0
    void Remove(const GameCore::Player::CityID & kCity);
    // XP2 declaration 0x2d59a70
    void RemoveAll(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d59ba0
    void SetCityValue(const GameCore::Player::CityID & kCity, uint uiType, const char * pszName, Data::TypedVariant && kValue);
    // XP2 declaration 0x2d59c20
    void SetCityValue(const GameCore::Player::CityID & kCity, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d59cd0
    const GameCore::WorldBuilder::ValueEntry & GetCityValue(const GameCore::Player::CityID & kCity, uint uiType);
    // XP2 declaration 0x2d59d10
    const GameCore::WorldBuilder::ValueEntry & GetCityValue(const GameCore::Player::CityID & kCity, uint uiType, const char * pszName);
    // XP2 declaration 0x2d59ed0
    void SetPlotOwner(const GameCore::PlotCoord & kLocation, const GameCore::Player::CityID & kCity);
    // XP2 declaration 0x2d5a010
    bool CreateBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results * pkResult);
    // XP2 declaration 0x2d5a130
    bool RemoveBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2d5a220
    bool RemoveAllBuildings(const GameCore::Player::CityID & kOwningCity);
    // XP2 declaration 0x2d5a230
    bool CreateDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation, GameCore::Requirements::Results * pkResult);
    // XP2 declaration 0x2d5a350
    bool RemoveDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2d5a440
    bool RemoveAllDistricts(const GameCore::Player::CityID & kOwningCity);
    // XP2 declaration 0x2d59d60
    void SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName, Data::TypedVariant && kValue);
    // XP2 declaration 0x2d59de0
    void SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d59e40
    const GameCore::WorldBuilder::ValueEntry & GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType);
    // XP2 declaration 0x2d59e80
    const GameCore::WorldBuilder::ValueEntry & GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName);
    // XP2 declaration 0x2d5cbe0
    const GameCore::WorldBuilder::ChangedObjects & GetChangedObjects() const;
    // No separate body
    GameCore::WorldBuilder::ChangedObjects & EditChangedObjects();
    // XP2 declaration 0x2d5a470
    static GameCore::WorldBuilder::City::Manager & GetInstance();
private:
    using ValueHandlerMap = std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler *, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<const unsigned int, GameCore::WorldBuilder::ValueChangeHandler *> > >;
    // XP2 declaration 0x2d59c80
    GameCore::WorldBuilder::ValueChangeHandler * FindValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType);
    // XP2 declaration 0x2d597f0
    void RegisterValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType, GameCore::WorldBuilder::ValueChangeHandler * pkHandler);
    // XP2 declaration 0x2d59750
    void ClearValueHandlers();
    // XP2 declaration 0x2d5a450
    GameCore::WorldBuilder::City::Manager::ValueHandlerMap * GetValueHandlerMap(GameCore::Player::ComponentID::Type eComponentType);
    // No separate body
    Manager(const GameCore::WorldBuilder::City::Manager &);
    // No separate body
    GameCore::WorldBuilder::City::Manager & operator=(const GameCore::WorldBuilder::City::Manager &);
    GameCore::WorldBuilder::City::Manager::ValueHandlerMap m_kCityValueHandlers;  // offset 0x0
    GameCore::WorldBuilder::City::Manager::ValueHandlerMap m_kDistrictValueHandlers;  // offset 0x48
    GameCore::WorldBuilder::ChangedObjects m_kChangedObjects;  // offset 0x90
};
}
#endif // XP2 scaffold
