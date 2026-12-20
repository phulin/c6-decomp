#pragma once

struct lua_State;

namespace Lua {

// Registry handles must be destroyed before closing their borrowed Lua state.
class Value {
public:
    Value();
    Value(lua_State*, int);
    Value(const Value&);
    ~Value();
    template<class T> T GetAs() const;
    operator int() const;
    const Value& operator=(const Value&);

private:
    friend class Table;
    void Set(lua_State*, int);
    void Unref();
    bool Valid() const;
    bool Push() const;
    bool operator==(const Value&) const;
    lua_State* m_pkLuaState;  // 0x0
    int m_iRef;  // 0x8
};

template<> int Value::GetAs<int>() const;

class Table {
public:
    Table();
    Table(lua_State*, int);
    Table(const Table&);
    ~Table();
    const Table& operator=(const Table&);

    class iterator {
    public:
        struct Pos {
            Value first, second;
            ~Pos();
        };
        iterator();
        iterator(const iterator&);
        const iterator& operator=(const iterator&);
        ~iterator();
        bool operator==(const iterator&) const;
        bool operator!=(const iterator&) const;
        const Pos* operator->() const;
        const iterator& operator++();

    private:
        friend class Table;
        void Advance();
        const Table* m_pkTable;
        Pos m_kPos;
    };

    iterator begin() const;
    iterator end() const;

    class Field {
    public:
        Field(const Field&);
        const Field& operator=(const Field&);

    private:
        Table& m_kTable;  // 0x0
        Value m_kKey;  // 0x8
    };

private:
    bool Push() const;
    Value m_kLuaVal;  // 0x0
};

} // namespace Lua
