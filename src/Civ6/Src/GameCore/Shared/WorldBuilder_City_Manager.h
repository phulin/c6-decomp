#pragma once

#include <functional>
#include <memory>
#include <utility>

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Cities; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"

namespace GameCore::WorldBuilder::City {

class BaseCommand : public GameCore::WorldBuilder::Command::Instance {
protected:
    GameCore::Player::CityID m_eID;
public:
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
};

} // namespace GameCore::WorldBuilder::City

namespace GameCore::City { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::WorldBuilder::City {

class CommandCreate : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 957288884, };
protected:
    GameCore::PlotCoord m_kLocation;
    ::String::BasicU8 m_szName;
public:
    // XP2 declaration 0x2d5a800
    virtual uint GetType() const;
    // XP2 declaration 0x2d58760
    CommandCreate(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2d587f0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d588f0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58900
    virtual bool Undo();
    // XP2 declaration 0x2d58800
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58810
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::City

namespace GameCore::City { class Instance; }

namespace GameCore::WorldBuilder::City {

class CommandRemove : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-564532097), };
protected:
    GameCore::WorldBuilder::Command::InstanceList m_kCommandList;
public:
    // XP2 declaration 0x2d5a870
    virtual uint GetType() const;
    // XP2 declaration 0x2d58920
    CommandRemove(GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2d58a10
    virtual const char * GetName() const;
    // XP2 declaration 0x2d58a50
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58a60
    virtual bool Undo();
    // XP2 declaration 0x2d58a20
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58a30
    virtual bool Redo();
};

} // namespace GameCore::WorldBuilder::City

namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::WorldBuilder::City {

class CommandSetPlotOwner : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-783801186), };
protected:
    GameCore::Player::CityID m_ePrevOwner;
    GameCore::PlotCoord m_kLocation;
public:
    // XP2 declaration 0x2d5a8a0
    virtual uint GetType() const;
    // XP2 declaration 0x2d58af0
    CommandSetPlotOwner(GameCore::Player::CityID ePrevOwner, GameCore::Player::CityID eNewOwner, GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d58b90
    virtual const char * GetName() const;
    // XP2 declaration 0x2d58cd0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58ce0
    virtual bool Undo();
    // XP2 declaration 0x2d58ba0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58bb0
    virtual bool Redo();
    // XP2 declaration 0x2d58bc0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
};

} // namespace GameCore::WorldBuilder::City

namespace GameCore::Player { class CityID; }
namespace GameCore::Requirements { struct Results; }

namespace GameCore::WorldBuilder::City {

class CommandCreateBuilding : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 1563216868, };
protected:
    GameCore::BuildingTypes m_eBuilding;
    uint m_uiConstructionPercent;
    GameCore::PlotCoord m_kLocation;
public:
    // XP2 declaration 0x2d5a8d0
    virtual uint GetType() const;
    // XP2 declaration 0x2d58cf0
    CommandCreateBuilding();
    // XP2 declaration 0x2d58d30
    bool Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d58d90
    virtual const char * GetName() const;
    // XP2 declaration 0x2d58eb0
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d58ec0
    virtual bool Undo();
    // XP2 declaration 0x2d58da0
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d58db0
    virtual bool Redo();
    // XP2 declaration 0x2d58de0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults);
};

} // namespace GameCore::WorldBuilder::City

namespace GameCore::Player { class CityID; }

namespace GameCore::WorldBuilder::City {

class CommandRemoveBuilding : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = 1063926713, };
protected:
    GameCore::BuildingTypes m_eBuilding;
    uint m_uiPrevConstructionPercent;
    GameCore::PlotCoord m_kPrevLocation;
public:
    // XP2 declaration 0x2d5a900
    virtual uint GetType() const;
    // XP2 declaration 0x2d58ef0
    CommandRemoveBuilding();
    // XP2 declaration 0x2d58f30
    bool Initialize(GameCore::Player::CityID kCity, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2d59020
    virtual const char * GetName() const;
    // XP2 declaration 0x2d59130
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d59140
    virtual bool Undo();
    // XP2 declaration 0x2d59030
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d59040
    virtual bool Redo();
    // XP2 declaration 0x2d59050
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
};

} // namespace GameCore::WorldBuilder::City

namespace GameCore::Player { class CityID; }
namespace GameCore::Requirements { struct Results; }

namespace GameCore::WorldBuilder::City {

class CommandCreateDistrict : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-1920794953), };
protected:
    GameCore::DistrictTypes m_eDistrict;
    uint m_uiConstructionPercent;
    GameCore::PlotCoord m_kLocation;
