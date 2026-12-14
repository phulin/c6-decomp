"""Offline XP2 scope triage. Run from a checkout containing the full graph."""
from collections import Counter, defaultdict, deque
from pathlib import Path
import argparse
import csv
import hashlib
import json
import re
import sqlite3
import sys

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--ledger', type=Path, default=Path('target/graph/classification.tsv'))
parser.add_argument('--output', type=Path, default=Path('target/graph/pending_scope.tsv'))
parser.add_argument('--research', type=Path, default=Path('../c6-re'))
args = parser.parse_args()
sys.path.insert(0, str(Path('tools').resolve()))
from effect_coverage import catalog as rule_graph, reachable, rule_names, xml_rules
from graph import IMAGE, MODULE
from library_symbols import callable_name, library_owner
from lua_scope import script_calls
from npc_scope import ALIASES

def rows(path):
    with path.open(newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')

def table(name):
    return rows(Path('target/graph') / (name + '.tsv'))

def inventory(name):
    return rows(Path('target/inventory') / (name + '.tsv'))

def index(source):
    result = {}
    for r in source:
        assert r['rva'] not in result, r['rva']
        result[r['rva']] = r
    return result

def witness(r):
    return r['source'] + '@' + r['site']

def put(a, key, value):
    if a in pending and value:
        evidence[a].setdefault(key, str(value))

def names(symbol):
    return callable_name(symbol).split('(')[0]

with IMAGE.open('rb') as f:
    assert hashlib.file_digest(f, 'sha256').hexdigest() == MODULE
    f.seek(0x2f3511d)
    assert f.read(17) == b'Free Cities Raid\0'
ledger = index(rows(args.ledger))
pending = {a:r for a,r in ledger.items() if r['status']=='pending'}
scope = index(table('scope'))
assert len(scope)==178442 and scope.keys()==ledger.keys()
evidence = defaultdict(dict)
sym = {a:r['symbol'] for a,r in scope.items()}
aliases = defaultdict(list)
by_signature = defaultdict(set)
for r in table('symbols'):
    a,s = r['rva'],r['symbol']
    if a in pending:
        aliases[a].append(s)
    if '::$_' not in s and '::{lambda' not in s:
        by_signature[s].add(a)
parents = {}
for a,ss in aliases.items():
    assert ' | '.join(ss) == pending[a]['symbol']
    parent = re.split(r'::(?:\$_|\{lambda)',ss[0])[0]
    if parent != ss[0] and len(by_signature[parent])==1:
        parents[a] = next(iter(by_signature[parent]))
        put(a,'parent',parents[a])
    if any(library_owner(s) for s in ss):
        put(a,'library',' '.join(sorted(set(map(library_owner,ss)))))
stock = {a for a,r in scope.items() if r['reach'] not in ('outside','record-only')}
for a in pending:
    r = scope[a]
    put(a,'stock_edge',r['parent']+'@'+r['site'] if r['parent'] else '')
    put(a,'closure', 'matched' if a in parents else 'unmatched' if re.search(r'::(?:\$_|\{lambda)',sym[a]) else '')
for r in table('runtime_samples'):
    put(r['rva'],'samples',r['samples'])
for name in ('accepted-inline-stack-perf-100r','current-stack-perf-record-95r-seed1'):
    for r in inventory('samples-'+name):
        put(r['rva'],'stack',name+'#'+r['sample_index']+' '+r['xp2_path'])
for r in table('runtime_dispatch'):
    put(r['target'],'dispatch',r['run']+' '+r['site']+' '+r['address_point']+'+'+r['slot']+' hits='+r['hits'])
for file,actor in [('turn-npc',62),('turn-npc63',63)]:
    saved = json.loads((args.research/f'artifacts/linux-campus-turn/natural-1/{file}.json').read_text())
    assert saved['gamecore_sha256']==MODULE and saved['owner']==actor
    for key in ('priorities','off_turn'):
        for listener in saved[key]:
            put(listener['member'] or listener['invoke'],'saved_'+str(actor),key+' '+listener['kind'])
for r in table('npc_roots'):
    if r['scenario']!='combined':
        put(r['rva'],r['scenario'].replace('-','_')+'_root',r['evidence'])
for r in table('npc_policy'):
    if r['scenario']!='combined':
        put(r['rva'],r['scenario'].replace('-','_'),r['tier']+' '+r['path'])
for r in table('sampling_expansion'):
    put(r['rva'],'expansion',r['confidence']+' '+r['evidence']+' '+r['path'])
for r in rows(Path('docs/sampling.tsv')):
    if '1' in (r['candidate'],r['skip']):
        put(r['rva'],'review',r['finding'])
for r in rows(Path('docs/runtime_triggers.tsv')):
    put(r['rva'],'trigger',r['trigger'])
for r in table('unvisited'):
    put(r['rva'],'unvisited',r['category'])

# Keep distinct real edges and candidate slot resolutions. No descent through
# an untyped displacement, an overridden class or a cache-only receiver.
callers = Counter()
direct = defaultdict(list)
for r in table('direct'):
    src,dst = r['source'],r['target']
    if not dst:
        continue
    if dst in pending:
        callers[dst] += 1
        put(dst,'caller',witness(r))
        if src in stock:
            put(dst,'stock_caller',witness(r))
        if src in ('0x294cbd0','0x294e870','0x2d76d20'):
            put(dst,'npc_edge' if src!='0x2d76d20' else 'setup_edge',witness(r))
        if names(sym[dst]).startswith('GameCore::AI::'):
            pc = int(r['site'],16)
            if src in ('0x2b30cd0','0x20f9a10') or (src=='0x20f6b10' and
                (0x20f6b3a <= pc <= 0x20f6bf3 or 0x20f6c22 <= pc <= 0x20f72a9 or
                 0x20f769d <= pc <= 0x20f7b1e) and 'Initialize' in names(sym[dst])):
                put(dst,'ai_setup',witness(r))
    direct[src].append((dst,r['site']))
for r in table('indirect'):
    if r['candidate_targets']=='0':
        put(r['source'],'open_indirect',r['site'])
for kind in ('members','callbacks','references'):
    for r in table(kind):
        if kind=='references' and r['role']!='function':
            continue
        put(r['target'],kind,witness(r))
        if r['source'] in stock:
            put(r['target'],'stock_reference',kind+' '+witness(r))
        if kind=='references' and r['source']=='0x2d76d20':
            put(r['target'],'factory',witness(r))
for r in table('pointers'):
    put(r['target'],'pointer',r['storage'])
for r in table('slots'):
    put(r['target'],'slot',r['owner']+' '+r['address_point']+'+'+r['slot'])
for r in table('virtual'):
    a,k = r['target'],r['selection']
    if a not in pending:
        continue
    v = k+' '+witness(r)+' '+r['class']+' '+r['address_point']+'+'+r['slot']
    if k in ('inactive','unregistered','unconfigured','base-or-cache'):
        put(a,'suppressed',v)
    elif k=='compatible':
        put(a,'compatible',v)
    else:
        put(a,'selected',v)
for r in inventory('dispatch'):
    put(r['target'],'checked',r['class']+' '+r['site']+' '+r['vtable']+'+'+r['slot']+' '+r['operation_id'])
for provider in json.loads((args.research/'evidence/linux/native-arena-cache-whitelist/providers.json').read_text()):
    for r in provider['bindings']:
        for direction in ('send','receive'):
            put(r[direction+'_static_rva'],'cache_callback',direction+' '+provider['provider']+' '+r['event']+'@'+r['call_rva'])

# Current Game v22 only. A path through a stream still needs a version check.
def stream(a):
    return ('Serialization::' in sym[a] and
            (callable_name(sym[a]).startswith('Serialization::') or
             re.search(r'::(?:Read|Write|save|load)\w*\(Serialization::',sym[a])))
def archive_walk(root, wrong_direction):
    paths = {}
    queue = deque([(root,root)])
    while queue:
        a,path = queue.popleft()
        if a in paths:
            continue
        paths[a] = path
        put(a,'stream',path)
        for b,site in direct[a]:
            if b not in paths and stream(b) and wrong_direction not in sym[b]:
                queue.append((b,path+' '+b))
    return paths

writers = archive_walk('0x2d7a7c0','Serialization::IStream')
readers = archive_walk('0x2d7aaa0','Serialization::OStream')

# The literal hashed at 0x294cc19 is materialized at 0x294cc12.
db = args.research/'artifacts/linux-rules/mod-activation-xp2-constructor-final-1/gameplay.sqlite'
con = sqlite3.connect(db.resolve().as_uri()+'?mode=ro&immutable=1',uri=True)
tree, = con.execute("SELECT BehaviorTree FROM AiOperationDefs WHERE OperationName='Free Cities Raid'").fetchone()
free = [r[0] for r in con.execute('SELECT DISTINCT NodeType FROM BehaviorTreeNodes WHERE TreeName=? ORDER BY NodeType',(tree,))]
# Follow typed modifier arguments and requirement sets from real attachment
# tables beyond the five root families in runtime_catalog.tsv.
routes = rule_graph(con)
attachment = {}
for table_name, in con.execute('''SELECT m.name FROM sqlite_master m
        JOIN pragma_table_info(m.name) p WHERE m.type='table'
        AND m.name LIKE '%Modifiers' AND m.name != 'Modifiers'
        AND lower(p.name)='modifierid' ORDER BY m.name'''):
    assert re.fullmatch('[a-zA-Z_]+',table_name)
    for modifier, in con.execute(f'SELECT DISTINCT ModifierId FROM "{table_name}" ORDER BY ModifierId'):
        for token in reachable(routes,('modifier',modifier)):
            attachment.setdefault(token,table_name+' '+modifier)
con.close()
registered = defaultdict(list)
for r in table('references'):
    a = r['target']
    if r['source']=='0x26b4600' and a in sym and sym[a].startswith('GameCore::AI::BehaviorTree::'):
        owner,method = names(sym[a]).split('::')[-2:]
        if method not in ('Log','DefaultLogFunction'):
            registered[owner].append((a,r['site']))
for node in free:
    literal = node.replace(' ','')
    owner = ALIASES.get(node,literal if literal in registered else literal+'Node')
    assert owner in registered, node
    for a,site in registered[owner]:
        put(a,'free_cities_root',tree+'/'+node+'@'+site)

# Merged fixture tokens and catalog roots are stronger than raw XML mentions.
registry = {r['class']:r for r in table('registrations')}
# Validate the typed Create -> allocate_shared<T> -> T::T chain.
for a,signature in sym.items():
    factory = re.match(r'GameEffects::Factories::\w+Factory<([^<>]+)>::Create\(',signature)
    if not factory:
        continue
    cls = factory[1]
    for b,site in direct.get(a,()):
        if f'shared_ptr<{cls}>::allocate_shared<' not in sym[b]:
            continue
        for target,ctor_site in direct.get(b,()):
            if sym[target].startswith(cls+'::'+cls.split('::')[-1]+'('):
                put(target,'construction',a+'@'+site+' '+b+'@'+ctor_site)
catalog = {}
observed = set()
for r in table('runtime_catalog'):
    if r['observed_class']=='1':
        observed.add(r['owner'])
    catalog.setdefault(r['owner'],r['kind']+' '+r['root']+' '+r['token'])
owners = {a:names(sym[a]).rpartition('::')[0] for a in pending}
tokens = dict(rule_names(scope,{o for o in owners.values() if o.startswith('GameEffects::')}))
xml = {}
for token,key,_,usage,_ in xml_rules():
    if key!='TRAIT_FALLBABYLON_NO_OCCUPATION_PENALTIES':
        xml.setdefault(token,key+' '+usage)
for a,o in owners.items():
    if o in registry:
        put(a,'registry',(' '.join([registry[o]['id'],registry[o]['site']])).strip())
    put(a,'catalog',catalog.get(o))
    token = tokens.get(o)
    if o in observed:
        put(a,'observed_class',o)
    if token in attachment:
        put(a,'attachment',token+' '+attachment[token])
    if token in xml:
        put(a,'xml',token+' '+xml[token])

# A gameplay mention by name is weak. Preserve receiver and source location.
calls = {}
for r in table('lua_mentions'):
    calls.setdefault((r['owner'],r['method']),r['file']+'#'+r['line'])
ui = {}
root = IMAGE.parent
paths = sorted(p for d in ('Base','DLC') for p in (root/d).rglob('*.lua') if 'ui' in p.parts)
for p,line,obj,name in script_calls(paths):
    ui.setdefault((obj,name),str(p.relative_to(root))+'#'+str(line))
entries = {r['rva']:r for r in table('lua_entries')}
for a in pending:
    r = entries.get(a)
    m = re.fullmatch(r'GameCore::Cache::Lua::(?:XP[12]::)?I(\w+)::l(\w+)\(lua_State\*\)',sym[a])
    if not (r or m):
        continue
    obj,method = (r['owner'],r['method']) if r else m.groups()
    if r:
        put(a,'lua_registration',r['registration'])
        if r['stock_script']=='1':
            put(a,'stock_script',obj+'.'+method)
    for code,kind in ((calls,'game_lua'),(ui,'ui_lua')):
        for receiver in dict.fromkeys([obj,obj.removeprefix('Map') if obj not in ('Map','MapConfiguration') else obj,'']):
            if (receiver,method) in code:
                put(a,kind,(receiver+'.' if receiver else ':')+method+' '+code[receiver,method])
for r in table('lua_review'):
    put(r['rva'],'lua_path',r['mode']+' '+r['binding']+' '+r['path'])

# Explicitly reviewed XP2 callsites and guard exits. Scope here refers to the
# role of the native entry, not to the need for an extra C++ definition.
major = {
    '0x202de80':'0x202dec1 -> 0x202e4ca',
    '0x202d250':'0x202d291 -> 0x202ddf3',
    '0x202e530':'0x202e571 -> 0x202ec4e',
    '0x20300c0':'0x2030100 -> 0x203078d',
}
native = {
    '0x2b30cd0':'per-player AI setup at 0x29f707c and clan conversion at 0x2637ca1',
    '0x201dde0':'register NPC phases at new game 0x29f588b and conversion 0x2637e86',
    '0x20f6b10':'global AI setup from Game initialization at 0x2661329',
    '0x20f9a10':'global AI systems from game initializer at 0x29f5846',
    '0x2145be0':'Military list setup at 0x214771d under NPC-inclusive personality gate',
    '0x294dd90':'XP2 RegisterComponents at 0x2d7711b',
    '0x294de10':'Free Cities factory pointer at 0x2d770fa',
    '0x294cb10':'Free Cities activation target filter at 0x294c5ab',
    '0x2196920':'barbarian camp orders from AssignMoves at 0x21967ea',
    '0x219b860':'barbarian rampage orders from AssignMoves at 0x219678f',
    '0x2827970':'rampage target city at 0x219bd1f',
    '0x28315d0':'camp evaluation callback at 0x2831482',
    '0x26b4600':'NPC node update/execute registration table',
    '0x290cda0':'Context StartupGame before Core load (linux-game-load.md)',
    '0x290d380':'Context ShutdownGame after Core save (linux-game-load.md)',
}
archive_types = set()
for a in writers:
    if m := re.fullmatch(r'Serialization::operator<<\(Serialization::OStream&, (GameCore::.+) const&\)',sym[a]):
        archive_types.add(m[1])
def decide(a):
    e = evidence[a]
    s = sym[a]
    h = names(s)
    method = h.split('::')[-1]
    if a in major:
        return 'out','major decision gated by IsMajor at '+major[a]
    if a in native:
        return 'in',native[a]
    if 'ai_setup' in e:
        return 'in','shared player or global AI initialization call'
    if e.get('listeners_root','').endswith('::InitializePostLoad()'):
        return 'in','NPC scheduler phase member registered at post-load'
    if 'saved_62' in e or 'saved_63' in e:
        return 'in','saved NPC listener, retain scheduler boundary and check actor guard'
    if 'npc_edge' in e:
        return 'in','Free Cities retaliation call or operation setup'
    if 'city_state_root' in e and 'stock-city-state-' in e['city_state_root']:
        return 'in','recorded city-state execution caller'
    if any(k in e for k in ('barbarian_root','city_state_root','free_cities_root')):
        return 'in','configured NPC tree and native node registration'
    if 'stock_script' in e and 'lua_registration' in e:
        return 'in','selected gameplay script and registered binding'
    if 'stream' in e:
        if s.startswith('Serialization::operator<<(Serialization::OStream&, GameCore::') and a in writers:
            return 'in','game-state record on current writer chain'
        m = re.fullmatch(r'Serialization::operator>>\(Serialization::IStream&, (GameCore::.+)&\)',s)
        if m and m[1] in archive_types and a in readers:
            return 'in','game-state reader with paired writer on Game stream'
        return 'likely-in','Game archive call path, inspect version and generic support'
    if len(set(aliases[a]))>1 or 'library' in e:
        return 'unresolved','check every defining alias and shared implementation'
    if 'OldPromiseData_Do_Not_Use' in s:
        return 'out','retired promise record, no migration target'
    if h.startswith('GameCore::WorldBuilder::'):
        if ('stock_caller' in e or 'samples' in e or 'stack' in e or
            re.search(r'Serializ|Configuration|MetaData|IsGenerating|StartupGame|ShutdownGame|::Manager::Manager|::Manager::~Manager',h)):
            return 'unresolved','separate editor services from setup, scenario load and globals'
        return 'out','world editor operations and editing state'
    if re.search(r'::(?:IWorldBuilder\w*|IHallofFame|IGameSummary|WorldBuilder|GameSummary|TextProvider|Achievements)::',h):
        if re.search(r'::(?:Read|Write|Save|Load|Serialize|Deserialize)\w*$',h):
            return 'unresolved','check archive framing for output state'
        return 'out','editor, achievements, summary or text presentation'
    if (s.startswith(('operator<<(AutoVariableString&','AutoVariableString& AutoVariable::toString')) or
        re.fullmatch(r'toString|ToString|DebugPrint\w*|GetEffectNameTextKey|PushTextArguments|Get(?:Operation|Command)(?:Confirmation|Detail|Help)Text|GetTooltip|GetToolTip|lAddWorldViewText|lUnlockAchievement',method)):
        return 'out','formatting, debug rendering or presentation endpoint'
    if re.match(r'^(?:Log(?:[A-Z]\w*)?|InitializeLogging|PublishTelemetry\w*)$',method):
        return 'likely-out','log or telemetry, check lazy reads and RNG'
    if 'checked' in e and method in ('CanStart','Start','Update','UpdatesEndTurnBlockingState'):
        if re.search(r'NameCity|NameUnit|PetTheDog',h):
            return 'unresolved','registered cosmetic action, inspect state, blockers and RNG'
        return 'in','checked live command or operation slot for action execution'
    if h.startswith(('GameCore::Cache::','GameCore::Exports::')):
        if 'cache_callback' in e or 'stock_caller' in e or 'stock_reference' in e or re.search(
            r'Request|CanStart|CanProduce|Unready|EndTurn|Blocking|CanMove|CanTrain|ReadyTo|Enqueue|QueueMessage|Save|Load|InitializeGame|StartGame|UpdateGame|Dispatcher|::Context::',h):
            return 'unresolved','check canonical queries, callback or order effects'
        if '::Lua::' in h and 'ui_lua' in e and 'game_lua' not in e and re.match(r'l(?:Get|Is|Has)',method):
            return 'likely-out','UI script getter on cache facade, rule out shared effects'
        return 'likely-out','snapshot or host facade, verify live branches and consumers'
    if h.startswith('GameCore::Game::Gossip::'):
        return 'unresolved','check gameplay listeners and saved gossip state'
    if h.startswith('GameCore::Reporting::'):
        return 'unresolved','check blocking, cache dispatch and synchronous effects'
    if h.startswith('GameCore::Lua::'):
        if 'game_lua' in e and 'lua_registration' in e:
            if e['game_lua'].startswith(':'):
                return 'unresolved','gameplay colon call lacks a verified receiver'
            return 'likely-in','registered non-UI script call, check activation and receiver'
        if 'ui_lua' in e and 'game_lua' not in e:
            return 'likely-out','UI script mention, check dynamic gameplay bindings'
        return 'unresolved','script callback or Lua API without matching gameplay invocation'
    if 'closure' in e:
        if 'parent' not in e:
            return 'unresolved','no unique enclosing signature, inspect template and wrapper'
        if e['parent'] in stock or 'catalog' in e:
            return 'likely-in','enclosing gameplay candidate, inspect callback and storage roles'
        return 'unresolved','matched enclosing address, verify callback use and enclosing role'
    if 'suppressed' in e and not any(k in e for k in ('selected','compatible','stock_caller','samples','stack','catalog','xml')):
        return 'likely-out','suppressed dispatch, rule out direct calls and other registries'
    if 'barbarian' in e or 'city_state' in e:
        if any(e.get(k,'').startswith('direct ') for k in ('barbarian','city_state')):
            return 'likely-in','NPC direct chain, inspect actor and branch guards'
        if 'samples' in e or 'stack' in e:
            return 'likely-in','NPC candidate chain and sampled execution, check branch'
        return 'unresolved','NPC path depends on indirect dispatch or sampled descendant'
    if 'construction' in e and 'observed_class' in e and 'registry' in e:
        return 'in','observed concrete rule class with verified typed factory constructor'
    if 'construction' in e and 'attachment' in e and 'registry' in e:
        return 'likely-in','typed factory and attached fixture rule, check activation'
    if 'catalog' in e and ('registry' in e or 'selected' in e):
        return 'likely-in','configured catalog root, verify concrete implementation and invocation'
    if 'stock_script' in e or 'game_lua' in e:
        return 'unresolved','check exact Lua registration and script context'
    if 'registry' in e and 'attachment' in e and h.startswith('GameEffects::'):
        return 'likely-in','attached fixture rule with class registration, verify exact dispatch'
    if 'registry' in e and h.startswith('GameEffects::'):
        return 'unresolved','configured type, verify attachment and exact method or factory'
    if 'xml' in e:
        return 'unresolved','raw XML only, check XP2 removals, SQL and active attachments'
    if 'listeners' in e or h.startswith('GameCore::AI::'):
        if 'samples' in e or 'stack' in e:
            return 'likely-in','sampled policy or listener, identify actor and effects'
        if re.search(r'CongressSupport|PolicyAnaly|VictoryStrategy|ProposeAlliance|GovtAnaly|GovernmentAnaly',h):
            return 'likely-out','candidate major policy, inspect NPC reuse and RNG'
        return 'unresolved','identify NPC receiver, shared logic or major-only decision'
    if 'dispatch' in e or 'stack' in e or 'samples' in e:
        return 'likely-in','sampled execution, check scenario, state effect and role'
    if a in stock or 'factory' in e or 'setup_edge' in e:
        return 'likely-in','stock graph or XP2 component registration, inspect conditional use'
    if 'selected' in e or 'registry' in e:
        return 'unresolved','registration or virtual candidate, check activation and exact target'
    if stream(a):
        return 'unresolved','verify current archive route, version and record owner'
    if not any(k in e for k in ('caller','references','slot','callbacks','members','pointer')):
        return 'unresolved','no direct, reference, pointer, callback or slot witness'
    return 'unresolved','inspect incoming witnesses for a live gameplay path'

def family(a):
    h = names(sym[a])
    if h.startswith(('GameCore::','GameEffects::')):
        return '::'.join(h.split('::')[:2])
    if 'AutoVariableString' in sym[a]:
        return 'archive formatting'
    return h.split('::')[0].split('<')[0][:60] or 'anonymous'

fields = 'rva scope tier reason family ledger bytes reach screen edges aliases location'.split()
keys = '''ai_setup attachment barbarian barbarian_root cache_callback callbacks caller catalog checked
city_state city_state_root closure compatible construction dispatch expansion factory free_cities_root
game_lua library listeners listeners_root lua_path lua_registration npc_edge observed_class open_indirect
parent pointer references registry review samples saved_62 saved_63 selected setup_edge slot stack stock_caller stock_edge
stock_reference stock_script stream suppressed trigger ui_lua unvisited xml'''.split()
assert all(set(e) <= set(keys) for e in evidence.values())
counts = Counter()
args.output.parent.mkdir(exist_ok=True,parents=True)
with args.output.open('w',newline='') as f:
    writer = csv.writer(f,delimiter='\t',lineterminator='\n')
    writer.writerow(fields + keys + ['symbol'])
    for a,r in pending.items():
        tier,reason = decide(a)
        status = tier if tier in ('in','out') else 'unresolved'
        counts[tier] += 1
        writer.writerow([a,status,tier,reason,family(a),r['reason'],scope[a]['bytes'],
                          scope[a]['reach'],scope[a]['reason'],callers[a],len(aliases[a]),r['location'],
                          *(evidence[a].get(k,'') for k in keys),r['symbol']])
assert sum(counts.values()) == len(pending)
print('ledger',hashlib.sha256(args.ledger.read_bytes()).hexdigest(),len(pending),'pending')
print(dict(counts),'in-scope bounds',counts['in'],len(pending)-counts['out'])
