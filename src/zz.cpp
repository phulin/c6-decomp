struct lua_State{int x;}; int lb(lua_State*,int); int li(lua_State*,int); double ln(lua_State*,int);
enum TT:int{}; enum BS:int{};
struct K{ void St(TT,bool); void Tb(TT,BS); static K*Get(lua_State*,int,bool=true);};
#define F __forceinline
template<class T> struct V1{ static T get(lua_State*L,int i){return (T)li(L,i);} };
template<> struct V1<bool>{ static bool get(lua_State*L,int i){return lb(L,i)!=0;} };
template<class T> struct V2{ T v; V2(lua_State*L,int i):v((T)li(L,i)){} operator T()const{return v;} };
template<> struct V2<bool>{ int v; V2(lua_State*L,int i):v(lb(L,i)){} operator bool()const{return v!=0;} };
template<class T> struct V3{ static int get(lua_State*L,int i){return li(L,i);} };
template<> struct V3<bool>{ static int get(lua_State*L,int i){return lb(L,i);} };
template<class T> inline T c3(int v){return (T)v;} template<> inline bool c3<bool>(int v){return v!=0;}
template<class T> F T tv(lua_State*L,int i){return (T)li(L,i);} template<> F bool tv<bool>(lua_State*L,int i){return lb(L,i)!=0;}
template<class T> inline void t5(lua_State*L,int i,T&o){o=(T)li(L,i);} inline void t5(lua_State*L,int i,bool&o){o=lb(L,i)!=0;}
#define M(N,...) template<class A,class B> F int b##N(lua_State*L,void(K::*f)(A,B)){ const int s=2; K*o=K::Get(L,1); (o->*f)(__VA_ARGS__); return 0;} \
 extern "C" int st##N(lua_State*L){return b##N(L,&K::St);} extern "C" int tb##N(lua_State*L){return b##N(L,&K::Tb);}
M(1,V1<A>::get(L,s),V1<B>::get(L,s+1))
M(2,V2<A>(L,s),V2<B>(L,s+1))
M(3,c3<A>(V3<A>::get(L,s)),c3<B>(V3<B>::get(L,s+1)))
M(4,tv<A>(L,s),tv<B>(L,s+1))
extern "C" int st5(lua_State*L){K*o=K::Get(L,1);o->St((TT)li(L,2),lb(L,3)!=0);return 0;}
extern "C" int tb5(lua_State*L){K*o=K::Get(L,1);o->Tb((TT)li(L,2),(BS)li(L,3));return 0;}
extern "C" int st6(lua_State*L){K::Get(L,1)->St((TT)li(L,2),lb(L,3)!=0);return 0;}
extern "C" int tb6(lua_State*L){K::Get(L,1)->Tb((TT)li(L,2),(BS)li(L,3));return 0;}
