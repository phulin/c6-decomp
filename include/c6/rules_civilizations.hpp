#pragma once

#if 0 // XP2 scaffold
// GameCore::Rules::Civilizations::Instance
namespace GameCore::Rules::Civilizations {
class Instance : public GameCore::Rules::Civilizations::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bd87f0
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bd8750
    Instance();
    // XP2 declaration 0x2bd8720
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bd8740
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bd8810
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bd87a0  stock other-body
    virtual void Initialize();  // virtual slot 5
    // XP2 declaration 0x2bd87b0
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bd87c0
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bd8780
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bd8790
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
protected:
    uint m_uiLastReadVersion;  // offset 0x8
};
}
#endif // XP2 scaffold
