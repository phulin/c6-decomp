#pragma once

#if 0 // XP2 scaffold
// GameCore::Rules::Buildings::Instance
namespace GameCore::Rules::Buildings {
class Instance : public GameCore::Rules::Buildings::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bd4020
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bd3f80
    Instance();
    // XP2 declaration 0x2bd3f50
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bd3f70
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bd4040
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bd3fd0  stock other-body
    virtual void Initialize();  // virtual slot 5
    // XP2 declaration 0x2bd3fe0
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bd3ff0
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bd3fb0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bd3fc0
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
protected:
    uint m_uiLastReadVersion;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Buildings::Shared::Instance
namespace GameCore::Rules::Buildings::Shared {
class Instance {
public:
    // XP2 declaration 0x26ac030
    Instance();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2bd3f40
// DWARF Rules_Buildings.cpp:30; GameCore::Rules::Buildings::Get()
GameCore::Rules::Buildings::Instance & GameCore::Rules::Buildings::Get();
#endif // XP2 scaffold: outside stock declarations
