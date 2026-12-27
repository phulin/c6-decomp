#pragma once

#include "Libraries.hpp"

namespace hks { class BytecodeReader; }
namespace hks { class BytecodeWriter; }
namespace hks { struct HashTable; }
namespace hks { class InternString; }
struct lua_State;

#include "HksObjectType.hpp"
#include "hks/Metamethod.hpp"
#include "hks/StructSlot.hpp"
#include "hksBool.hpp"
#include "hksByte.hpp"
#include "hksSize.hpp"
#include "hksUint32.hpp"
#include "hksUshort16.hpp"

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
