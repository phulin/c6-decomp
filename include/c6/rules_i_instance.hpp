#pragma once

#if 0 // XP2 scaffold
// GameCore::Rules::IInstance
namespace GameCore::Rules {
class IInstance : public GameCore::Interfaces::ICore {
public:
    // XP2 declaration 0x2bd3ce0
    IInstance();
    // XP2 declaration 0x2bd3df0
    virtual ~IInstance();  // virtual slot 0
    // No separate body
    virtual uint GetID() const = 0;  // virtual slot 4
    // No separate body
    virtual void Initialize() = 0;  // virtual slot 5
    // XP2 declaration 0x2bd3e00
    virtual void InitializePostLoad();  // virtual slot 6
    // No separate body
    virtual void Uninitialize() = 0;  // virtual slot 7
    // No separate body
    virtual void Read(Serialization::IStream &) = 0;  // virtual slot 8
    // No separate body
    virtual void Write(Serialization::OStream &) = 0;  // virtual slot 9
};
}
#endif // XP2 scaffold
