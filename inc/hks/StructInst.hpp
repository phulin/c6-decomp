#pragma once

#include "Libraries.hpp"

struct HksObject;
namespace hks { struct HashTable; }
namespace hks { class InternString; }
namespace hks { struct Metatable; }
namespace hks { class StructProto; }
namespace hks { class StructSlot; }
struct lua_State;

#include "HksNumber.hpp"
#include "HksObjectType.hpp"
#include "HksRegister.hpp"
#include "HksValue.hpp"
#include "hks/ChunkHeader.hpp"
#include "hksInt32.hpp"
#include "hksUbyte.hpp"
#include "hksUint32.hpp"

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
