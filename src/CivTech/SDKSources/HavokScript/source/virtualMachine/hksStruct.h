#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace hks {

typedef enum  { HKS_SLOT_NORMAL = 0, HKS_SLOT_META = 1, HKS_SLOT_BACKING = 2, HKS_SLOT_PADDING = 3, } StructSlotType;

} // namespace hks

struct HksObject;
namespace hks { class InternString; }
namespace hks { class StructProto; }
struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"

#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

namespace hks {

class StructSlot {
protected:
    hks::InternString * m_name;
    hksUshort16 m_protoIndex;
    hksByte m_type;
    hks::StructSlotType m_specialSlot;
    hksByte m_slotIndex;
    hksByte m_slotPosIndex;
public:
    hksSize getSlotOffset() const;
    hksSize getSlotTypeOffset() const;
    hksUshort16 getProtoIndex() const;
    void setProtoIndex(hksUshort16);
    const hks::StructProto * getProto(lua_State *) const;
    hksUint32 getSlotIndex() const;
    hksUint32 getSlotPosIndex() const;
    hksBool isSpecial() const;
    hks::StructSlotType getSlotType() const;
    HksObjectType getType() const;
    hks::InternString * getName() const;
    const char * getUserFriendlyName() const;
    hksBool checkAssignmentType(const HksObject *) const;
    StructSlot();
protected:
    StructSlot(hks::InternString *, hksUshort16, HksObjectType, hksUint32);
};

} // namespace hks

namespace hks { class BytecodeReader; }
namespace hks { class BytecodeWriter; }
namespace hks { struct HashTable; }
namespace hks { class InternString; }
struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Metamethod.h"

namespace hks {

class StructProto {
protected:
    hksSize m_slotsSize;
    hksBool m_hasMeta;
    hksBool m_hasBacking;
    hksBool m_isForward;
    hksUshort16 m_protoIndex;
    hks::InternString * m_name;
    hks::StructSlot m_slots[1];
public:
    StructProto();
    StructProto(lua_State *, hks::InternString *);
    hksBool canAddSlot() const;
    hksBool checkNewSlotName(hks::InternString *) const;
    hksSize getInstanceAllocSize() const;
    hksSize getProtoAllocSize() const;
    const hks::StructSlot * findSlot(hks::InternString *) const;
    const hks::StructSlot * findSlot(lua_State *, hks::Metamethod) const;
    void addSlot(hks::InternString *);
    void addSlot(hks::InternString *, HksObjectType);
    void addSlot(hks::InternString *, const hks::StructProto *);
    hks::InternString * getName() const;
    hksUshort16 getIndex() const;
    void setIndex(hksUshort16);
    hksBool hasBacking() const;
    hksBool hasMeta() const;
    const hks::StructSlot * getMetaSlot() const;
    hksSize getSlotsSize() const;
    hksSize getUserSlotsCount() const;
    const hks::StructSlot * getSlot(hksUint32) const;
    hks::StructSlot * getSlotMaleable(hksUint32);
    void enableBacking();
    void enableMeta(const hks::StructProto *);
    void enableMeta(HksObjectType);
    hksBool isEqual(const hks::StructProto *) const;
    static hksBool isEqualForLoading(lua_State *, int, const hks::StructProto *, const hks::StructProto *);
    static hks::InternString * getLoadedSlotName(lua_State *, int, const hks::StructSlot *);
    static void dumpPrototypes(lua_State *, hks::HashTable *, hks::BytecodeWriter *, hksBool);
    static hksBool undumpPrototypes(lua_State *, int, hks::BytecodeReader *);
protected:
    static void dumpPrototype(lua_State *, hks::HashTable *, hks::BytecodeWriter *, const hks::StructProto *);
    hksByte addSlotImpl(hks::InternString *, HksObjectType, hksUshort16);
    void addMeta(lua_State *, HksObjectType, const hks::StructProto *);
    void addBacking(lua_State *);
};

} // namespace hks

struct HksObject;
namespace hks { struct HashTable; }
namespace hks { class InternString; }
namespace hks { struct Metatable; }
namespace hks { class StructProto; }
namespace hks { class StructSlot; }
struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Memory/MemoryChunk.h"

namespace hks {

class StructInst : public hks::ChunkHeader {
protected:
    HksValue m_slotStorage[2];
public:
    StructInst(const hks::StructProto *);
    const hks::StructProto * getProto() const;
private:
    hksUbyte * getStart() const;
public:
    hks::HashTable * ensureBackTableForArrayInsert(lua_State *, hksUint32, hksUint32, hksInt32);
    hks::HashTable * ensureBackTableForStringInsert(lua_State *, hksUint32, hksUint32, hks::InternString *);
    hks::HashTable * ensureBackTableForInsert(lua_State *, hksUint32, hksUint32, const HksObject *);
    hks::HashTable * ensureBackTableForNumberInsert(lua_State *, hksUint32, hksUint32, const HksNumber);
    HksObjectType getValueType(const hks::StructSlot *) const;
    void setValueTypePosOffset(const hksUint32, HksObjectType);
    HksObjectType getValueTypePosOffset(const hksUint32) const;
    HksValue getValue(const hks::StructSlot *) const;
private:
    void setValueType(const hks::StructSlot *, HksObjectType);
    void setValue(const hks::StructSlot *, HksValue);
    void setValuePosOffset(const hksUint32, HksValue);
public:
    void setHksObject(lua_State *, const hks::StructSlot *, const HksObject *);
    HksValue getValuePosOffset(const hksUint32) const;
    HksRegister getPosOffset(const hksUint32) const;
    HksRegister getAsRegister(const hks::StructSlot *) const;
    hks::HashTable * getBackTable() const;
    void setBackTable(hks::HashTable *);
    hks::Metatable * getMetatable() const;
    void setMetaSlot(lua_State *, const HksObject *);
    HksRegister getValue(const HksObject *) const;
    HksRegister getByString(const HksRegister) const;
    void insert(lua_State *, const HksObject *, const HksObject *);
    void arrayInsert(lua_State *, hksInt32, const HksObject *);
    hksUint32 getArraySize() const;
    HksRegister getArrayValue(hksInt32) const;
    HksRegister getNext(HksObject *) const;
    void struct_next_implementation(HksObject &, HksObject &, HksObject &) const;
    HksRegister getByNumber(HksNumber) const;
    void insertNumber(lua_State *, const HksNumber, const HksObject *);
    void insertString(lua_State *, hks::InternString *, const HksObject *);
};

} // namespace hks