public:
    // XP2 declaration 0x2d5a930
    virtual uint GetType() const;
    // XP2 declaration 0x2d59150
    CommandCreateDistrict();
    // XP2 declaration 0x2d59190
    bool Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict, uint uiConstructionPercent, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d591f0
    virtual const char * GetName() const;
    // XP2 declaration 0x2d59310
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d59320
    virtual bool Undo();
    // XP2 declaration 0x2d59200
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d59210
    virtual bool Redo();
    // XP2 declaration 0x2d59240
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults);
};

} // namespace GameCore::WorldBuilder::City

namespace GameCore::Player { class CityID; }

namespace GameCore::WorldBuilder::City {

class CommandRemoveDistrict : public GameCore::WorldBuilder::City::BaseCommand {
    enum class CommandType : uint { COMMAND_TYPE = static_cast<uint>(-272363798), };
protected:
    GameCore::DistrictTypes m_eDistrict;
    uint m_uiPrevConstructionPercent;
    GameCore::PlotCoord m_kPrevLocation;
public:
    // XP2 declaration 0x2d5a960
    virtual uint GetType() const;
    // XP2 declaration 0x2d59350
    CommandRemoveDistrict();
    // XP2 declaration 0x2d59390
    bool Initialize(GameCore::Player::CityID kCity, GameCore::DistrictTypes eDistrict);
    // XP2 declaration 0x2d59470
    virtual const char * GetName() const;
    // XP2 declaration 0x2d59570
    virtual bool CanUndo() const;
    // XP2 declaration 0x2d59580
    virtual bool Undo();
    // XP2 declaration 0x2d59480
    virtual bool CanRedo() const;
    // XP2 declaration 0x2d59490
    virtual bool Redo();
    // XP2 declaration 0x2d594a0
    bool Apply(GameCore::WorldBuilder::Command::ApplyTypes eType);
};

} // namespace GameCore::WorldBuilder::City

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

namespace Data { class TypedVariant; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class DistrictID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Requirements { struct Results; }
namespace GameCore::WorldBuilder { class ValueChangeHandler; }
namespace GameCore::WorldBuilder { class ValueEntry; }

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

namespace GameCore::WorldBuilder::City {

class Manager {
    using ValueHandlerMap = std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler *, std::MSVC2012::hash<unsigned int>, std::equal_to<unsigned int>, std::allocator<std::pair<const unsigned int, GameCore::WorldBuilder::ValueChangeHandler *> > >;
    GameCore::WorldBuilder::City::Manager::ValueHandlerMap m_kCityValueHandlers;
    GameCore::WorldBuilder::City::Manager::ValueHandlerMap m_kDistrictValueHandlers;
    GameCore::WorldBuilder::ChangedObjects m_kChangedObjects;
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
    void SetCityValue(const GameCore::Player::CityID & kCity, uint uiType, const char * pszName, ::Data::TypedVariant && kValue);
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
    void SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName, ::Data::TypedVariant && kValue);
    // XP2 declaration 0x2d59de0
    void SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue);
    // XP2 declaration 0x2d59e40
    const GameCore::WorldBuilder::ValueEntry & GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType);
    // XP2 declaration 0x2d59e80
    const GameCore::WorldBuilder::ValueEntry & GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName);
    // XP2 declaration 0x2d5cbe0
    const GameCore::WorldBuilder::ChangedObjects & GetChangedObjects() const;
    GameCore::WorldBuilder::ChangedObjects & EditChangedObjects();
    // XP2 declaration 0x2d5a470
    static GameCore::WorldBuilder::City::Manager & GetInstance();
private:
    // XP2 declaration 0x2d59c80
    GameCore::WorldBuilder::ValueChangeHandler * FindValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType);
    // XP2 declaration 0x2d597f0
    void RegisterValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType, GameCore::WorldBuilder::ValueChangeHandler * pkHandler);
    // XP2 declaration 0x2d59750
    void ClearValueHandlers();
    // XP2 declaration 0x2d5a450
    GameCore::WorldBuilder::City::Manager::ValueHandlerMap * GetValueHandlerMap(GameCore::Player::ComponentID::Type eComponentType);
    Manager(const GameCore::WorldBuilder::City::Manager &);
    GameCore::WorldBuilder::City::Manager & operator=(const GameCore::WorldBuilder::City::Manager &);
};

inline uint CommandCreate::GetType() const {
    return 0x390f11b4;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandRemove::GetType() const {
    return 0xde59ec7f;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandSetPlotOwner::GetType() const {
    return 0xd148249e;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandCreateBuilding::GetType() const {
    return 0x5d2ccbe4;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandRemoveBuilding::GetType() const {
    return 0x3f6a3bb9;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandCreateDistrict::GetType() const {
    return 0x8d82feb7;
}
}

namespace GameCore::WorldBuilder::City {
inline uint CommandRemoveDistrict::GetType() const {
    return 0xefc40eea;
}
}
