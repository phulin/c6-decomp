#pragma once

struct lua_State;

namespace Lua {

// Native Lua registry handles used by the pending cache and script bindings.
// The simulator does not provide the VM operations that manage references.
class Value {
public:
    Value();
    Value(const Value&);
    ~Value();
    const Value& operator=(const Value&);

private:
    lua_State* m_pkLuaState;  // 0x0
    int m_iRef;  // 0x8
};

class Table {
public:
    Table();
    Table(const Table&);
    ~Table();
    const Table& operator=(const Table&);

    class Field {
    public:
        Field(const Field&);
        const Field& operator=(const Field&);

    private:
        Table& m_kTable;  // 0x0
        Value m_kKey;  // 0x8
    };

private:
    Value m_kLuaVal;  // 0x0
};

} // namespace Lua
