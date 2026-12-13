#pragma once

#if 0 // XP2 scaffold
// GameCore::Rules::Era::Instance
namespace GameCore::Rules::Era {
class Instance : public GameCore::Rules::Era::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2be61c0
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2be6120
    Instance();
    // XP2 declaration 0x2be60f0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2be6110
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2be61e0
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2be6170  stock other-body
    virtual void Initialize();  // virtual slot 5
    // XP2 declaration 0x2be6180
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2be6190
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2be6150
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2be6160
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
protected:
    uint m_uiLastReadVersion;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Era::Shared::Instance
namespace GameCore::Rules::Era::Shared {
class Instance {
public:
    // XP2 declaration 0x26adc10
    Instance();
    // XP2 declaration 0x26adfb0  stock game-access
    GameCore::EraTypes GetEraOfPrereqs(GameCore::DistrictTypes district);
    // XP2 declaration 0x26ae150
    GameCore::EraTypes GetEraOfPrereqs(GameCore::PolicyTypes policy);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2be60e0
// DWARF Rules_Era.cpp:30; GameCore::Rules::Era::Get()
GameCore::Rules::Era::Instance & GameCore::Rules::Era::Get();
#endif // XP2 scaffold: outside stock declarations
