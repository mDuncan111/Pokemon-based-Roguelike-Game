#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <assert.h>
#include <errno.h>
#include <ctype.h>
#include <ncurses.h>
#include <fstream>
#include <vector>
#include <string>
#include <set>
#include <unordered_map>
#include <algorithm>

#include "heap.h"

// CSV database classes

class db_pokemon {
public:
  int id, species_id, height, weight, base_experience, order, is_default;
  std::string identifier;
};

class db_move {
public:
  int id, generation_id, type_id, power, pp, accuracy,
              priority, target_id, damage_class_id, effect_id,
              effect_chance, contest_type_id, contest_effect_id,
              super_contest_effect_id;
  std::string identifier;
};

class db_pokemon_move {
public:
  int pokemon_id, version_group_id, move_id,
      pokemon_move_method_id, level, order;
};

class db_pokemon_species {
public:
  int id, generation_id, evolves_from_species_id, evolution_chain_id,
              color_id, shape_id, habitat_id, gender_rate, capture_rate,
              base_happiness, is_baby, hatch_counter, has_gender_differences,
              growth_rate_id, forms_switchable, is_legendary, is_mythical,
              order, conquest_order;
  std::string identifier;
};

class db_experience {
public:
  int growth_rate_id, level, experience;
};

class db_type_name {
public:
  int type_id, local_language_id;
  std::string name;
};

class db_pokemon_stat {
public:
  int pokemon_id, stat_id, base_stat, effort;
};

class db_stat {
public:
  int id, damage_class_id, is_battle_only, game_index;
  std::string identifier;
};

class db_pokemon_type {
public:
  int pokemon_id, type_id, slot;
};


// CSV helper functions

static std::vector<std::string> csv_split(const std::string &line)
{
  std::vector<std::string> fields;
  std::string cur;
  for (char c : line) {
    if (c == ',') { fields.push_back(cur); cur.clear(); }
    else            cur += c;
  }
  fields.push_back(cur);
  return fields;
}

static int csv_int(const std::string &s)
{
  if (s.empty()) return INT_MAX;
  return atoi(s.c_str());
}

static std::string find_database_path()
{
  struct stat st;
  const char *home = getenv("HOME");
  std::string paths[] = {
    "/share/cs327/pokedex/pokedex/data/csv",
    std::string(home ? home : "") + "/.poke327/pokedex/pokedex/data/csv"
  };
  for (auto &p : paths) {
    if (stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode))
      return p;
  }
  return "";
}

// Parse functions (one per CSV file)

static std::vector<db_pokemon> parse_pokemon(const std::string &csv_dir)
{
  std::vector<db_pokemon> result;
  std::ifstream f(csv_dir + "/pokemon.csv");
  if (!f.is_open()) { fprintf(stderr, "Cannot open pokemon.csv\n"); return result; }
  std::string line;
  std::getline(f, line);
  while (std::getline(f, line)) {
    auto v = csv_split(line);
    if ((int)v.size() < 8) continue;
    db_pokemon p;
    p.id = csv_int(v[0]);
    p.identifier = v[1];
    p.species_id = csv_int(v[2]);
    p.height = csv_int(v[3]);
    p.weight = csv_int(v[4]);
    p.base_experience = csv_int(v[5]);
    p.order = csv_int(v[6]);
    p.is_default = csv_int(v[7]);
    result.push_back(p);
  }
  return result;
}

static std::vector<db_move> parse_moves(const std::string &csv_dir)
{
  std::vector<db_move> result;
  std::ifstream f(csv_dir + "/moves.csv");
  if (!f.is_open()) { fprintf(stderr, "Cannot open moves.csv\n"); return result; }
  std::string line;
  std::getline(f, line);
  while (std::getline(f, line)) {
    auto v = csv_split(line);
    if ((int)v.size() < 15) continue;
    db_move m;
    m.id                      = csv_int(v[0]);
    m.identifier              = v[1];
    m.generation_id           = csv_int(v[2]);
    m.type_id                 = csv_int(v[3]);
    m.power                   = csv_int(v[4]);
    m.pp                      = csv_int(v[5]);
    m.accuracy                = csv_int(v[6]);
    m.priority                = csv_int(v[7]);
    m.target_id               = csv_int(v[8]);
    m.damage_class_id         = csv_int(v[9]);
    m.effect_id               = csv_int(v[10]);
    m.effect_chance           = csv_int(v[11]);
    m.contest_type_id         = csv_int(v[12]);
    m.contest_effect_id       = csv_int(v[13]);
    m.super_contest_effect_id = csv_int(v[14]);
    result.push_back(m);
  }
  return result;
}

static std::vector<db_pokemon_move> parse_pokemon_moves(const std::string &csv_dir)
{
  std::vector<db_pokemon_move> result;
  std::ifstream f(csv_dir + "/pokemon_moves.csv");
  if (!f.is_open()) { fprintf(stderr, "Cannot open pokemon_moves.csv\n"); return result; }
  std::string line;
  std::getline(f, line);
  while (std::getline(f, line)) {
    auto v = csv_split(line);
    if ((int)v.size() < 6) continue;
    db_pokemon_move pm;
    pm.pokemon_id             = csv_int(v[0]);
    pm.version_group_id       = csv_int(v[1]);
    pm.move_id                = csv_int(v[2]);
    pm.pokemon_move_method_id = csv_int(v[3]);
    pm.level                  = csv_int(v[4]);
    pm.order                  = csv_int(v[5]);
    result.push_back(pm);
  }
  return result;
}

static std::vector<db_pokemon_species> parse_pokemon_species(const std::string &csv_dir)
{
  std::vector<db_pokemon_species> result;
  std::ifstream f(csv_dir + "/pokemon_species.csv");
  if (!f.is_open()) { fprintf(stderr, "Cannot open pokemon_species.csv\n"); return result; }
  std::string line;
  std::getline(f, line);
  while (std::getline(f, line)) {
    auto v = csv_split(line);
    if ((int)v.size() < 20) continue;
    db_pokemon_species s;
    s.id                     = csv_int(v[0]);
    s.identifier             = v[1];
    s.generation_id          = csv_int(v[2]);
    s.evolves_from_species_id= csv_int(v[3]);
    s.evolution_chain_id     = csv_int(v[4]);
    s.color_id               = csv_int(v[5]);
    s.shape_id               = csv_int(v[6]);
    s.habitat_id             = csv_int(v[7]);
    s.gender_rate            = csv_int(v[8]);
    s.capture_rate           = csv_int(v[9]);
    s.base_happiness         = csv_int(v[10]);
    s.is_baby                = csv_int(v[11]);
    s.hatch_counter          = csv_int(v[12]);
    s.has_gender_differences = csv_int(v[13]);
    s.growth_rate_id         = csv_int(v[14]);
    s.forms_switchable       = csv_int(v[15]);
    s.is_legendary           = csv_int(v[16]);
    s.is_mythical            = csv_int(v[17]);
    s.order                  = csv_int(v[18]);
    s.conquest_order         = csv_int(v[19]);
    result.push_back(s);
  }
  return result;
}

static std::vector<db_experience> parse_experience(const std::string &csv_dir)
{
  std::vector<db_experience> result;
  std::ifstream f(csv_dir + "/experience.csv");
  if (!f.is_open()) { fprintf(stderr, "Cannot open experience.csv\n"); return result; }
  std::string line;
  std::getline(f, line);
  while (std::getline(f, line)) {
    auto v = csv_split(line);
    if ((int)v.size() < 3) continue;
    db_experience e;
    e.growth_rate_id = csv_int(v[0]);
    e.level          = csv_int(v[1]);
    e.experience     = csv_int(v[2]);
    result.push_back(e);
  }
  return result;
}

static std::vector<db_type_name> parse_type_names(const std::string &csv_dir)
{
  std::vector<db_type_name> result;
  std::ifstream f(csv_dir + "/type_names.csv");
  if (!f.is_open()) { fprintf(stderr, "Cannot open type_names.csv\n"); return result; }
  std::string line;
  std::getline(f, line);
  while (std::getline(f, line)) {
    auto v = csv_split(line);
    if ((int)v.size() < 3) continue;
    if (csv_int(v[1]) != 9) continue; /* English only */
    db_type_name t;
    t.type_id           = csv_int(v[0]);
    t.local_language_id = csv_int(v[1]);
    t.name              = v[2];
    result.push_back(t);
  }
  return result;
}

static std::vector<db_pokemon_stat> parse_pokemon_stats(const std::string &csv_dir)
{
  std::vector<db_pokemon_stat> result;
  std::ifstream f(csv_dir + "/pokemon_stats.csv");
  if (!f.is_open()) { fprintf(stderr, "Cannot open pokemon_stats.csv\n"); return result; }
  std::string line;
  std::getline(f, line);
  while (std::getline(f, line)) {
    auto v = csv_split(line);
    if ((int)v.size() < 4) continue;
    db_pokemon_stat ps;
    ps.pokemon_id = csv_int(v[0]);
    ps.stat_id    = csv_int(v[1]);
    ps.base_stat  = csv_int(v[2]);
    ps.effort     = csv_int(v[3]);
    result.push_back(ps);
  }
  return result;
}

static std::vector<db_stat> parse_stats(const std::string &csv_dir)
{
  std::vector<db_stat> result;
  std::ifstream f(csv_dir + "/stats.csv");
  if (!f.is_open()) { fprintf(stderr, "Cannot open stats.csv\n"); return result; }
  std::string line;
  std::getline(f, line);
  while (std::getline(f, line)) {
    auto v = csv_split(line);
    if ((int)v.size() < 5) continue;
    db_stat s;
    s.id             = csv_int(v[0]);
    s.identifier     = v[1];
    s.damage_class_id= csv_int(v[2]);
    s.is_battle_only = csv_int(v[3]);
    s.game_index     = csv_int(v[4]);
    result.push_back(s);
  }
  return result;
}

static std::vector<db_pokemon_type> parse_pokemon_types(const std::string &csv_dir)
{
  std::vector<db_pokemon_type> result;
  std::ifstream f(csv_dir + "/pokemon_types.csv");
  if (!f.is_open()) { fprintf(stderr, "Cannot open pokemon_types.csv\n"); return result; }
  std::string line;
  std::getline(f, line);
  while (std::getline(f, line)) {
    auto v = csv_split(line);
    if ((int)v.size() < 3) continue;
    db_pokemon_type pt;
    pt.pokemon_id = csv_int(v[0]);
    pt.type_id    = csv_int(v[1]);
    pt.slot       = csv_int(v[2]);
    result.push_back(pt);
  }
  return result;
}

// Print functions (one per CSV file) — omits INT_MAX per spec


#define ISTR(x) ((x) == INT_MAX ? "" : std::to_string(x).c_str())

static void print_pokemon(const std::vector<db_pokemon> &v)
{
  for (auto &p : v)
    printf("%d %s %d %d %d %s %d %d\n",
           p.id, p.identifier.c_str(), p.species_id, p.height, p.weight,
           ISTR(p.base_experience), p.order, p.is_default);
}

static void print_moves(const std::vector<db_move> &v)
{
  for (auto &m : v)
    printf("%d %s %d %d %s %s %s %d %d %d %d %s %s %s %s\n",
           m.id, m.identifier.c_str(), m.generation_id, m.type_id,
           ISTR(m.power), ISTR(m.pp), ISTR(m.accuracy),
           m.priority, m.target_id, m.damage_class_id, m.effect_id,
           ISTR(m.effect_chance), ISTR(m.contest_type_id),
           ISTR(m.contest_effect_id), ISTR(m.super_contest_effect_id));
}

static void print_pokemon_moves(const std::vector<db_pokemon_move> &v)
{
  for (auto &pm : v)
    printf("%d %d %d %d %d %s\n",
           pm.pokemon_id, pm.version_group_id, pm.move_id,
           pm.pokemon_move_method_id, pm.level, ISTR(pm.order));
}

static void print_pokemon_species(const std::vector<db_pokemon_species> &v)
{
  for (auto &s : v)
    printf("%d %s %d %s %d %d %s %s %d %d %d %d %d %d %d %d %d %d %d %s\n",
           s.id, s.identifier.c_str(), s.generation_id,
           ISTR(s.evolves_from_species_id), s.evolution_chain_id, s.color_id,
           ISTR(s.shape_id), ISTR(s.habitat_id),
           s.gender_rate, s.capture_rate, s.base_happiness,
           s.is_baby, s.hatch_counter, s.has_gender_differences,
           s.growth_rate_id, s.forms_switchable, s.is_legendary,
           s.is_mythical, s.order, ISTR(s.conquest_order));
}

static void print_experience(const std::vector<db_experience> &v)
{
  for (auto &e : v)
    printf("%d %d %d\n", e.growth_rate_id, e.level, e.experience);
}

static void print_type_names(const std::vector<db_type_name> &v)
{
  for (auto &t : v)
    printf("%d %d %s\n", t.type_id, t.local_language_id, t.name.c_str());
}

static void print_pokemon_stats(const std::vector<db_pokemon_stat> &v)
{
  for (auto &ps : v)
    printf("%d %d %d %d\n", ps.pokemon_id, ps.stat_id, ps.base_stat, ps.effort);
}

static void print_stats(const std::vector<db_stat> &v)
{
  for (auto &s : v)
    printf("%d %s %s %d %s\n",
           s.id, s.identifier.c_str(),
           ISTR(s.damage_class_id), s.is_battle_only, ISTR(s.game_index));
}

static void print_pokemon_types(const std::vector<db_pokemon_type> &v)
{
  for (auto &pt : v)
    printf("%d %d %d\n", pt.pokemon_id, pt.type_id, pt.slot);
}

// 1.08: In-game Pokemon class
//
// Stat IDs (from stats.csv):
//   1=HP  2=Attack  3=Defense  4=Special-Attack  5=Special-Defense  6=Speed
// We index these as ivs[stat_id-1] / stats[stat_id-1].
// So: [0]=HP [1]=Atk [2]=Def [3]=SpAtk [4]=SpDef [5]=Spd

class pokemon_t {
public:
  int  species_idx;    // index into g_pokemon vector
  int  level;
  int  experience;     // total XP accumulated so far
  int  ivs[6];         // [0]=HP [1]=Atk [2]=Def [3]=SpAtk [4]=SpDef [5]=Spd
  int  stats[6];       // computed values, same ordering
  int  current_hp;     // 1.09: current HP (may be < stats[0] after damage)
  int  move_idx[2];    // indices into g_moves, -1 if slot unused
  int  num_moves;
  bool is_shiny;
  int  gender;         // 0 = male, 1 = female

  bool is_fainted() const { return current_hp <= 0; }

  pokemon_t()
    : species_idx(0), level(1), experience(0), current_hp(0), num_moves(0),
      is_shiny(false), gender(0)
  {
    for (int i = 0; i < 6; i++) { ivs[i] = 0; stats[i] = 0; }
    move_idx[0] = move_idx[1] = -1;
  }
};

// ============================================================
// 1.08: Global database vectors (loaded once at startup)
// ============================================================

static std::vector<db_pokemon>        g_pokemon;
static std::vector<db_pokemon_species> g_pokemon_species;
static std::vector<db_move>            g_moves;
static std::vector<db_pokemon_move>     g_pokemon_moves;
static std::vector<db_pokemon_stat>     g_pokemon_stats;
static std::vector<db_pokemon_type>     g_pokemon_types;   // 1.09: for STAB
static std::vector<db_experience>       g_experience;

// Lookup indexes built after loading
// g_levelup_moves_idx[pokemon_id] -> list of indices into g_pokemon_moves
//   where pokemon_move_method_id == 1 (level-up)
static std::unordered_map<int, std::vector<int>> g_levelup_moves_idx;
// g_move_id_to_idx[move_id] -> index in g_moves
static std::unordered_map<int, int> g_move_id_to_idx;
// g_poke_stat_idx[pokemon_id] -> list of indices into g_pokemon_stats
static std::unordered_map<int, std::vector<int>> g_poke_stat_idx;
// g_poke_type_idx[pokemon_id] -> list of type_ids (1.09: STAB)
static std::unordered_map<int, std::vector<int>> g_poke_type_idx;
// g_species_id_to_idx[species_id] -> index in g_pokemon_species
static std::unordered_map<int, int> g_species_id_to_idx;
// g_growth_rate_xp[growth_rate_id][level] -> total XP required to reach level
static std::unordered_map<int, std::vector<int>> g_growth_rate_xp;

// Basic types and constants

typedef struct path {
  heap_node_t *hn;
  uint8_t pos[2];
  uint8_t from[2];
  int32_t cost;
} path_t;

typedef enum dim {
  dim_x,
  dim_y,
  num_dims
} dim_t;

typedef int16_t pair_t[num_dims];

#define MAP_X 80
#define MAP_Y 21
#define MIN_TREES 10
#define MIN_BOULDERS 10
#define TREE_PROB 95
#define BOULDER_PROB 95
#define WORLD_SIZE 401
#define DEFAULT_TRAINERS 10

/* ncurses color pair IDs */
#define CP_BOULDER 1
#define CP_TREE 2
#define CP_PATH 3
#define CP_MART 4
#define CP_CENTER 5
#define CP_GRASS 6
#define CP_CLEARING 7
#define CP_WATER 8
#define CP_PC 9
#define CP_HIKER 10
#define CP_RIVAL 11
#define CP_NPC_OTHER 12
#define CP_DEFEATED 13

typedef enum __attribute__ ((__packed__)) terrain_type {
  ter_debug,
  ter_boulder,
  ter_tree,
  ter_path,
  ter_mart,
  ter_center,
  ter_grass,
  ter_clearing,
  ter_mountain,
  ter_forest,
  ter_water,
  ter_gate
} terrain_type_t;

typedef enum npc_type {
  npc_hiker,
  npc_rival,
  npc_pacer,
  npc_wanderer,
  npc_sentry,
  npc_explorer,
  num_npc_types
} npc_type_t;

/* BFS node used in terrain/height generation */
typedef struct queue_node {
  int x, y;
  struct queue_node *next;
} queue_node_t;

/* Entry stored in each character's turn queue */
typedef struct char_queue_entry {
  int32_t time;
  int     is_pc;
  int     npc_idx;
} char_queue_entry_t;

/* Forward-declare char_cmp so the map constructor can pass it to heap_init */
static int32_t char_cmp(const void *key, const void *with);


// Class hierarchy:  character  <--  pc
//                             <--  npc

class character {
public:
  pair_t pos;
};

class pc : public character {
public:
  std::vector<pokemon_t> party;
  int active_pokemon;   // 1.09: index of active pokemon in battle
  int num_potions;      // 1.09
  int num_revives;      // 1.09
  int num_pokeballs;    // 1.09
  int pokebucks;        // 1.10: currency

  pc() : active_pokemon(0), num_potions(5), num_revives(3),
         num_pokeballs(5), pokebucks(500) {}
};

class npc : public character {
public:
  npc_type_t     type;
  int            dx, dy;           /* current movement direction          */
  terrain_type_t spawn_terrain;    /* wanderers never leave this terrain  */
  int            defeated;         /* non-zero once beaten in battle      */
  int            active_pokemon;   /* 1.09: index of active pokemon       */
  std::vector<pokemon_t> party;    /* 1.08: this NPC's Pokemon            */

  npc() : dx(0), dy(0), defeated(0), active_pokemon(0) {}
};

/*
 * map class
 */
class map {
public:
  terrain_type_t ter[MAP_Y][MAP_X];
  uint8_t        height[MAP_Y][MAP_X];
  int8_t         n, s, e, w;       /* gate positions, -1 = no gate        */

  npc    *npcs;
  int     num_npcs;
  heap_t  char_q;                  /* per-map character turn queue        */

  map() : npcs(nullptr), num_npcs(0) {
    heap_init(&char_q, char_cmp, nullptr);
  }

  ~map() {
    heap_delete(&char_q);
    delete[] npcs;
  }
};

#define mappair(pair)    (m->ter[pair[dim_y]][pair[dim_x]])
#define mapxy(x, y)      (m->ter[y][x])
#define heightpair(pair) (m->height[pair[dim_y]][pair[dim_x]])
#define heightxy(x, y)   (m->height[y][x])

// world_t class


class world_t {
public:
  map    *world[WORLD_SIZE][WORLD_SIZE];
  pair_t  cur_idx;
  map    *cur_map;
  pc      the_pc;
  int     hiker_dist[MAP_Y][MAP_X];
  int     rival_dist[MAP_Y][MAP_X];
  char    message[256];
  int     num_trainers;

  world_t() {
    memset(world, 0, sizeof(world));
    message[0]    = '\0';
    num_trainers  = DEFAULT_TRAINERS;
  }
};

/* Global — too large for the stack */
world_t world;


// Forward declarations

static void render_map(void);
static void do_battle(int npc_idx);
static void wild_encounter(void);
static void choose_starter(void);
static int  new_map(void);
static void enter_map(int32_t pc_time);
static void build_occupied(void);
static void spawn_npcs(int num_trainers);
static void place_pc(map *m);
static void dijkstra_trainer(map *m, pair_t pc_pos,
                              int dist[MAP_Y][MAP_X],
                              int (*cost_func)(map *, int, int));


// Comparators

static int32_t path_cmp(const void *key, const void *with)
{
  return ((path_t *) key)->cost - ((path_t *) with)->cost;
}

static int32_t char_cmp(const void *key, const void *with)
{
  return ((char_queue_entry_t *) key)->time -
         ((char_queue_entry_t *) with)->time;
}

// Road-building Dijkstra

static int32_t edge_penalty(int8_t x, int8_t y)
{
  return (x == 1 || y == 1 || x == MAP_X - 2 || y == MAP_Y - 2) ? 2 : 1;
}

static void dijkstra_path(map *m, pair_t from, pair_t to)
{
  static path_t path[MAP_Y][MAP_X], *p;
  static uint32_t initialized = 0;
  heap_t h;
  uint32_t x, y;

  if (!initialized) {
    for (y = 0; y < MAP_Y; y++) {
      for (x = 0; x < MAP_X; x++) {
        path[y][x].pos[dim_y] = y;
        path[y][x].pos[dim_x] = x;
      }
    }
    initialized = 1;
  }

  for (y = 0; y < MAP_Y; y++)
    for (x = 0; x < MAP_X; x++)
      path[y][x].cost = INT_MAX;

  path[from[dim_y]][from[dim_x]].cost = 0;

  heap_init(&h, path_cmp, nullptr);

  for (y = 1; y < MAP_Y - 1; y++)
    for (x = 1; x < MAP_X - 1; x++)
      path[y][x].hn = heap_insert(&h, &path[y][x]);

  while ((p = (path_t *) heap_remove_min(&h))) {
    p->hn = nullptr;

    if ((p->pos[dim_y] == (uint8_t)to[dim_y]) &&
        (p->pos[dim_x] == (uint8_t)to[dim_x])) {
      for (x = to[dim_x], y = to[dim_y];
           ((int16_t)x != from[dim_x]) || ((int16_t)y != from[dim_y]);
           p = &path[y][x], x = p->from[dim_x], y = p->from[dim_y]) {
        if (x != (uint32_t)to[dim_x] || y != (uint32_t)to[dim_y]) {
          mapxy(x, y) = ter_path;
          heightxy(x, y) = 0;
        }
      }
      heap_delete(&h);
      return;
    }

#define TRY_NEIGHBOR(NY, NX)                                                  \
    if ((path[(NY)][(NX)].hn) &&                                              \
        (path[(NY)][(NX)].cost >                                              \
         ((p->cost + heightpair(p->pos)) *                                    \
          edge_penalty((NX), (NY))))) {                                       \
      path[(NY)][(NX)].cost =                                                 \
        ((p->cost + heightpair(p->pos)) * edge_penalty((NX), (NY)));          \
      path[(NY)][(NX)].from[dim_y] = p->pos[dim_y];                          \
      path[(NY)][(NX)].from[dim_x] = p->pos[dim_x];                          \
      heap_decrease_key_no_replace(&h, path[(NY)][(NX)].hn);                  \
    }

    TRY_NEIGHBOR(p->pos[dim_y] - 1, p->pos[dim_x])
    TRY_NEIGHBOR(p->pos[dim_y],     p->pos[dim_x] - 1)
    TRY_NEIGHBOR(p->pos[dim_y],     p->pos[dim_x] + 1)
    TRY_NEIGHBOR(p->pos[dim_y] + 1, p->pos[dim_x])
#undef TRY_NEIGHBOR
  }
}

static int build_paths(map *m)
{
  pair_t from, to;

  if (m->e != -1 && m->w != -1) {
    from[dim_x] = 1;        to[dim_x] = MAP_X - 2;
    from[dim_y] = m->w;     to[dim_y] = m->e;
    dijkstra_path(m, from, to);
  }

  if (m->n != -1 && m->s != -1) {
    from[dim_y] = 1;        to[dim_y] = MAP_Y - 2;
    from[dim_x] = m->n;     to[dim_x] = m->s;
    dijkstra_path(m, from, to);
  }

  if (m->e == -1) {
    if (m->s == -1) {
      from[dim_x] = 1;       from[dim_y] = m->w;
      to[dim_x]   = m->n;    to[dim_y]   = 1;
    } else {
      from[dim_x] = 1;       from[dim_y] = m->w;
      to[dim_x]   = m->s;    to[dim_y]   = MAP_Y - 2;
    }
    dijkstra_path(m, from, to);
  }

  if (m->w == -1) {
    if (m->s == -1) {
      from[dim_x] = MAP_X - 2; from[dim_y] = m->e;
      to[dim_x]   = m->n;      to[dim_y]   = 1;
    } else {
      from[dim_x] = MAP_X - 2; from[dim_y] = m->e;
      to[dim_x]   = m->s;      to[dim_y]   = MAP_Y - 2;
    }
    dijkstra_path(m, from, to);
  }

  if (m->n == -1) {
    if (m->e == -1) {
      from[dim_x] = 1;        from[dim_y] = m->w;
      to[dim_x]   = m->s;     to[dim_y]   = MAP_Y - 2;
    } else {
      from[dim_x] = MAP_X - 2; from[dim_y] = m->e;
      to[dim_x]   = m->s;      to[dim_y]   = MAP_Y - 2;
    }
    dijkstra_path(m, from, to);
  }

  if (m->s == -1) {
    if (m->e == -1) {
      from[dim_x] = 1;        from[dim_y] = m->w;
      to[dim_x]   = m->n;     to[dim_y]   = 1;
    } else {
      from[dim_x] = MAP_X - 2; from[dim_y] = m->e;
      to[dim_x]   = m->n;      to[dim_y]   = 1;
    }
    dijkstra_path(m, from, to);
  }

  return 0;
}

// Height map generation

static int gaussian[5][5] = {
  {  1,  4,  7,  4,  1 },
  {  4, 16, 26, 16,  4 },
  {  7, 26, 41, 26,  7 },
  {  4, 16, 26, 16,  4 },
  {  1,  4,  7,  4,  1 }
};

static int smooth_height(map *m)
{
  int32_t i, x, y;
  int32_t s, t, p, q;
  queue_node_t *head, *tail, *tmp;
  uint8_t height[MAP_Y][MAP_X];

  memset(&height, 0, sizeof(height));

  for (i = 1; i < 255; i += 20) {
    do {
      x = rand() % MAP_X;
      y = rand() % MAP_Y;
    } while (height[y][x]);
    height[y][x] = (uint8_t)i;
    if (i == 1) {
      head = tail = (queue_node_t *) malloc(sizeof(*tail));
    } else {
      tail->next = (queue_node_t *) malloc(sizeof(*tail->next));
      tail = tail->next;
    }
    tail->next = nullptr;
    tail->x = x;
    tail->y = y;
  }

  while (head) {
    x = head->x;
    y = head->y;
    uint8_t h_val = height[y][x];

#define SPREAD(NY, NX)                                          \
    if ((NX) >= 0 && (NX) < MAP_X &&                           \
        (NY) >= 0 && (NY) < MAP_Y && !height[(NY)][(NX)]) {   \
      height[(NY)][(NX)] = h_val;                              \
      tail->next = (queue_node_t *) malloc(sizeof(*tail->next)); \
      tail = tail->next; tail->next = nullptr;                 \
      tail->x = (NX); tail->y = (NY);                         \
    }
    SPREAD(y-1, x-1) SPREAD(y-1, x) SPREAD(y-1, x+1)
    SPREAD(y,   x-1)                 SPREAD(y,   x+1)
    SPREAD(y+1, x-1) SPREAD(y+1, x) SPREAD(y+1, x+1)
#undef SPREAD

    tmp  = head;
    head = head->next;
    free(tmp);
  }

  for (int pass = 0; pass < 2; pass++) {
    for (y = 0; y < MAP_Y; y++) {
      for (x = 0; x < MAP_X; x++) {
        for (s = t = p = 0; p < 5; p++) {
          for (q = 0; q < 5; q++) {
            if (y + (p - 2) >= 0 && y + (p - 2) < MAP_Y &&
                x + (q - 2) >= 0 && x + (q - 2) < MAP_X) {
              s += gaussian[p][q];
              t += height[y + (p - 2)][x + (q - 2)] * gaussian[p][q];
            }
          }
        }
        m->height[y][x] = (uint8_t)(t / s);
      }
    }
  }

  return 0;
}

// Terrain generation

static terrain_type_t border_type(map *m, int x, int y)
{
  (void)m; (void)x; (void)y;
  return ter_boulder;
}

static int map_terrain(map *m, int n, int s, int e, int w)
{
  int32_t i, x, y;
  queue_node_t *head, *tail, *tmp;
  int num_grass, num_clearing, num_mountain, num_forest, num_water, num_total;
  terrain_type_t type = ter_grass;

  num_grass     = rand() % 4 + 2;
  num_clearing  = rand() % 4 + 2;
  num_mountain  = rand() % 2 + 1;
  num_forest    = rand() % 2 + 1;
  num_water     = rand() % 2 + 1;
  num_total     = num_grass + num_clearing + num_mountain + num_forest + num_water;

  memset(&m->ter, 0, sizeof(m->ter));

  for (i = 0; i < num_total; i++) {
    do {
      x = rand() % MAP_X;
      y = rand() % MAP_Y;
    } while (m->ter[y][x]);

    if      (i == 0)                                       type = ter_grass;
    else if (i == num_grass)                               type = ter_clearing;
    else if (i == num_grass + num_clearing)                type = ter_mountain;
    else if (i == num_grass + num_clearing + num_mountain) type = ter_forest;
    else if (i == num_grass + num_clearing + num_mountain + num_forest)
                                                           type = ter_water;

    m->ter[y][x] = type;

    if (i == 0) {
      head = tail = (queue_node_t *) malloc(sizeof(*tail));
    } else {
      tail->next = (queue_node_t *) malloc(sizeof(*tail->next));
      tail = tail->next;
    }
    tail->next = nullptr;
    tail->x = x;
    tail->y = y;
  }

  while (head) {
    x = head->x;
    y = head->y;
    terrain_type_t t_type = m->ter[y][x];

#define DIFFUSE(NY, NX)                                           \
    if ((NX) >= 0 && (NX) < MAP_X &&                             \
        (NY) >= 0 && (NY) < MAP_Y && !m->ter[(NY)][(NX)]) {     \
      if ((rand() % 100) < 80) {                                  \
        m->ter[(NY)][(NX)] = t_type;                              \
        tail->next = (queue_node_t *) malloc(sizeof(*tail->next)); \
        tail = tail->next; tail->next = nullptr;                  \
        tail->x = (NX); tail->y = (NY);                          \
      }                                                           \
    }
    DIFFUSE(y-1, x-1) DIFFUSE(y-1, x) DIFFUSE(y-1, x+1)
    DIFFUSE(y,   x-1)                  DIFFUSE(y,   x+1)
    DIFFUSE(y+1, x-1) DIFFUSE(y+1, x) DIFFUSE(y+1, x+1)
#undef DIFFUSE

    tmp  = head;
    head = head->next;
    free(tmp);
  }

  /* Stamp borders */
  for (y = 0; y < MAP_Y; y++)
    for (x = 0; x < MAP_X; x++)
      if (y == 0 || y == MAP_Y - 1 || x == 0 || x == MAP_X - 1)
        mapxy(x, y) = border_type(m, x, y);

  m->n = n; m->s = s; m->e = e; m->w = w;

  if (n != -1) { mapxy(n,         0)         = ter_gate;
                 mapxy(n,         1)         = ter_gate; }
  if (s != -1) { mapxy(s,         MAP_Y - 1) = ter_gate;
                 mapxy(s,         MAP_Y - 2) = ter_gate; }
  if (w != -1) { mapxy(0,         w)         = ter_gate;
                 mapxy(1,         w)         = ter_gate; }
  if (e != -1) { mapxy(MAP_X - 1, e)         = ter_gate;
                 mapxy(MAP_X - 2, e)         = ter_gate; }

  return 0;
}

static int place_boulders(map *m)
{
  int i, x, y;
  for (i = 0; i < MIN_BOULDERS || rand() % 100 < BOULDER_PROB; i++) {
    y = rand() % (MAP_Y - 2) + 1;
    x = rand() % (MAP_X - 2) + 1;
    if (m->ter[y][x] != ter_forest &&
        m->ter[y][x] != ter_path   &&
        m->ter[y][x] != ter_gate)
      m->ter[y][x] = ter_boulder;
  }
  return 0;
}

static int place_trees(map *m)
{
  int i, x, y;
  for (i = 0; i < MIN_TREES || rand() % 100 < TREE_PROB; i++) {
    y = rand() % (MAP_Y - 2) + 1;
    x = rand() % (MAP_X - 2) + 1;
    if (m->ter[y][x] != ter_mountain &&
        m->ter[y][x] != ter_path     &&
        m->ter[y][x] != ter_water    &&
        m->ter[y][x] != ter_gate)
      m->ter[y][x] = ter_tree;
  }
  return 0;
}

static int place_pokemart(map *m)
{
  pair_t p;
  int attempts = 0, x, y, adjacent_to_path;

  do {
    p[dim_x] = rand() % (MAP_X - 3) + 1;
    p[dim_y] = rand() % (MAP_Y - 3) + 1;
    if (++attempts >= 2000) return 1;

    if ((m->ter[p[dim_y]    ][p[dim_x]    ] != ter_grass &&
         m->ter[p[dim_y]    ][p[dim_x]    ] != ter_clearing) ||
        (m->ter[p[dim_y] + 1][p[dim_x]    ] != ter_grass &&
         m->ter[p[dim_y] + 1][p[dim_x]    ] != ter_clearing) ||
        (m->ter[p[dim_y]    ][p[dim_x] + 1] != ter_grass &&
         m->ter[p[dim_y]    ][p[dim_x] + 1] != ter_clearing) ||
        (m->ter[p[dim_y] + 1][p[dim_x] + 1] != ter_grass &&
         m->ter[p[dim_y] + 1][p[dim_x] + 1] != ter_clearing))
      continue;

    adjacent_to_path = 0;
    for (y = p[dim_y]; y <= p[dim_y] + 1 && !adjacent_to_path; y++)
      for (x = p[dim_x]; x <= p[dim_x] + 1 && !adjacent_to_path; x++)
        if ((y > 0         && m->ter[y-1][x] == ter_path) ||
            (y < MAP_Y - 1 && m->ter[y+1][x] == ter_path) ||
            (x > 0         && m->ter[y][x-1] == ter_path) ||
            (x < MAP_X - 1 && m->ter[y][x+1] == ter_path))
          adjacent_to_path = 1;

    if (!adjacent_to_path) continue;
    break;
  } while (1);

  m->ter[p[dim_y]    ][p[dim_x]    ] = ter_mart;
  m->ter[p[dim_y] + 1][p[dim_x]    ] = ter_mart;
  m->ter[p[dim_y]    ][p[dim_x] + 1] = ter_mart;
  m->ter[p[dim_y] + 1][p[dim_x] + 1] = ter_mart;
  return 0;
}

static int place_center(map *m)
{
  pair_t p;
  int attempts = 0, x, y, adjacent_to_path;

  do {
    p[dim_x] = rand() % (MAP_X - 3) + 1;
    p[dim_y] = rand() % (MAP_Y - 3) + 1;
    if (++attempts >= 2000) return 1;

    if ((m->ter[p[dim_y]    ][p[dim_x]    ] != ter_grass &&
         m->ter[p[dim_y]    ][p[dim_x]    ] != ter_clearing) ||
        (m->ter[p[dim_y] + 1][p[dim_x]    ] != ter_grass &&
         m->ter[p[dim_y] + 1][p[dim_x]    ] != ter_clearing) ||
        (m->ter[p[dim_y]    ][p[dim_x] + 1] != ter_grass &&
         m->ter[p[dim_y]    ][p[dim_x] + 1] != ter_clearing) ||
        (m->ter[p[dim_y] + 1][p[dim_x] + 1] != ter_grass &&
         m->ter[p[dim_y] + 1][p[dim_x] + 1] != ter_clearing))
      continue;

    adjacent_to_path = 0;
    for (y = p[dim_y]; y <= p[dim_y] + 1 && !adjacent_to_path; y++)
      for (x = p[dim_x]; x <= p[dim_x] + 1 && !adjacent_to_path; x++)
        if ((y > 0         && m->ter[y-1][x] == ter_path) ||
            (y < MAP_Y - 1 && m->ter[y+1][x] == ter_path) ||
            (x > 0         && m->ter[y][x-1] == ter_path) ||
            (x < MAP_X - 1 && m->ter[y][x+1] == ter_path))
          adjacent_to_path = 1;

    if (!adjacent_to_path) continue;
    break;
  } while (1);

  m->ter[p[dim_y]    ][p[dim_x]    ] = ter_center;
  m->ter[p[dim_y] + 1][p[dim_x]    ] = ter_center;
  m->ter[p[dim_y]    ][p[dim_x] + 1] = ter_center;
  m->ter[p[dim_y] + 1][p[dim_x] + 1] = ter_center;
  return 0;
}

// Movement cost functions

static int hiker_cost(map *m, int x, int y)
{
  switch (m->ter[y][x]) {
  case ter_path:
  case ter_gate:     return 10;
  case ter_clearing: return 10;
  case ter_grass:    return 15;
  case ter_mountain: return 15;
  case ter_forest:   return 15;
  case ter_mart:
  case ter_center:   return 50;
  default:           return INT_MAX;
  }
}

static int rival_cost(map *m, int x, int y)
{
  switch (m->ter[y][x]) {
  case ter_path:
  case ter_gate:     return 10;
  case ter_clearing: return 10;
  case ter_grass:    return 20;
  case ter_mart:
  case ter_center:   return 50;
  default:           return INT_MAX;
  }
}

static int other_cost(map *m, int x, int y)
{
  switch (m->ter[y][x]) {
  case ter_path:
  case ter_gate:
  case ter_clearing: return 10;
  case ter_grass:    return 20;
  case ter_mart:
  case ter_center:   return 50;
  default:           return INT_MAX;
  }
}

static int pc_cost(map *m, int x, int y)
{
  switch (m->ter[y][x]) {
  case ter_path:
  case ter_mart:
  case ter_center:
  case ter_clearing: return 10;
  case ter_grass:    return 20;
  default:           return INT_MAX;
  }
}

static int npc_terrain_cost(npc_type_t type, map *m, int x, int y)
{
  switch (type) {
  case npc_hiker: return hiker_cost(m, x, y);
  case npc_rival: return rival_cost(m, x, y);
  default:        return other_cost(m, x, y);
  }
}

// Trainer distance Dijkstra (8-directional, from PC outward)

static void dijkstra_trainer(map *m, pair_t pc_pos,
                              int dist[MAP_Y][MAP_X],
                              int (*cost_func)(map *, int, int))
{
  static path_t path[MAP_Y][MAP_X], *p;
  static uint32_t initialized = 0;
  heap_t h;
  uint32_t x, y;
  int dx, dy, nx, ny, cost;

  if (!initialized) {
    for (y = 0; y < MAP_Y; y++)
      for (x = 0; x < MAP_X; x++) {
        path[y][x].pos[dim_y] = (uint8_t)y;
        path[y][x].pos[dim_x] = (uint8_t)x;
      }
    initialized = 1;
  }

  for (y = 0; y < MAP_Y; y++)
    for (x = 0; x < MAP_X; x++) {
      dist[y][x]      = INT_MAX;
      path[y][x].cost = INT_MAX;
    }

  dist[pc_pos[dim_y]][pc_pos[dim_x]]      = 0;
  path[pc_pos[dim_y]][pc_pos[dim_x]].cost = 0;

  heap_init(&h, path_cmp, nullptr);

  for (y = 0; y < MAP_Y; y++)
    for (x = 0; x < MAP_X; x++)
      if (cost_func(m, (int)x, (int)y) != INT_MAX)
        path[y][x].hn = heap_insert(&h, &path[y][x]);
      else
        path[y][x].hn = nullptr;

  while ((p = (path_t *) heap_remove_min(&h))) {
    p->hn = nullptr;
    dist[p->pos[dim_y]][p->pos[dim_x]] = p->cost;

    for (dy = -1; dy <= 1; dy++) {
      for (dx = -1; dx <= 1; dx++) {
        if (dy == 0 && dx == 0) continue;
        ny = p->pos[dim_y] + dy;
        nx = p->pos[dim_x] + dx;
        if (ny < 0 || ny >= MAP_Y || nx < 0 || nx >= MAP_X) continue;
        if (path[ny][nx].hn &&
            (cost = cost_func(m, nx, ny)) != INT_MAX) {
          if (p->cost + cost < path[ny][nx].cost) {
            path[ny][nx].cost = p->cost + cost;
            heap_decrease_key_no_replace(&h, path[ny][nx].hn);
          }
        }
      }
    }
  }

  heap_delete(&h);
}

// PC placement (random road cell, not a gate)

static void place_pc(map *m)
{
  int x, y, attempts = 0;
  do {
    x = rand() % (MAP_X - 2) + 1;
    y = rand() % (MAP_Y - 2) + 1;
    if (++attempts >= 1000) {
      do {
        x = rand() % (MAP_X - 2) + 1;
        y = rand() % (MAP_Y - 2) + 1;
      } while (m->ter[y][x] == ter_boulder ||
               m->ter[y][x] == ter_water   ||
               m->ter[y][x] == ter_gate);
      break;
    }
  } while (m->ter[y][x] != ter_path);

  world.the_pc.pos[dim_x] = x;
  world.the_pc.pos[dim_y] = y;
}

// Occupied grid

static int occupied[MAP_Y][MAP_X];

static void build_occupied(void)
{
  int i;
  memset(occupied, 0, sizeof(occupied));
  occupied[world.the_pc.pos[dim_y]][world.the_pc.pos[dim_x]] = 1;
  for (i = 0; i < world.cur_map->num_npcs; i++)
    occupied[world.cur_map->npcs[i].pos[dim_y]]
            [world.cur_map->npcs[i].pos[dim_x]] = 1;
}

// NPC character glyphs

static char npc_char[] = { 'h', 'r', 'p', 'w', 's', 'e' };

// 1.08: Database loading and Pokemon generation

/* Load all required CSV files into global vectors */
static void load_database(void)
{
  std::string csv_dir = find_database_path();
  if (csv_dir.empty()) {
    fprintf(stderr,
            "ERROR: Pokemon database not found.\n"
            "Searched: /share/cs327/pokedex/pokedex/data/csv\n"
            "      and: $HOME/.poke327/pokedex/pokedex/data/csv\n");
    exit(1);
  }

  g_pokemon       = parse_pokemon(csv_dir);
  g_pokemon_species = parse_pokemon_species(csv_dir);
  g_moves         = parse_moves(csv_dir);
  g_pokemon_moves = parse_pokemon_moves(csv_dir);
  g_pokemon_stats = parse_pokemon_stats(csv_dir);
  g_pokemon_types = parse_pokemon_types(csv_dir);  // 1.09: for STAB
  g_experience    = parse_experience(csv_dir);

  if (g_pokemon.empty() || g_moves.empty() || g_pokemon_species.empty() || g_experience.empty()) {
    fprintf(stderr, "ERROR: Database loaded but appears empty.\n");
    exit(1);
  }
}

/* Build O(1) lookup indexes after loading */
static void build_indexes(void)
{
  /* move_id -> index in g_moves */
  for (int i = 0; i < (int)g_moves.size(); i++)
    g_move_id_to_idx[g_moves[i].id] = i;

  /* pokemon_id -> list of g_pokemon_moves indices where method == 1 */
  for (int i = 0; i < (int)g_pokemon_moves.size(); i++)
    if (g_pokemon_moves[i].pokemon_move_method_id == 1)
      g_levelup_moves_idx[g_pokemon_moves[i].pokemon_id].push_back(i);

  /* pokemon_id -> list of g_pokemon_stats indices */
  for (int i = 0; i < (int)g_pokemon_stats.size(); i++)
    g_poke_stat_idx[g_pokemon_stats[i].pokemon_id].push_back(i);

  /* pokemon_id -> list of type_ids (1.09: STAB) */
  for (int i = 0; i < (int)g_pokemon_types.size(); i++)
    g_poke_type_idx[g_pokemon_types[i].pokemon_id].push_back(
      g_pokemon_types[i].type_id);

  /* species_id -> index in g_pokemon_species */
  for (int i = 0; i < (int)g_pokemon_species.size(); i++)
    g_species_id_to_idx[g_pokemon_species[i].id] = i;

  /* growth_rate_id -> experience threshold by level */
  for (const auto &e : g_experience) {
    if (e.level < 1 || e.level > 100) continue;
    auto &table = g_growth_rate_xp[e.growth_rate_id];
    if (table.empty()) table.assign(101, INT_MAX);
    table[e.level] = e.experience;
  }
}

static int get_species_growth_rate_id(int species_idx)
{
  if (species_idx < 0 || species_idx >= (int)g_pokemon.size()) return 1;
  int species_id = g_pokemon[species_idx].species_id;
  auto it = g_species_id_to_idx.find(species_id);
  if (it == g_species_id_to_idx.end()) return 1;
  int sidx = it->second;
  if (sidx < 0 || sidx >= (int)g_pokemon_species.size()) return 1;
  int gr = g_pokemon_species[sidx].growth_rate_id;
  return (gr == INT_MAX || gr <= 0) ? 1 : gr;
}

static int get_xp_for_level(int species_idx, int level)
{
  if (level < 1) level = 1;
  if (level > 100) level = 100;
  int gr = get_species_growth_rate_id(species_idx);
  auto it = g_growth_rate_xp.find(gr);
  if (it == g_growth_rate_xp.end() || it->second.empty()) {
    return (level == 1) ? 0 : INT_MAX;
  }
  const std::vector<int> &table = it->second;
  if (level >= (int)table.size()) return table.back();
  return table[level];
}

static void recalculate_pokemon_stats(pokemon_t &p)
{
  if (p.species_idx < 0 || p.species_idx >= (int)g_pokemon.size()) return;
  int poke_id = g_pokemon[p.species_idx].id;

  for (int i = 0; i < 6; i++) p.stats[i] = 0;

  auto sit = g_poke_stat_idx.find(poke_id);
  if (sit != g_poke_stat_idx.end()) {
    for (int idx : sit->second) {
      auto &ps = g_pokemon_stats[idx];
      int sid = ps.stat_id - 1;
      if (sid < 0 || sid >= 6) continue;
      int base = (ps.base_stat == INT_MAX) ? 0 : ps.base_stat;
      int iv   = p.ivs[sid];
      if (sid == 0)
        p.stats[sid] = ((base + iv) * 2 * p.level / 100) + p.level + 10;
      else
        p.stats[sid] = ((base + iv) * 2 * p.level / 100) + 5;
    }
  }

  if (p.current_hp > p.stats[0]) p.current_hp = p.stats[0];
  if (p.current_hp < 0) p.current_hp = 0;
}

static int xp_gain_from_defeated_pokemon(const pokemon_t &defeated)
{
  if (defeated.species_idx < 0 || defeated.species_idx >= (int)g_pokemon.size())
    return 1;
  int base = g_pokemon[defeated.species_idx].base_experience;
  if (base == INT_MAX || base <= 0) base = 1;
  int lvl = defeated.level < 1 ? 1 : defeated.level;
  int gain = (base * lvl) / 7;
  return (gain < 1) ? 1 : gain;
}

static void award_xp_to_participants(std::vector<pokemon_t> &party,
                                     const std::set<int> &participants,
                                     const pokemon_t &defeated)
{
  int gain = xp_gain_from_defeated_pokemon(defeated);
  for (int idx : participants) {
    if (idx < 0 || idx >= (int)party.size()) continue;
    pokemon_t &pk = party[idx];
    pk.experience += gain;
    while (pk.level < 100) {
      int next_level = pk.level + 1;
      int needed = get_xp_for_level(pk.species_idx, next_level);
      if (needed == INT_MAX || pk.experience < needed) break;

      int old_max_hp = pk.stats[0];
      pk.level = next_level;
      recalculate_pokemon_stats(pk);
      int new_max_hp = pk.stats[0];
      if (pk.current_hp > 0) {
        pk.current_hp += (new_max_hp - old_max_hp);
        if (pk.current_hp > new_max_hp) pk.current_hp = new_max_hp;
      }
    }
  }
}

/*
 * generate_pokemon — create a fully-initialized pokemon_t.
 *
 * species_idx : index into g_pokemon (0-based)
 * level       : desired level (1–100)
 *
 * Stat IDs (stat_id-1 = array index):
 *   0=HP  1=Atk  2=Def  3=SpAtk  4=SpDef  5=Speed
 *
 * HP   formula: floor(((base+IV)*2*level)/100) + level + 10
 * Other formula: floor(((base+IV)*2*level)/100) + 5
 *
 * Moves: up to 2 chosen uniformly from level-up learnset at <= level.
 *        If none available, advance search level until one is found.
 */
static pokemon_t generate_pokemon(int species_idx, int level)
{
  pokemon_t p;
  p.species_idx = species_idx;
  p.level       = level;
  p.is_shiny    = (rand() % 8192 == 0);
  p.gender      = rand() % 2;
  p.num_moves   = 0;
  p.move_idx[0] = p.move_idx[1] = -1;

  for (int i = 0; i < 6; i++) {
    p.ivs[i]   = rand() % 16;  /* [0, 15] */
    p.stats[i] = 0;
  }

  int poke_id = g_pokemon[species_idx].id;

  recalculate_pokemon_stats(p);
  p.experience = get_xp_for_level(species_idx, level);

  /* Find level-up moves  */
  /*
   * Collect all unique move_ids where pokemon_move_method_id==1
   * and move level <= pokemon's level.  If none, increment search
   * level until one exists (or we hit 100).
   */
  int search_level = level;
  std::vector<int> eligible_move_ids;  /* move_ids (not g_moves indices) */

  while (eligible_move_ids.empty() && search_level <= 100) {
    auto mit = g_levelup_moves_idx.find(poke_id);
    if (mit != g_levelup_moves_idx.end()) {
      std::set<int> seen;
      for (int idx : mit->second) {
        auto &pm = g_pokemon_moves[idx];
        if (pm.level <= search_level && seen.find(pm.move_id) == seen.end()) {
          seen.insert(pm.move_id);
          eligible_move_ids.push_back(pm.move_id);
        }
      }
    }
    if (eligible_move_ids.empty()) search_level++;
  }

  /* Select up to 2 moves uniformly at random without replacement */
  while (p.num_moves < 2 && !eligible_move_ids.empty()) {
    int pick    = rand() % (int)eligible_move_ids.size();
    int move_id = eligible_move_ids[pick];
    eligible_move_ids.erase(eligible_move_ids.begin() + pick);

    auto it = g_move_id_to_idx.find(move_id);
    if (it != g_move_id_to_idx.end())
      p.move_idx[p.num_moves++] = it->second;
  }

  /* 1.09: initialise current HP to max HP */
  p.current_hp = p.stats[0];
  if (p.current_hp <= 0) p.current_hp = 1;

  return p;
}

/*
 * generate_random_pokemon_for_dist — pick a random species and level
 * appropriate for the given Manhattan distance from the world center.
 *
 * d <= 200 : min=1,          max=max(1, d/2)
 * d >  200 : min=(d-200)/2,  max=100
 */
static pokemon_t generate_random_pokemon_for_dist(int d)
{
  int min_level, max_level;
  if (d <= 200) {
    min_level = 1;
    max_level = (d / 2 >= 1) ? d / 2 : 1;
  } else {
    min_level = (d - 200) / 2;
    if (min_level < 1) min_level = 1;
    max_level = 100;
  }
  int level       = min_level + rand() % (max_level - min_level + 1);
  int species_idx = rand() % (int)g_pokemon.size();
  return generate_pokemon(species_idx, level);
}

// Helper: print one Pokemon's info to ncurses at a given row
// Returns the next available row.

static int print_pokemon_info(const pokemon_t &pk, int start_row, int label_col)
{
  int row = start_row;
  if (row >= LINES - 1) return row;

  const std::string &name = g_pokemon[pk.species_idx].identifier;

  /* Name line */
  attron(pk.is_shiny ? A_BOLD : 0);
  mvprintw(row++, label_col, "%s%s  Lv.%d  %s",
           name.c_str(),
           pk.is_shiny ? " [SHINY!]" : "",
           pk.level,
           pk.gender == 0 ? "(M)" : "(F)");
  if (pk.is_shiny) attroff(A_BOLD);

  if (row >= LINES - 1) return row;

  /* HP bar line: shows current/max */
  mvprintw(row++, label_col + 2,
           "HP:%d/%d  Atk:%-4d Def:%-4d SpA:%-4d SpD:%-4d Spd:%-4d",
           pk.current_hp, pk.stats[0],
           pk.stats[1], pk.stats[2],
           pk.stats[3], pk.stats[4], pk.stats[5]);

  if (row >= LINES - 1) return row;

  /* Moves line */
  std::string moves_str = "Moves: ";
  if (pk.num_moves == 0) {
    moves_str += "(none)";
  } else {
    for (int m = 0; m < pk.num_moves; m++) {
      if (pk.move_idx[m] >= 0 && pk.move_idx[m] < (int)g_moves.size()) {
        if (m > 0) moves_str += ", ";
        moves_str += g_moves[pk.move_idx[m]].identifier;
      }
    }
  }
  mvprintw(row++, label_col + 2, "%s", moves_str.c_str());

  return row;
}

static void draw_xp_bar(const pokemon_t &pk, int row, int col)
{
  if (row < 0 || row >= LINES - 1) return;
  if (pk.species_idx < 0 || pk.species_idx >= (int)g_pokemon.size()) return;

  int cur_level_xp  = get_xp_for_level(pk.species_idx, pk.level);
  int next_level_xp = get_xp_for_level(pk.species_idx, pk.level + 1);

  if (cur_level_xp == INT_MAX) cur_level_xp = pk.experience;
  if (next_level_xp == INT_MAX || next_level_xp <= cur_level_xp) {
    mvprintw(row, col, "XP: [####################] MAX");
    return;
  }

  int progress = pk.experience - cur_level_xp;
  if (progress < 0) progress = 0;

  int needed = next_level_xp - cur_level_xp;
  if (needed <= 0) {
    mvprintw(row, col, "XP: [####################] MAX");
    return;
  }
  if (progress > needed) progress = needed;

  const int bar_width = 20;
  int filled = (progress * bar_width) / needed;
  if (filled < 0) filled = 0;
  if (filled > bar_width) filled = bar_width;

  char bar[bar_width + 1];
  for (int i = 0; i < bar_width; i++) {
    bar[i] = (i < filled) ? '#' : '-';
  }
  bar[bar_width] = '\0';

  mvprintw(row, col, "XP: [%s] %d/%d", bar, progress, needed);
}

// ============================================================
// 1.09: Battle Engine
// ============================================================

/* Return base speed stat for a pokemon_id */
static int get_base_speed_stat(int pokemon_id)
{
  auto it = g_poke_stat_idx.find(pokemon_id);
  if (it == g_poke_stat_idx.end()) return 45;
  for (int idx : it->second)
    if (g_pokemon_stats[idx].stat_id == 6)
      return (g_pokemon_stats[idx].base_stat == INT_MAX)
             ? 45 : g_pokemon_stats[idx].base_stat;
  return 45;
}

/* Compute damage dealt by attacker using move move_g_idx against defender */

// ============================================================
// 1.10: Type effectiveness
// ============================================================

// Canonical type IDs from the PokeAPI database:
//  1=Normal  2=Fighting  3=Flying   4=Poison   5=Ground   6=Rock
//  7=Bug     8=Ghost     9=Steel   10=Fire    11=Water   12=Grass
// 13=Electric 14=Psychic 15=Ice    16=Dragon  17=Dark    18=Fairy
//
// Row  = attacking type (index = type_id - 1)
// Col  = defending type (index = type_id - 1)
// Values: 0.0 = immune, 0.5 = not very effective,
//         1.0 = normal, 2.0 = super effective

static const float type_chart[18][18] = {
  //      Nor  Fig  Fly  Poi  Gro  Roc  Bug  Gho  Ste  Fir  Wat  Gra  Ele  Psy  Ice  Dra  Dar  Fai
  /* Nor */{ 1.0f,1.0f,1.0f,1.0f,1.0f,0.5f,1.0f,0.0f,0.5f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f },
  /* Fig */{ 2.0f,1.0f,0.5f,0.5f,1.0f,2.0f,0.5f,0.0f,2.0f,1.0f,1.0f,1.0f,1.0f,0.5f,2.0f,1.0f,2.0f,0.5f },
  /* Fly */{ 1.0f,2.0f,1.0f,1.0f,1.0f,0.5f,2.0f,1.0f,0.5f,1.0f,1.0f,2.0f,0.5f,1.0f,1.0f,1.0f,1.0f,1.0f },
  /* Poi */{ 1.0f,1.0f,1.0f,0.5f,0.5f,0.5f,1.0f,0.5f,0.0f,1.0f,1.0f,2.0f,1.0f,1.0f,1.0f,1.0f,1.0f,2.0f },
  /* Gro */{ 1.0f,1.0f,0.0f,2.0f,1.0f,2.0f,0.5f,1.0f,2.0f,2.0f,1.0f,0.5f,0.0f,1.0f,1.0f,1.0f,1.0f,1.0f },
  /* Roc */{ 1.0f,0.5f,2.0f,1.0f,0.5f,1.0f,2.0f,1.0f,0.5f,2.0f,1.0f,1.0f,1.0f,1.0f,2.0f,1.0f,1.0f,1.0f },
  /* Bug */{ 1.0f,0.5f,0.5f,0.5f,1.0f,1.0f,1.0f,0.5f,0.5f,0.5f,1.0f,2.0f,1.0f,2.0f,1.0f,1.0f,2.0f,0.5f },
  /* Gho */{ 0.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,2.0f,1.0f,1.0f,1.0f,1.0f,1.0f,2.0f,1.0f,1.0f,0.5f,1.0f },
  /* Ste */{ 1.0f,1.0f,1.0f,1.0f,1.0f,2.0f,1.0f,1.0f,0.5f,0.5f,0.5f,1.0f,0.5f,1.0f,2.0f,1.0f,1.0f,2.0f },
  /* Fir */{ 1.0f,1.0f,1.0f,1.0f,1.0f,0.5f,2.0f,1.0f,2.0f,0.5f,0.5f,2.0f,1.0f,1.0f,2.0f,0.5f,1.0f,1.0f },
  /* Wat */{ 1.0f,1.0f,1.0f,1.0f,2.0f,2.0f,1.0f,1.0f,1.0f,2.0f,0.5f,0.5f,1.0f,1.0f,1.0f,0.5f,1.0f,1.0f },
  /* Gra */{ 1.0f,1.0f,0.5f,0.5f,2.0f,2.0f,0.5f,1.0f,0.5f,0.5f,2.0f,0.5f,1.0f,1.0f,1.0f,0.5f,1.0f,1.0f },
  /* Ele */{ 1.0f,1.0f,2.0f,1.0f,0.0f,1.0f,1.0f,1.0f,1.0f,1.0f,2.0f,0.5f,0.5f,1.0f,1.0f,0.5f,1.0f,1.0f },
  /* Psy */{ 1.0f,2.0f,1.0f,2.0f,1.0f,1.0f,1.0f,1.0f,0.5f,1.0f,1.0f,1.0f,1.0f,0.5f,1.0f,1.0f,0.0f,1.0f },
  /* Ice */{ 1.0f,1.0f,2.0f,1.0f,2.0f,1.0f,1.0f,1.0f,0.5f,0.5f,0.5f,2.0f,1.0f,1.0f,0.5f,2.0f,1.0f,1.0f },
  /* Dra */{ 1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,0.5f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,2.0f,1.0f,0.0f },
  /* Dar */{ 1.0f,0.5f,1.0f,1.0f,1.0f,1.0f,1.0f,2.0f,1.0f,1.0f,1.0f,1.0f,1.0f,2.0f,1.0f,1.0f,0.5f,0.5f },
  /* Fai */{ 1.0f,2.0f,1.0f,0.5f,1.0f,1.0f,1.0f,1.0f,0.5f,1.0f,1.0f,1.0f,1.0f,1.0f,1.0f,2.0f,2.0f,1.0f },
};

/* Return the combined type-effectiveness multiplier for a move of move_type_id
 * used against a pokemon with the given pokemon_id.
 * Dual-typed defenders have both type values multiplied together.        */
static double get_type_effectiveness(int move_type_id, int defender_pokemon_id)
{
  if (move_type_id == INT_MAX || move_type_id < 1 || move_type_id > 18)
    return 1.0;

  auto it = g_poke_type_idx.find(defender_pokemon_id);
  if (it == g_poke_type_idx.end()) return 1.0;

  double eff    = 1.0;
  int    atk_idx = move_type_id - 1;
  for (int def_type_id : it->second) {
    if (def_type_id < 1 || def_type_id > 18) continue;
    eff *= (double)type_chart[atk_idx][def_type_id - 1];
  }
  return eff;
}

static int calc_battle_damage(const pokemon_t &attacker, int move_g_idx,
                               const pokemon_t &defender,
                               double *out_type_eff = nullptr)
{
  if (move_g_idx < 0 || move_g_idx >= (int)g_moves.size()) {
    if (out_type_eff) *out_type_eff = 1.0;
    return 1;
  }
  const db_move &mv = g_moves[move_g_idx];

  int power = (mv.power == INT_MAX || mv.power == 0) ? 0 : mv.power;
  if (power == 0) {
    if (out_type_eff) *out_type_eff = 1.0;
    return 1;  /* non-damaging moves do min 1 */
  }

  int attack  = attacker.stats[1];
  int defense = defender.stats[2];
  if (attack  <= 0) attack  = 1;
  if (defense <= 0) defense = 1;

  int level = attacker.level;

  /* Critical hit: threshold = floor(base_speed / 2) */
  int poke_id      = g_pokemon[attacker.species_idx].id;
  int base_spd     = get_base_speed_stat(poke_id);
  int crit_thresh  = base_spd / 2;
  bool is_crit     = (rand() % 256 < crit_thresh);
  double critical  = is_crit ? 1.5 : 1.0;

  /* Random [85,100] */
  double rnd = (85 + rand() % 16) / 100.0;

  /* STAB */
  double stab = 1.0;
  if (mv.type_id != INT_MAX) {
    auto tit = g_poke_type_idx.find(poke_id);
    if (tit != g_poke_type_idx.end())
      for (int t : tit->second)
        if (t == mv.type_id) { stab = 1.5; break; }
  }

  /* 1.10: Real type effectiveness */
  int def_poke_id = g_pokemon[defender.species_idx].id;
  double type_eff = get_type_effectiveness(mv.type_id, def_poke_id);
  if (out_type_eff) *out_type_eff = type_eff;

  /* Immunity: move does 0 damage (do not apply min-1 rule) */
  if (type_eff == 0.0) return 0;

  int dmg = (int)(((((2.0 * level / 5.0) + 2.0) * power * attack / defense)
                    / 50.0 + 2.0) * critical * rnd * stab * type_eff);
  if (dmg < 1) dmg = 1;
  return dmg;
}

/* Check if move hits: rand()%100 <= accuracy (INT_MAX = always hits) */
static bool move_hits(int move_g_idx)
{
  if (move_g_idx < 0 || move_g_idx >= (int)g_moves.size()) return true;
  int acc = g_moves[move_g_idx].accuracy;
  if (acc == INT_MAX) return true;
  return (rand() % 100) < acc;
}

/* Draw the main battle screen.
 * enemy      - the opposing pokemon
 * pc_poke    - the PC's active pokemon
 * msg        - message to display on line 0 (or "")
 * is_wild    - true if wild battle (show Run option)
 */
static void draw_battle_screen(const pokemon_t &enemy,
                                const std::string &enemy_label,
                                const pokemon_t   &pc_poke,
                                const std::string &msg,
                                bool               is_wild)
{
  clear();

  /* Message bar */
  if (!msg.empty()) {
    attron(A_BOLD);
    mvprintw(0, 0, "%s", msg.c_str());
    attroff(A_BOLD);
  }

  /* Enemy pokemon (lines 2-5) */
  attron(COLOR_PAIR(CP_RIVAL));
  mvprintw(2, 0, "Enemy:");
  attroff(COLOR_PAIR(CP_RIVAL));
  print_pokemon_info(enemy, 2, 7);

  /* PC pokemon (lines 8-11) */
  attron(COLOR_PAIR(CP_PC));
  mvprintw(8, 0, "Your:");
  attroff(COLOR_PAIR(CP_PC));
  print_pokemon_info(pc_poke, 8, 6);

  /* XP bar */
  draw_xp_bar(pc_poke, 12, 6);

  /* Action menu */
  int menu_row = 14;
  attron(A_BOLD);
  mvprintw(menu_row,     0, "What will %s do?",
           g_pokemon[pc_poke.species_idx].identifier.c_str());
  attroff(A_BOLD);
  mvprintw(menu_row + 1, 2, "1) FIGHT    2) BAG    3) POKEMON");
  if (is_wild)
    mvprintw(menu_row + 2, 2, "4) RUN");

  /* Move list if they pressed 1 in the calling code - just hints */
  mvprintw(LINES - 1, 0, "(enemy: %s)", enemy_label.c_str());

  refresh();
}

/* Draw move selection sub-menu for the PC's active pokemon.
 * Returns chosen move index into pokemon_t::move_idx, or -1 to go back.
 */
static int pick_move(const pokemon_t &pk)
{
  while (1) {
    clear();
    attron(A_BOLD);
    mvprintw(0, 0, "Choose a move:");
    attroff(A_BOLD);

    int choices = 0;
    for (int i = 0; i < pk.num_moves; i++) {
      int gidx = pk.move_idx[i];
      if (gidx < 0 || gidx >= (int)g_moves.size()) continue;
      const db_move &mv = g_moves[gidx];
      int pwr = (mv.power   == INT_MAX) ? 0   : mv.power;
      int acc = (mv.accuracy == INT_MAX) ? 100 : mv.accuracy;
      mvprintw(2 + i, 2, "%d) %-20s  Pwr:%-4d  Acc:%d",
               i + 1, mv.identifier.c_str(), pwr, acc);
      choices++;
    }
    if (choices == 0) {
      mvprintw(2, 2, "(no moves - will deal 1 damage)");
      mvprintw(4, 2, "Press any key to confirm.");
      refresh();
      getch();
      return 0;  /* use slot 0 even if empty */
    }
    mvprintw(2 + pk.num_moves + 1, 2, "0) Back");
    refresh();

    int key = getch();
    if (key == '0') return -1;
    int sel = key - '1';
    if (sel >= 0 && sel < pk.num_moves) return sel;
  }
}

/* Draw party selection for switching.
 * allow_fainted: false = only show non-fainted, skip fainted
 * Returns chosen party index, or -1 if cancelled.
 * current_active: index to show as "(active)" and disallow re-selecting.
 */
static int pick_party_pokemon(std::vector<pokemon_t> &party,
                               int current_active,
                               bool for_revive,
                               const char *prompt = nullptr)
{
  while (1) {
    clear();
    attron(A_BOLD);
    if (prompt) {
      mvprintw(0, 0, "%s", prompt);
    } else {
      mvprintw(0, 0, for_revive ? "Revive which Pokemon?" : "Switch to which Pokemon?");
    }
    attroff(A_BOLD);

    for (int i = 0; i < (int)party.size(); i++) {
      const pokemon_t &pk = party[i];
      const std::string &name = g_pokemon[pk.species_idx].identifier;
      bool fainted = pk.is_fainted();
      const char *status = fainted      ? " [FAINTED]" :
                     (i == current_active ? " (active)"  : "");
      mvprintw(2 + i, 2, "%d) %-15s  Lv.%d  HP:%d/%d%s",
               i + 1, name.c_str(), pk.level,
               pk.current_hp, pk.stats[0], status);
    }
    mvprintw(2 + (int)party.size() + 1, 2, "0) Back / Cancel");
    refresh();

    int key = getch();
    if (key == '0') return -1;
    int sel = key - '1';
    if (sel < 0 || sel >= (int)party.size()) continue;
    if (for_revive) {
      if (!party[sel].is_fainted()) {
        mvprintw(LINES - 1, 0, "That Pokemon isn't fainted!");
        refresh(); getch(); continue;
      }
      return sel;
    } else {
      if (sel == current_active) {
        mvprintw(LINES - 1, 0, "That Pokemon is already active!");
        refresh(); getch(); continue;
      }
      if (party[sel].is_fainted()) {
        mvprintw(LINES - 1, 0, "That Pokemon has fainted!");
        refresh(); getch(); continue;
      }
      return sel;
    }
  }
}

/* Bag sub-menu.
 * Returns: 0 = nothing happened (go back to main), 1 = used item (costs turn),
 *          2 = throw pokeball (costs turn, only in wild battles),
 *          3 = caught pokemon (battle over).
 * caught_out: set to the caught pokemon if return==3.
 */
static int do_bag_menu(std::vector<pokemon_t> &pc_party,
                        int  &num_potions,
                        int  &num_revives,
                        int  &num_pokeballs,
                        bool  is_wild,
                        pokemon_t &wild_poke,
                        pokemon_t *caught_out)
{
  while (1) {
    clear();
    attron(A_BOLD);
    mvprintw(0, 0, "BAG");
    attroff(A_BOLD);
    mvprintw(2, 2, "1) Potion  x%d  (+20 HP, not above max)", num_potions);
    mvprintw(3, 2, "2) Revive  x%d  (revive fainted, restore 50%% HP)", num_revives);
    if (is_wild)
      mvprintw(4, 2, "3) Pokeball x%d", num_pokeballs);
    mvprintw(6, 2, "0) Back");
    refresh();

    int key = getch();
    if (key == '0') return 0;

    if (key == '1') {
      /* Potion — pass -1 so any non-fainted pokemon can be targeted */
      if (num_potions <= 0) {
        mvprintw(LINES-1, 0, "No potions left!"); refresh(); getch(); continue;
      }
      int target = pick_party_pokemon(pc_party, -1, false, "Use the potion on which Pokemon?");
      if (target == -1) continue;
      pokemon_t &pk = pc_party[target];
      if (pk.is_fainted()) {
        mvprintw(LINES-1, 0, "Can't use potion on fainted Pokemon!"); refresh(); getch(); continue;
      }
      pk.current_hp = std::min(pk.current_hp + 20, pk.stats[0]);
      num_potions--;
      return 1;
    }

    if (key == '2') {
      /* Revive — pass -1 so any fainted pokemon can be targeted */
      if (num_revives <= 0) {
        mvprintw(LINES-1, 0, "No revives left!"); refresh(); getch(); continue;
      }
      int target = pick_party_pokemon(pc_party, -1, true);
      if (target == -1) continue;
      pokemon_t &pk = pc_party[target];
      pk.current_hp = std::max(1, pk.stats[0] / 2);
      num_revives--;
      return 1;
    }

    if (key == '3' && is_wild) {
      /* Pokeball */
      if (num_pokeballs <= 0) {
        mvprintw(LINES-1, 0, "No Pokeballs left!"); refresh(); getch(); continue;
      }
      num_pokeballs--;
      if ((int)world.the_pc.party.size() < 6) {
        /* Always succeeds when party < 6 */
        *caught_out = wild_poke;
        return 3;
      } else {
        /* Party full — always fails */
        mvprintw(LINES-1, 0, "The Pokemon broke free! (Party full)");
        refresh(); getch();
        return 2;  /* costs a turn, wild flees */
      }
    }
  }
}

/*
 * core_battle
 *
 * Handles a full battle between the PC and either a wild pokemon or a
 * trainer NPC.
 *
 * is_wild  – true for wild battles (can run, can catch, ends on catch/escape)
 * npc_idx  – index into world.cur_map->npcs for trainer battles (-1 for wild)
 * wild_pk  – the wild pokemon (used when is_wild == true)
 */
static void core_battle(bool is_wild, int npc_idx, pokemon_t wild_pk)
{
  /* References into PC state */
  std::vector<pokemon_t> &pc_party  = world.the_pc.party;
  int                    &pc_active = world.the_pc.active_pokemon;
  int                    &pc_pots   = world.the_pc.num_potions;
  int                    &pc_revs   = world.the_pc.num_revives;
  int                    &pc_balls  = world.the_pc.num_pokeballs;

  /* Pointer to enemy party */
  std::vector<pokemon_t> *enemy_party   = nullptr;
  int                    *enemy_active_p = nullptr;
  int                     enemy_active_val = 0;

  if (!is_wild) {
    npc &n         = world.cur_map->npcs[npc_idx];
    enemy_party    = &n.party;
    enemy_active_p = &n.active_pokemon;
  } else {
    enemy_active_p = &enemy_active_val;
  }

  /* Validate PC has at least one non-fainted pokemon */
  if (pc_party.empty()) {
    snprintf(world.message, sizeof(world.message),
             "You have no Pokemon to battle with!");
    return;
  }
  /* Make sure active is valid */
  if (pc_active < 0 || pc_active >= (int)pc_party.size())
    pc_active = 0;
  /* If active is fainted, find first healthy one */
  if (pc_party[pc_active].is_fainted()) {
    bool found = false;
    for (int i = 0; i < (int)pc_party.size(); i++) {
      if (!pc_party[i].is_fainted()) { pc_active = i; found = true; break; }
    }
    if (!found) {
      snprintf(world.message, sizeof(world.message),
               "All your Pokemon have fainted!");
      return;
    }
  }

  static const char *npc_type_names[] = {
    "Hiker","Rival","Pacer","Wanderer","Sentry","Explorer"
  };

  std::string enemy_label;
  if (is_wild) {
    enemy_label = "Wild " + g_pokemon[wild_pk.species_idx].identifier;
  } else {
    npc &n = world.cur_map->npcs[npc_idx];
    enemy_label = std::string(npc_type_names[n.type]) + "'s " +
      g_pokemon[n.party[*enemy_active_p].species_idx].identifier;
  }

  std::string msg = is_wild
    ? ("A wild " + g_pokemon[wild_pk.species_idx].identifier + " appeared!")
    : (std::string(npc_type_names[world.cur_map->npcs[npc_idx].type]) +
       " wants to battle!");

  bool battle_over = false;
  std::set<int> xp_participants;
  xp_participants.insert(pc_active);

  while (!battle_over) {
    pokemon_t &pc_pk    = pc_party[pc_active];
    pokemon_t &enemy_pk = is_wild ? wild_pk : (*enemy_party)[*enemy_active_p];

    /* Update enemy label */
    if (!is_wild) {
      npc &n = world.cur_map->npcs[npc_idx];
      enemy_label = std::string(npc_type_names[n.type]) + "'s " +
        g_pokemon[enemy_pk.species_idx].identifier;
    }

    draw_battle_screen(enemy_pk, enemy_label, pc_pk, msg, is_wild);
    msg = "";

    int key = getch();

    /* ---- FIGHT ---- */
    if (key == '1') {
      int move_slot = (pc_pk.num_moves > 0) ? pick_move(pc_pk) : 0;
      if (move_slot == -1) continue; /* back */

      int pc_move_gidx     = (pc_pk.num_moves > 0) ? pc_pk.move_idx[move_slot] : -1;
      int enemy_move_gidx  = -1;
      if (!is_wild && !enemy_pk.is_fainted() && enemy_pk.num_moves > 0)
        enemy_move_gidx = enemy_pk.move_idx[rand() % enemy_pk.num_moves];

      /* Determine who goes first */
      int pc_prio    = (pc_move_gidx    >= 0) ? g_moves[pc_move_gidx].priority    : 0;
      int enemy_prio = (enemy_move_gidx >= 0) ? g_moves[enemy_move_gidx].priority : 0;
      if (pc_prio    == INT_MAX) pc_prio    = 0;
      if (enemy_prio == INT_MAX) enemy_prio = 0;

      bool pc_first;
      if (pc_prio != enemy_prio) {
        pc_first = (pc_prio > enemy_prio);
      } else {
        int pc_spd    = pc_pk.stats[5];
        int enemy_spd = enemy_pk.stats[5];
        if (pc_spd != enemy_spd)
          pc_first = (pc_spd > enemy_spd);
        else
          pc_first = (rand() % 2 == 0);
      }

      /* Execute moves in order */
      for (int pass = 0; pass < 2 && !enemy_pk.is_fainted(); pass++) {
        bool pc_turn = (pass == 0) ? pc_first : !pc_first;

        if (pc_turn) {
          /* PC attacks */
          if (pc_pk.is_fainted()) break;
          if (pc_move_gidx >= 0 && !move_hits(pc_move_gidx)) {
            msg = g_pokemon[pc_pk.species_idx].identifier + "'s attack missed!";
          } else {
            double type_eff = 1.0;
            int dmg = calc_battle_damage(pc_pk, pc_move_gidx, enemy_pk, &type_eff);
            enemy_pk.current_hp = std::max(0, enemy_pk.current_hp - dmg);
            std::string mname = (pc_move_gidx >= 0)
              ? g_moves[pc_move_gidx].identifier : "tackle";
            char buf[256];
            if (type_eff == 0.0) {
              snprintf(buf, sizeof(buf), "%s used %s! It has no effect! ",
                       g_pokemon[pc_pk.species_idx].identifier.c_str(),
                       mname.c_str());
            } else if (type_eff >= 2.0) {
              snprintf(buf, sizeof(buf), "%s used %s! It's super effective! Dealt %d damage. ",
                       g_pokemon[pc_pk.species_idx].identifier.c_str(),
                       mname.c_str(), dmg);
            } else if (type_eff <= 0.5) {
              snprintf(buf, sizeof(buf), "%s used %s! It's not very effective... Dealt %d damage. ",
                       g_pokemon[pc_pk.species_idx].identifier.c_str(),
                       mname.c_str(), dmg);
            } else {
              snprintf(buf, sizeof(buf), "%s used %s! Dealt %d damage. ",
                       g_pokemon[pc_pk.species_idx].identifier.c_str(),
                       mname.c_str(), dmg);
            }
            msg = buf;
          }
        } else {
          /* Enemy attacks */
          if (enemy_pk.is_fainted()) break;
          if (enemy_move_gidx >= 0 && !move_hits(enemy_move_gidx)) {
            msg += "\nEnemy's attack missed!";
          } else {
            double type_eff = 1.0;
            int dmg = calc_battle_damage(enemy_pk, enemy_move_gidx, pc_pk, &type_eff);
            pc_pk.current_hp = std::max(0, pc_pk.current_hp - dmg);
            std::string mname = (enemy_move_gidx >= 0)
              ? g_moves[enemy_move_gidx].identifier : "tackle";
            char buf[256];
            if (type_eff == 0.0) {
              snprintf(buf, sizeof(buf), "Enemy used %s! It has no effect!",
                       mname.c_str());
            } else if (type_eff >= 2.0) {
              snprintf(buf, sizeof(buf), "Enemy used %s! It's super effective! Dealt %d damage.",
                       mname.c_str(), dmg);
            } else if (type_eff <= 0.5) {
              snprintf(buf, sizeof(buf), "Enemy used %s! It's not very effective... Dealt %d damage.",
                       mname.c_str(), dmg);
            } else {
              snprintf(buf, sizeof(buf), "Enemy used %s! Dealt %d damage.",
                       mname.c_str(), dmg);
            }
            msg += buf;
          }
        }
      }

      /* Check enemy fainted */
      if (enemy_pk.is_fainted()) {
        award_xp_to_participants(pc_party, xp_participants, enemy_pk);
        if (is_wild) {
          draw_battle_screen(enemy_pk, enemy_label, pc_pk,
            g_pokemon[enemy_pk.species_idx].identifier + " fainted!", is_wild);
          refresh(); getch();
          battle_over = true;
        } else {
          /* Advance enemy to next non-fainted pokemon */
          bool enemy_has_more = false;
          for (int i = 0; i < (int)enemy_party->size(); i++) {
            if (!(*enemy_party)[i].is_fainted()) {
              *enemy_active_p = i;
              enemy_has_more = true;
              break;
            }
          }
          if (!enemy_has_more) {
            /* 1.10: Award PokeBucks — rand()%100 per enemy pokemon */
            int reward = 0;
            for (int ei = 0; ei < (int)enemy_party->size(); ei++)
              reward += rand() % 100;
            world.the_pc.pokebucks += reward;

            char win_buf[256];
            snprintf(win_buf, sizeof(win_buf),
                     "You won the battle! Earned %d PokeBucks! (Total: %d)",
                     reward, world.the_pc.pokebucks);
            draw_battle_screen(enemy_pk, enemy_label, pc_pk,
              win_buf, is_wild);
            refresh(); getch();
            battle_over = true;
            world.cur_map->npcs[npc_idx].defeated = 1;
          } else {
            npc &n = world.cur_map->npcs[npc_idx];
            msg = std::string(npc_type_names[n.type]) + " sent out " +
              g_pokemon[(*enemy_party)[*enemy_active_p].species_idx].identifier + "!";
          }
        }
        continue;
      }

      /* Check PC pokemon fainted */
      if (pc_pk.is_fainted()) {
        /* Find next healthy PC pokemon */
        bool pc_has_more = false;
        for (int i = 0; i < (int)pc_party.size(); i++) {
          if (!pc_party[i].is_fainted()) { pc_has_more = true; break; }
        }
        if (!pc_has_more) {
          draw_battle_screen(enemy_pk, enemy_label, pc_pk,
            "All your Pokemon fainted! Blacked out. Use B->Revive or visit Pokemon Center.", is_wild);
          refresh(); getch();

          battle_over = true;
        } else {
          draw_battle_screen(enemy_pk, enemy_label, pc_pk,
            g_pokemon[pc_pk.species_idx].identifier + " fainted! Choose next Pokemon.",
            is_wild);
          refresh(); getch();
          int next = pick_party_pokemon(pc_party, pc_active, false);
          if (next != -1) pc_active = next;
        }
        continue;
      }
      continue;
    }

    /* ---- BAG ---- */
    if (key == '2') {
      pokemon_t caught;
      int result = do_bag_menu(pc_party, pc_pots, pc_revs,
                               pc_balls, is_wild, enemy_pk, &caught);
      if (result == 3) {
        /* Caught! push_back may reallocate pc_party, invalidating the
         * pc_pk reference declared at the top of this loop iteration.
         * Save the species index first, then re-acquire pc_pk by index
         * after the push so draw_battle_screen gets a valid reference. */
        int saved_pc_active = pc_active;
        world.the_pc.party.push_back(caught);
        pokemon_t &pc_pk_safe = pc_party[saved_pc_active]; /* fresh ref */
        char buf[128];
        snprintf(buf, sizeof(buf), "You caught %s!",
                 g_pokemon[caught.species_idx].identifier.c_str());
        draw_battle_screen(enemy_pk, enemy_label, pc_pk_safe, buf, is_wild);
        refresh(); getch();
        battle_over = true;
      } else if (result == 2) {
        /* Ball thrown, failed — wild flees */
        draw_battle_screen(enemy_pk, enemy_label, pc_pk,
          "The Pokemon broke free and fled!", is_wild);
        refresh(); getch();
        battle_over = true;
      }
      /* result 0 or 1: continue loop */
      continue;
    }

    /* ---- POKEMON ---- */
    if (key == '3') {
      int next = pick_party_pokemon(pc_party, pc_active, false);
      if (next != -1) {
        pc_active = next;
        xp_participants.insert(pc_active);
        msg = "Go, " + g_pokemon[pc_party[pc_active].species_idx].identifier + "!";
        /* Switching costs the turn — enemy gets a free attack */
        pokemon_t &enemy_now = is_wild ? wild_pk : (*enemy_party)[*enemy_active_p];
        if (!enemy_now.is_fainted() && enemy_now.num_moves > 0) {
          int emv = enemy_now.move_idx[rand() % enemy_now.num_moves];
          if (move_hits(emv)) {
            int dmg = calc_battle_damage(enemy_now, emv, pc_party[pc_active]);
            pc_party[pc_active].current_hp =
              std::max(0, pc_party[pc_active].current_hp - dmg);
          }
        }
      }
      continue;
    }

    /* ---- RUN (wild only) ---- */
    if (key == '4' && is_wild) {
      if (rand() % 4 != 0) { /* 75% success rate */
        draw_battle_screen(enemy_pk, enemy_label, pc_pk,
          "Got away safely!", is_wild);
        refresh(); getch();
        battle_over = true;
      } else {
        msg = "Couldn't escape!";
      }
      continue;
    }
  } /* end battle loop */
}

// 1.08→1.09: Wild encounter — now uses full battle engine

static void wild_encounter(void)
{
  if (g_pokemon.empty()) return;

  int d = abs(world.cur_idx[dim_x] - WORLD_SIZE / 2) +
          abs(world.cur_idx[dim_y] - WORLD_SIZE / 2);
  pokemon_t wild = generate_random_pokemon_for_dist(d);

  core_battle(true, -1, wild);

  world.message[0] = '\0';
  render_map();
}

// 1.08: Starter selection — called once after ncurses init

static void choose_starter(void)
{
  if (g_pokemon.empty()) return;

  /* Generate 3 random level-1 candidates */
  pokemon_t choices[3];
  for (int i = 0; i < 3; i++)
    choices[i] = generate_pokemon(rand() % (int)g_pokemon.size(), 1);

  int sel = -1;
  while (sel == -1) {
    clear();
    attron(A_BOLD);
    mvprintw(0, 0, "Choose your starter Pokemon!  Press 1, 2, or 3:");
    attroff(A_BOLD);

    int row = 2;
    for (int i = 0; i < 3; i++) {
      attron(A_BOLD);
      mvprintw(row, 0, "  %d)", i + 1);
      attroff(A_BOLD);
      row = print_pokemon_info(choices[i], row, 5);
      row++;  /* blank line between choices */
    }

    refresh();
    int key = getch();
    if      (key == '1') sel = 0;
    else if (key == '2') sel = 1;
    else if (key == '3') sel = 2;
  }

  world.the_pc.party.push_back(choices[sel]);

  clear();
  attron(A_BOLD | COLOR_PAIR(CP_PC));
  mvprintw(0, 0, "You chose %s!  Press any key to start.",
           g_pokemon[choices[sel].species_idx].identifier.c_str());
  attroff(A_BOLD | COLOR_PAIR(CP_PC));
  refresh();
  getch();
  world.message[0] = '\0';
}

// NPC spawning — writes directly into world.cur_map
// 1.08: Each NPC also receives at least 1 Pokemon (up to 6).

static void spawn_npcs(int num_trainers)
{
  int i, x, y, found, attempts, dir_idx;
  npc_type_t type;

  static int d_x_local[] = { -1,  0,  1, -1,  1, -1,  0,  1 };
  static int d_y_local[] = { -1, -1, -1,  0,  0,  1,  1,  1 };

  /* Manhattan distance of the current map from center */
  int dist_from_center =
    abs(world.cur_idx[dim_x] - WORLD_SIZE / 2) +
    abs(world.cur_idx[dim_y] - WORLD_SIZE / 2);

  world.cur_map->num_npcs = num_trainers;
  world.cur_map->npcs     = new npc[num_trainers]();

  for (i = 0; i < num_trainers; i++) {
    if      (i == 0 && num_trainers >= 1) type = npc_hiker;
    else if (i == 1 && num_trainers >= 2) type = npc_rival;
    else                                  type = (npc_type_t)(rand() % num_npc_types);

    world.cur_map->npcs[i].type = type;

    found = 0;
    for (attempts = 0; attempts < 10000 && !found; attempts++) {
      x = rand() % (MAP_X - 2) + 1;
      y = rand() % (MAP_Y - 2) + 1;
      if (occupied[y][x])                                          continue;
      if (world.cur_map->ter[y][x] == ter_gate)                   continue;
      if (npc_terrain_cost(type, world.cur_map, x, y) == INT_MAX) continue;
      found = 1;
    }
    if (!found) {
      world.cur_map->num_npcs = i;
      break;
    }

    world.cur_map->npcs[i].pos[dim_x]    = x;
    world.cur_map->npcs[i].pos[dim_y]    = y;
    world.cur_map->npcs[i].defeated      = 0;
    world.cur_map->npcs[i].spawn_terrain = world.cur_map->ter[y][x];
    occupied[y][x] = 1;

    dir_idx = rand() % 8;
    world.cur_map->npcs[i].dx = d_x_local[dir_idx];
    world.cur_map->npcs[i].dy = d_y_local[dir_idx];

    /* --- 1.08: Give this NPC at least 1 Pokemon, 60% chance of more --- */
    if (!g_pokemon.empty()) {
      int num_poke = 1;
      while (num_poke < 6 && (rand() % 100) < 60) num_poke++;
      for (int j = 0; j < num_poke; j++)
        world.cur_map->npcs[i].party.push_back(
          generate_random_pokemon_for_dist(dist_from_center));
    }
  }
}

// 8-directional movement arrays

static int d_x[] = { -1,  0,  1, -1,  1, -1,  0,  1 };
static int d_y[] = { -1, -1, -1,  0,  0,  1,  1,  1 };
#define NUM_DIRS 8

// NPC movement — returns turn cost

static int move_npc(int idx)
{
  npc   *n  = &world.cur_map->npcs[idx];
  map   *m  = world.cur_map;
  int    ox = n->pos[dim_x];
  int    oy = n->pos[dim_y];
  int    nx, ny, cost, best, i, bi;

  switch (n->type) {

  case npc_hiker:
    if (n->defeated) return 10;
    best = world.hiker_dist[oy][ox];
    bi   = -1;
    for (i = 0; i < NUM_DIRS; i++) {
      nx = ox + d_x[i]; ny = oy + d_y[i];
      if (nx < 1 || nx >= MAP_X - 1 || ny < 1 || ny >= MAP_Y - 1) continue;
      if (m->ter[ny][nx] == ter_gate) continue;
      if (ny == world.the_pc.pos[dim_y] && nx == world.the_pc.pos[dim_x]) {
        do_battle(idx); return 10;
      }
      if (occupied[ny][nx]) continue;
      if (world.hiker_dist[ny][nx] < best) { best = world.hiker_dist[ny][nx]; bi = i; }
    }
    if (bi == -1) return 10;
    nx = ox + d_x[bi]; ny = oy + d_y[bi];
    cost = hiker_cost(m, nx, ny);
    occupied[oy][ox] = 0;
    n->pos[dim_x] = nx; n->pos[dim_y] = ny;
    occupied[ny][nx] = 1;
    return cost;

  case npc_rival:
    if (n->defeated) return 10;
    best = world.rival_dist[oy][ox];
    bi   = -1;
    for (i = 0; i < NUM_DIRS; i++) {
      nx = ox + d_x[i]; ny = oy + d_y[i];
      if (nx < 1 || nx >= MAP_X - 1 || ny < 1 || ny >= MAP_Y - 1) continue;
      if (m->ter[ny][nx] == ter_gate) continue;
      if (ny == world.the_pc.pos[dim_y] && nx == world.the_pc.pos[dim_x]) {
        do_battle(idx); return 10;
      }
      if (occupied[ny][nx]) continue;
      if (world.rival_dist[ny][nx] < best) { best = world.rival_dist[ny][nx]; bi = i; }
    }
    if (bi == -1) return 10;
    nx = ox + d_x[bi]; ny = oy + d_y[bi];
    cost = rival_cost(m, nx, ny);
    occupied[oy][ox] = 0;
    n->pos[dim_x] = nx; n->pos[dim_y] = ny;
    occupied[ny][nx] = 1;
    return cost;

  case npc_pacer:
    nx = ox + n->dx; ny = oy + n->dy;
    if (nx >= 1 && nx < MAP_X-1 && ny >= 1 && ny < MAP_Y-1 &&
        !occupied[ny][nx] && m->ter[ny][nx] != ter_gate &&
        other_cost(m, nx, ny) != INT_MAX) {
      cost = other_cost(m, nx, ny);
      occupied[oy][ox] = 0; n->pos[dim_x] = nx; n->pos[dim_y] = ny; occupied[ny][nx] = 1;
      return cost;
    }
    n->dx = -n->dx; n->dy = -n->dy;
    nx = ox + n->dx; ny = oy + n->dy;
    if (nx >= 1 && nx < MAP_X-1 && ny >= 1 && ny < MAP_Y-1 &&
        !occupied[ny][nx] && m->ter[ny][nx] != ter_gate &&
        other_cost(m, nx, ny) != INT_MAX) {
      cost = other_cost(m, nx, ny);
      occupied[oy][ox] = 0; n->pos[dim_x] = nx; n->pos[dim_y] = ny; occupied[ny][nx] = 1;
      return cost;
    }
    return 10;

  case npc_wanderer:
    nx = ox + n->dx; ny = oy + n->dy;
    if (nx >= 1 && nx < MAP_X-1 && ny >= 1 && ny < MAP_Y-1 &&
        !occupied[ny][nx] && m->ter[ny][nx] != ter_gate &&
        m->ter[ny][nx] == n->spawn_terrain) {
      cost = other_cost(m, nx, ny);
      if (cost != INT_MAX) {
        occupied[oy][ox] = 0; n->pos[dim_x] = nx; n->pos[dim_y] = ny; occupied[ny][nx] = 1;
        return cost;
      }
    }
    for (i = 0; i < 20; i++) {
      int di = rand() % NUM_DIRS;
      nx = ox + d_x[di]; ny = oy + d_y[di];
      if (nx >= 1 && nx < MAP_X-1 && ny >= 1 && ny < MAP_Y-1 &&
          !occupied[ny][nx] && m->ter[ny][nx] != ter_gate &&
          m->ter[ny][nx] == n->spawn_terrain &&
          other_cost(m, nx, ny) != INT_MAX) {
        n->dx = d_x[di]; n->dy = d_y[di];
        cost = other_cost(m, nx, ny);
        occupied[oy][ox] = 0; n->pos[dim_x] = nx; n->pos[dim_y] = ny; occupied[ny][nx] = 1;
        return cost;
      }
    }
    return 10;

  case npc_sentry:
    return 10;

  case npc_explorer:
    nx = ox + n->dx; ny = oy + n->dy;
    if (nx >= 1 && nx < MAP_X-1 && ny >= 1 && ny < MAP_Y-1 &&
        !occupied[ny][nx] && m->ter[ny][nx] != ter_gate &&
        other_cost(m, nx, ny) != INT_MAX) {
      cost = other_cost(m, nx, ny);
      occupied[oy][ox] = 0; n->pos[dim_x] = nx; n->pos[dim_y] = ny; occupied[ny][nx] = 1;
      return cost;
    }
    for (i = 0; i < 20; i++) {
      int di = rand() % NUM_DIRS;
      nx = ox + d_x[di]; ny = oy + d_y[di];
      if (nx >= 1 && nx < MAP_X-1 && ny >= 1 && ny < MAP_Y-1 &&
          !occupied[ny][nx] && m->ter[ny][nx] != ter_gate &&
          other_cost(m, nx, ny) != INT_MAX) {
        n->dx = d_x[di]; n->dy = d_y[di];
        cost = other_cost(m, nx, ny);
        occupied[oy][ox] = 0; n->pos[dim_x] = nx; n->pos[dim_y] = ny; occupied[ny][nx] = 1;
        return cost;
      }
    }
    return 10;

  default:
    return 10;
  }
}

// ncurses color initialisation

static void init_colors(void)
{
  start_color();
  use_default_colors();
  init_pair(CP_BOULDER,   COLOR_WHITE,   COLOR_BLACK);
  init_pair(CP_TREE,      COLOR_GREEN,   COLOR_BLACK);
  init_pair(CP_PATH,      COLOR_YELLOW,  COLOR_BLACK);
  init_pair(CP_MART,      COLOR_BLUE,    COLOR_BLACK);
  init_pair(CP_CENTER,    COLOR_RED,     COLOR_BLACK);
  init_pair(CP_GRASS,     COLOR_GREEN,   COLOR_BLACK);
  init_pair(CP_CLEARING,  COLOR_YELLOW,  COLOR_BLACK);
  init_pair(CP_WATER,     COLOR_CYAN,    COLOR_BLACK);
  init_pair(CP_PC,        COLOR_WHITE,   COLOR_BLACK);
  init_pair(CP_HIKER,     COLOR_RED,     COLOR_BLACK);
  init_pair(CP_RIVAL,     COLOR_MAGENTA, COLOR_BLACK);
  init_pair(CP_NPC_OTHER, COLOR_CYAN,    COLOR_BLACK);
  init_pair(CP_DEFEATED,  COLOR_WHITE,   COLOR_BLACK);
}

// render_map
// Screen layout:
//   Line  0      — message bar
//   Lines 1–21   — map
//   Line 22      — coordinates
//   Line 23      — status (future)

static void render_map(void)
{
  int x, y, i;
  char overlay[MAP_Y][MAP_X];
  int  ocolor[MAP_Y][MAP_X];
  int  obold [MAP_Y][MAP_X];

  memset(overlay, 0, sizeof(overlay));
  memset(ocolor,  0, sizeof(ocolor));
  memset(obold,   0, sizeof(obold));

  for (i = 0; i < world.cur_map->num_npcs; i++) {
    int ny = world.cur_map->npcs[i].pos[dim_y];
    int nx = world.cur_map->npcs[i].pos[dim_x];
    overlay[ny][nx] = npc_char[world.cur_map->npcs[i].type];
    if (world.cur_map->npcs[i].defeated) {
      ocolor[ny][nx] = CP_DEFEATED; obold[ny][nx] = 0;
    } else {
      switch (world.cur_map->npcs[i].type) {
      case npc_hiker: ocolor[ny][nx] = CP_HIKER;     obold[ny][nx] = 1; break;
      case npc_rival: ocolor[ny][nx] = CP_RIVAL;     obold[ny][nx] = 1; break;
      default:        ocolor[ny][nx] = CP_NPC_OTHER; obold[ny][nx] = 0; break;
      }
    }
  }

  overlay[world.the_pc.pos[dim_y]][world.the_pc.pos[dim_x]] = '@';
  ocolor [world.the_pc.pos[dim_y]][world.the_pc.pos[dim_x]] = CP_PC;
  obold  [world.the_pc.pos[dim_y]][world.the_pc.pos[dim_x]] = 1;

  move(0, 0); clrtoeol();
  if (world.message[0]) {
    attron(A_BOLD);
    mvprintw(0, 0, "%s", world.message);
    attroff(A_BOLD);
  }

  for (y = 0; y < MAP_Y; y++) {
    for (x = 0; x < MAP_X; x++) {
      int   pair;
      chtype ch;
      attr_t bold_attr = 0;

      if (overlay[y][x]) {
        ch        = (chtype)overlay[y][x];
        pair      = ocolor[y][x];
        bold_attr = obold[y][x] ? A_BOLD : 0;
      } else {
        bold_attr = 0;
        switch (world.cur_map->ter[y][x]) {
        case ter_boulder:
        case ter_mountain:  ch = '%'; pair = CP_BOULDER;  break;
        case ter_tree:
        case ter_forest:    ch = '^'; pair = CP_TREE;     bold_attr = A_BOLD; break;
        case ter_path:
        case ter_gate:      ch = '#'; pair = CP_PATH;     break;
        case ter_mart:      ch = 'M'; pair = CP_MART;     bold_attr = A_BOLD; break;
        case ter_center:    ch = 'C'; pair = CP_CENTER;   bold_attr = A_BOLD; break;
        case ter_grass:     ch = ':'; pair = CP_GRASS;    bold_attr = A_BOLD; break;
        case ter_clearing:  ch = '.'; pair = CP_CLEARING; break;
        case ter_water:     ch = '~'; pair = CP_WATER;    bold_attr = A_BOLD; break;
        default:            ch = '?'; pair = CP_BOULDER;  break;
        }
      }

      if (bold_attr) attron(bold_attr);
      attron(COLOR_PAIR(pair));
      mvaddch(y + 1, x, ch);
      attroff(COLOR_PAIR(pair));
      if (bold_attr) attroff(bold_attr);
    }
  }

  mvprintw(22, 0, "Map: (%d, %d)   ",
           world.cur_idx[dim_x] - (WORLD_SIZE / 2),
           world.cur_idx[dim_y] - (WORLD_SIZE / 2));
  mvprintw(23, 0, "PokeBucks: %-6d", world.the_pc.pokebucks);

  refresh();
}

// find_npc_at — return index of NPC at (x,y) or -1

static int find_npc_at(int x, int y)
{
  for (int i = 0; i < world.cur_map->num_npcs; i++)
    if (world.cur_map->npcs[i].pos[dim_x] == x &&
        world.cur_map->npcs[i].pos[dim_y] == y)
      return i;
  return -1;
}

// 1.09: do_battle — full trainer battle

static void do_battle(int npc_idx)
{
  pokemon_t dummy; /* not used for trainer battles */
  core_battle(false, npc_idx, dummy);

  if (world.cur_map->npcs[npc_idx].defeated) {
    snprintf(world.message, sizeof(world.message), "You won the battle!");
  } else {
    snprintf(world.message, sizeof(world.message),
             "You blacked out! Revive your Pokemon (press B) or visit a Pokemon Center.");
  }
  render_map();
}

// enter_building — Pokemon Center heals party; PokeMart restores supplies

static void enter_building(void)
{
  terrain_type_t t =
    world.cur_map->ter[world.the_pc.pos[dim_y]][world.the_pc.pos[dim_x]];
  int key;

  if (t != ter_mart && t != ter_center) {
    snprintf(world.message, sizeof(world.message), "There's no building here.");
    return;
  }

  clear();
  attron(A_BOLD | COLOR_PAIR(t == ter_mart ? CP_MART : CP_CENTER));
  mvprintw(1, 0, "Welcome to the %s!",
           t == ter_mart ? "Pokemart" : "Pokemon Center");
  attroff(A_BOLD | COLOR_PAIR(t == ter_mart ? CP_MART : CP_CENTER));

  if (t == ter_center) {
    /* Fully heal all PC's Pokemon */
    for (auto &pk : world.the_pc.party) {
      pk.current_hp = pk.stats[0];
      if (pk.current_hp <= 0) pk.current_hp = 1;
    }
    world.the_pc.active_pokemon = 0;
    mvprintw(3, 0, "All your Pokemon have been fully healed!");
    mvprintw(6, 0, "(Press < to exit)");
    refresh();
    while ((key = getch()) != '<')
      ;
  } else {
    /* 1.10: PokeMart — currency-based shop, 100 PokeBucks per item */
    while (1) {
      clear();
      attron(A_BOLD | COLOR_PAIR(CP_MART));
      mvprintw(1, 0, "Welcome to the Pokemart!");
      attroff(A_BOLD | COLOR_PAIR(CP_MART));
      mvprintw(3, 0, "PokeBucks: %d", world.the_pc.pokebucks);
      mvprintw(5, 2, "1) Potion   - 100 PokeBucks  (have: %d)",
               world.the_pc.num_potions);
      mvprintw(6, 2, "2) Revive   - 100 PokeBucks  (have: %d)",
               world.the_pc.num_revives);
      mvprintw(7, 2, "3) Pokeball - 100 PokeBucks  (have: %d)",
               world.the_pc.num_pokeballs);
      mvprintw(9, 2, "<) Exit");
      refresh();

      key = getch();
      if (key == '<') break;

      const int item_cost = 100;
      if (key == '1') {
        if (world.the_pc.pokebucks < item_cost) {
          mvprintw(11, 0, "Not enough PokeBucks!"); refresh(); getch();
        } else {
          world.the_pc.pokebucks -= item_cost;
          world.the_pc.num_potions++;
          mvprintw(11, 0, "Bought a Potion!  PokeBucks remaining: %d",
                   world.the_pc.pokebucks);
          refresh(); getch();
        }
      } else if (key == '2') {
        if (world.the_pc.pokebucks < item_cost) {
          mvprintw(11, 0, "Not enough PokeBucks!"); refresh(); getch();
        } else {
          world.the_pc.pokebucks -= item_cost;
          world.the_pc.num_revives++;
          mvprintw(11, 0, "Bought a Revive!  PokeBucks remaining: %d",
                   world.the_pc.pokebucks);
          refresh(); getch();
        }
      } else if (key == '3') {
        if (world.the_pc.pokebucks < item_cost) {
          mvprintw(11, 0, "Not enough PokeBucks!"); refresh(); getch();
        } else {
          world.the_pc.pokebucks -= item_cost;
          world.the_pc.num_pokeballs++;
          mvprintw(11, 0, "Bought a Pokeball!  PokeBucks remaining: %d",
                   world.the_pc.pokebucks);
          refresh(); getch();
        }
      }
    }
  }

  world.message[0] = '\0';
  render_map();
}

// show_trainer_list — scrollable list, positions relative to PC

static void show_trainer_list(void)
{
  int top = 0, key;
  int max_rows = LINES - 2;
  int pcx = world.the_pc.pos[dim_x];
  int pcy = world.the_pc.pos[dim_y];

  while (1) {
    int i, row;
    clear();
    attron(A_BOLD);
    mvprintw(0, 0, "Trainers on map (UP/DOWN to scroll, ESC to return):");
    attroff(A_BOLD);

    for (row = 1, i = top;
         row < max_rows && i < world.cur_map->num_npcs;
         row++, i++) {
      npc   *n    = &world.cur_map->npcs[i];
      int    ddx  = n->pos[dim_x] - pcx;
      int    ddy  = n->pos[dim_y] - pcy;
      char   dir_ns[32] = "", dir_ew[32] = "", rel[96];

      if      (ddy < 0) snprintf(dir_ns, sizeof(dir_ns), "%d north", -ddy);
      else if (ddy > 0) snprintf(dir_ns, sizeof(dir_ns), "%d south",  ddy);
      if      (ddx < 0) snprintf(dir_ew, sizeof(dir_ew), "%d west",  -ddx);
      else if (ddx > 0) snprintf(dir_ew, sizeof(dir_ew), "%d east",   ddx);

      if      (ddx == 0 && ddy == 0) snprintf(rel, sizeof(rel), "same cell");
      else if (ddx == 0)             snprintf(rel, sizeof(rel), "%s", dir_ns);
      else if (ddy == 0)             snprintf(rel, sizeof(rel), "%s", dir_ew);
      else    snprintf(rel, sizeof(rel), "%s and %s", dir_ns, dir_ew);

      int pair = n->defeated           ? CP_DEFEATED  :
                 (n->type == npc_hiker ? CP_HIKER      :
                  n->type == npc_rival ? CP_RIVAL      : CP_NPC_OTHER);
      attron(COLOR_PAIR(pair));
      mvprintw(row, 0, "%c%s, %s  [%d pkmn]",
               npc_char[n->type],
               n->defeated ? " (defeated)" : "",
               rel,
               (int)n->party.size());
      attroff(COLOR_PAIR(pair));
    }

    if (world.cur_map->num_npcs == 0)
      mvprintw(1, 0, "(no trainers on this map)");

    refresh();
    key = getch();
    if      (key == 27)                                               break;
    else if (key == KEY_UP   && top > 0)                              top--;
    else if (key == KEY_DOWN &&
             top + max_rows < world.cur_map->num_npcs)               top++;
  }

  render_map();
}

// 1.09: do_bag_outside — use potions/revives on party outside of battle

static void do_bag_outside(void)
{
  std::vector<pokemon_t> &party = world.the_pc.party;
  int  &pots  = world.the_pc.num_potions;
  int  &revs  = world.the_pc.num_revives;

  while (1) {
    clear();
    attron(A_BOLD);
    mvprintw(0, 0, "BAG  (outside battle)");
    attroff(A_BOLD);
    mvprintw(2, 2, "1) Potion  x%d  (+20 HP, not above max)", pots);
    mvprintw(3, 2, "2) Revive  x%d  (revive fainted, restore 50%% HP)", revs);
    mvprintw(4, 2, "3) View party");
    mvprintw(6, 2, "0) Back");
    mvprintw(8, 2, "Pokeballs: %d  (only usable in battle)",
             world.the_pc.num_pokeballs);
    refresh();

    int key = getch();
    if (key == '0') break;

    if (key == '3') {
      /* Party view */
      clear();
      attron(A_BOLD);
      mvprintw(0, 0, "Your Party:");
      attroff(A_BOLD);
      int row = 2;
      for (int i = 0; i < (int)party.size() && row < LINES - 2; i++) {
        attron(A_BOLD);
        mvprintw(row, 0, "  %d)", i + 1);
        attroff(A_BOLD);
        row = print_pokemon_info(party[i], row, 5);
        row++;
      }
      mvprintw(LINES - 1, 0, "Press any key to return.");
      refresh(); getch();
      continue;
    }

    if (key == '1') {
      if (pots <= 0) {
        mvprintw(LINES-1, 0, "No potions!"); refresh(); getch(); continue;
      }
      int t = pick_party_pokemon(party, -1, false, "Use the potion on which Pokemon?");
      if (t == -1) continue;
      pokemon_t &pk = party[t];
      if (pk.is_fainted()) {
        mvprintw(LINES-1, 0, "Use revive for fainted Pokemon!"); refresh(); getch(); continue;
      }
      if (pk.current_hp >= pk.stats[0]) {
        mvprintw(LINES-1, 0, "HP is already full!"); refresh(); getch(); continue;
      }
      pk.current_hp = std::min(pk.current_hp + 20, pk.stats[0]);
      pots--;
      snprintf(world.message, sizeof(world.message),
               "Used Potion on %s.",
               g_pokemon[pk.species_idx].identifier.c_str());
      continue;
    }

    if (key == '2') {
      if (revs <= 0) {
        mvprintw(LINES-1, 0, "No revives!"); refresh(); getch(); continue;
      }
      int t = pick_party_pokemon(party, -1, true);
      if (t == -1) continue;
      pokemon_t &pk = party[t];
      pk.current_hp = std::max(1, pk.stats[0] / 2);
      revs--;
      snprintf(world.message, sizeof(world.message),
               "Revived %s.",
               g_pokemon[pk.species_idx].identifier.c_str());
      continue;
    }
  }
  render_map();
}

// move_pc forward declaration

static int move_pc(int dx, int dy, int32_t cur_time);

// enter_map

static void enter_map(int32_t pc_time)
{
  map *m = world.cur_map;

  dijkstra_trainer(m, world.the_pc.pos, world.hiker_dist, hiker_cost);
  dijkstra_trainer(m, world.the_pc.pos, world.rival_dist, rival_cost);
  build_occupied();

  if (m->npcs == nullptr) {
    spawn_npcs(world.num_trainers);
    for (int i = 0; i < m->num_npcs; i++) {
      char_queue_entry_t *ne = (char_queue_entry_t *) malloc(sizeof(*ne));
      ne->time    = pc_time;
      ne->is_pc   = 0;
      ne->npc_idx = i;
      heap_insert(&m->char_q, ne);
    }
  }

  char_queue_entry_t *ne = (char_queue_entry_t *) malloc(sizeof(*ne));
  ne->time    = pc_time;
  ne->is_pc   = 1;
  ne->npc_idx = -1;
  heap_insert(&m->char_q, ne);
}

// do_map_transition

static void do_map_transition(int dx_dir, int dy_dir, int32_t pc_time)
{
  int new_ix = world.cur_idx[dim_x] + dx_dir;
  int new_iy = world.cur_idx[dim_y] + dy_dir;

  if (new_ix < 0 || new_ix >= WORLD_SIZE ||
      new_iy < 0 || new_iy >= WORLD_SIZE) {
    snprintf(world.message, sizeof(world.message), "You can't leave the world!");
    return;
  }

  world.cur_idx[dim_x] = new_ix;
  world.cur_idx[dim_y] = new_iy;
  new_map();

  map *m = world.cur_map;

  if        (dx_dir == -1) {
    world.the_pc.pos[dim_x] = MAP_X - 2;
    world.the_pc.pos[dim_y] = m->e;
  } else if (dx_dir ==  1) {
    world.the_pc.pos[dim_x] = 1;
    world.the_pc.pos[dim_y] = m->w;
  } else if (dy_dir == -1) {
    world.the_pc.pos[dim_x] = m->s;
    world.the_pc.pos[dim_y] = MAP_Y - 2;
  } else {
    world.the_pc.pos[dim_x] = m->n;
    world.the_pc.pos[dim_y] = 1;
  }

  enter_map(pc_time);

  snprintf(world.message, sizeof(world.message),
           "Entered map (%d, %d)",
           world.cur_idx[dim_x] - WORLD_SIZE / 2,
           world.cur_idx[dim_y] - WORLD_SIZE / 2);
}

// do_fly

static int do_fly(int32_t pc_time)
{
  char buf[64];
  int  tx, ty;

  move(0, 0); clrtoeol();
  mvprintw(0, 0, "Fly to x y: ");
  echo(); curs_set(1);
  getnstr(buf, (int)sizeof(buf) - 1);
  noecho(); curs_set(0);

  if (sscanf(buf, "%d %d", &tx, &ty) != 2) {
    snprintf(world.message, sizeof(world.message),
             "Invalid coordinates - enter two integers.");
    return 0;
  }

  int pix = tx + WORLD_SIZE / 2;
  int piy = ty + WORLD_SIZE / 2;

  if (pix < 0 || pix >= WORLD_SIZE || piy < 0 || piy >= WORLD_SIZE) {
    snprintf(world.message, sizeof(world.message),
             "Coordinates out of world bounds.");
    return 0;
  }

  world.cur_idx[dim_x] = pix;
  world.cur_idx[dim_y] = piy;
  new_map();
  place_pc(world.cur_map);
  enter_map(pc_time);

  snprintf(world.message, sizeof(world.message), "Flew to map (%d, %d)", tx, ty);
  return 1;
}

// move_pc — attempt to move PC by (dx,dy)
// 1.08: triggers wild_encounter when landing on tall grass (10% chance)

static int move_pc(int dx, int dy, int32_t cur_time)
{
  int nx = world.the_pc.pos[dim_x] + dx;
  int ny = world.the_pc.pos[dim_y] + dy;
  map *m = world.cur_map;
  int cost, npc_idx;

  if (nx < 0 || nx >= MAP_X || ny < 0 || ny >= MAP_Y) {
    snprintf(world.message, sizeof(world.message), "You can't go that way.");
    return 0;
  }

  if (m->ter[ny][nx] == ter_gate) {
    do_map_transition(dx, dy, cur_time + 10);
    return INT_MIN;
  }

  cost = pc_cost(m, nx, ny);
  if (cost == INT_MAX) {
    snprintf(world.message, sizeof(world.message), "Something's in the way!");
    return 0;
  }

  npc_idx = find_npc_at(nx, ny);
  if (npc_idx != -1) {
    if (world.cur_map->npcs[npc_idx].defeated) {
      snprintf(world.message, sizeof(world.message),
               "That trainer won't battle again.");
      return 0;
    }
    do_battle(npc_idx);
    return 10;
  }

  occupied[world.the_pc.pos[dim_y]][world.the_pc.pos[dim_x]] = 0;
  world.the_pc.pos[dim_x] = nx;
  world.the_pc.pos[dim_y] = ny;
  occupied[ny][nx] = 1;

  world.message[0] = '\0';

  /* 1.08: 10% wild encounter chance when stepping into tall grass */
  if (m->ter[ny][nx] == ter_grass && !g_pokemon.empty() && (rand() % 10 == 0))
    wild_encounter();

  return cost;
}

// new_map

static int new_map(void)
{
  int d, p;
  int e, w, n, s;

  if (world.world[world.cur_idx[dim_y]][world.cur_idx[dim_x]]) {
    world.cur_map = world.world[world.cur_idx[dim_y]][world.cur_idx[dim_x]];
    return 0;
  }

  world.cur_map =
    world.world[world.cur_idx[dim_y]][world.cur_idx[dim_x]] = new map();

  smooth_height(world.cur_map);

  if (!world.cur_idx[dim_y])
    n = -1;
  else if (world.world[world.cur_idx[dim_y] - 1][world.cur_idx[dim_x]])
    n = world.world[world.cur_idx[dim_y] - 1][world.cur_idx[dim_x]]->s;
  else
    n = 1 + rand() % (MAP_X - 2);

  if (world.cur_idx[dim_y] == WORLD_SIZE - 1)
    s = -1;
  else if (world.world[world.cur_idx[dim_y] + 1][world.cur_idx[dim_x]])
    s = world.world[world.cur_idx[dim_y] + 1][world.cur_idx[dim_x]]->n;
  else
    s = 1 + rand() % (MAP_X - 2);

  if (!world.cur_idx[dim_x])
    w = -1;
  else if (world.world[world.cur_idx[dim_y]][world.cur_idx[dim_x] - 1])
    w = world.world[world.cur_idx[dim_y]][world.cur_idx[dim_x] - 1]->e;
  else
    w = 1 + rand() % (MAP_Y - 2);

  if (world.cur_idx[dim_x] == WORLD_SIZE - 1)
    e = -1;
  else if (world.world[world.cur_idx[dim_y]][world.cur_idx[dim_x] + 1])
    e = world.world[world.cur_idx[dim_y]][world.cur_idx[dim_x] + 1]->w;
  else
    e = 1 + rand() % (MAP_Y - 2);

  map_terrain(world.cur_map, n, s, e, w);
  place_boulders(world.cur_map);
  place_trees(world.cur_map);
  build_paths(world.cur_map);

  d = (abs(world.cur_idx[dim_x] - (WORLD_SIZE / 2)) +
       abs(world.cur_idx[dim_y] - (WORLD_SIZE / 2)));
  p = d > 200 ? 5 : (50 - ((45 * d) / 200));
  if ((rand() % 100) < p || !d) place_pokemart(world.cur_map);
  if ((rand() % 100) < p || !d) place_center(world.cur_map);

  return 0;
}

// World management

static void init_world(void)
{
  world.cur_idx[dim_x] = world.cur_idx[dim_y] = WORLD_SIZE / 2;
  new_map();
  place_pc(world.cur_map);
  enter_map(0);
}

static void delete_world(void)
{
  for (int y = 0; y < WORLD_SIZE; y++)
    for (int x = 0; x < WORLD_SIZE; x++)
      if (world.world[y][x]) {
        delete world.world[y][x];
        world.world[y][x] = nullptr;
      }
}

// main

int main(int argc, char *argv[])
{
  struct timeval tv;
  uint32_t seed;
  int quit_game = 0;
  int i;

  /* Parse arguments */
  for (i = 1; i < argc; i++) {
    if (!strcmp(argv[i], "--numtrainers") && i + 1 < argc) {
      world.num_trainers = atoi(argv[++i]);
      if (world.num_trainers < 0) {
        fprintf(stderr, "numtrainers must be non-negative.\n");
        return -1;
      }
    } else if (!strcmp(argv[i], "pokemon")         ||
               !strcmp(argv[i], "moves")           ||
               !strcmp(argv[i], "pokemon_moves")   ||
               !strcmp(argv[i], "pokemon_species") ||
               !strcmp(argv[i], "experience")      ||
               !strcmp(argv[i], "type_names")      ||
               !strcmp(argv[i], "pokemon_stats")   ||
               !strcmp(argv[i], "stats")           ||
               !strcmp(argv[i], "pokemon_types")) {
      /* 1.07: parse and print the requested CSV file, then exit */
      std::string csv_dir = find_database_path();
      if (csv_dir.empty()) {
        fprintf(stderr, "Database not found under /share/cs327 or ~/.poke327/\n");
        return -1;
      }
      if      (!strcmp(argv[i], "pokemon"))
        print_pokemon(parse_pokemon(csv_dir));
      else if (!strcmp(argv[i], "moves"))
        print_moves(parse_moves(csv_dir));
      else if (!strcmp(argv[i], "pokemon_moves"))
        print_pokemon_moves(parse_pokemon_moves(csv_dir));
      else if (!strcmp(argv[i], "pokemon_species"))
        print_pokemon_species(parse_pokemon_species(csv_dir));
      else if (!strcmp(argv[i], "experience"))
        print_experience(parse_experience(csv_dir));
      else if (!strcmp(argv[i], "type_names"))
        print_type_names(parse_type_names(csv_dir));
      else if (!strcmp(argv[i], "pokemon_stats"))
        print_pokemon_stats(parse_pokemon_stats(csv_dir));
      else if (!strcmp(argv[i], "stats"))
        print_stats(parse_stats(csv_dir));
      else if (!strcmp(argv[i], "pokemon_types"))
        print_pokemon_types(parse_pokemon_types(csv_dir));
      return 0;
    } else {
      errno = 0;
      seed  = (uint32_t)strtol(argv[i], nullptr, 10);
      if (!isdigit(argv[i][0]) || errno) {
        fprintf(stderr, "Usage: %s [seed] [--numtrainers N]\n", argv[0]);
        return -1;
      }
      goto seed_set;
    }
  }
  gettimeofday(&tv, nullptr);
  seed = (uint32_t)((tv.tv_usec ^ (tv.tv_sec << 20)) & 0xffffffff);
seed_set:
  fprintf(stderr, "Using seed: %u\n", seed);
  srand(seed);

  /* 1.08: Load Pokemon database before world generation */
  load_database();
  build_indexes();

  /* Build world, place PC, run dijkstra, spawn NPCs */
  init_world();

  /* Initialise ncurses */
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);

  if (has_colors()) init_colors();

  world.message[0] = '\0';

  /* 1.08: PC starter selection (requires ncurses + colors) */
  choose_starter();

  /* Main game loop */
  while (!quit_game) {
    char_queue_entry_t *e =
      (char_queue_entry_t *) heap_remove_min(&world.cur_map->char_q);
    if (!e) break;

    if (e->is_pc) {
      /* PC turn */
      int32_t e_time  = e->time;
      int     before_x = world.the_pc.pos[dim_x];
      int     before_y = world.the_pc.pos[dim_y];
      int     cost = 0;

      render_map();

      while (cost == 0 && !quit_game) {
        int key = getch();
        switch (key) {
        case '7': case 'y': cost = move_pc(-1, -1, e_time); break;
        case '8': case 'k': cost = move_pc( 0, -1, e_time); break;
        case '9': case 'u': cost = move_pc( 1, -1, e_time); break;
        case '6': case 'l': cost = move_pc( 1,  0, e_time); break;
        case '3': case 'n': cost = move_pc( 1,  1, e_time); break;
        case '2': case 'j': cost = move_pc( 0,  1, e_time); break;
        case '1': case 'b': cost = move_pc(-1,  1, e_time); break;
        case '4': case 'h': cost = move_pc(-1,  0, e_time); break;
        case '5': case ' ': case '.':
          world.message[0] = '\0'; cost = 10; break;
        case '>':
          enter_building();
          cost = (world.cur_map->ter[world.the_pc.pos[dim_y]]
                                    [world.the_pc.pos[dim_x]] == ter_mart ||
                  world.cur_map->ter[world.the_pc.pos[dim_y]]
                                    [world.the_pc.pos[dim_x]] == ter_center)
                 ? 10 : 0;
          break;
        case 'f':
          if (do_fly(e_time + 10)) cost = INT_MIN;
          else                      cost = 0;
          break;
        case 't':
          show_trainer_list(); cost = 0; break;
        case 'B':
          do_bag_outside(); cost = 0; break;
        case 'Q':
          quit_game = 1; cost = 10; break;
        default:
          snprintf(world.message, sizeof(world.message),
                   "Unknown command.  Use numpad/vi keys, f=fly, t=trainers, Q=quit.");
          render_map();
          cost = 0;
          break;
        }
      }

      free(e);

      if (cost == INT_MIN) { render_map(); continue; }
      if (quit_game) break;

      if (world.the_pc.pos[dim_x] != before_x ||
          world.the_pc.pos[dim_y] != before_y) {
        dijkstra_trainer(world.cur_map, world.the_pc.pos,
                         world.hiker_dist, hiker_cost);
        dijkstra_trainer(world.cur_map, world.the_pc.pos,
                         world.rival_dist, rival_cost);
      }

      char_queue_entry_t *ne = (char_queue_entry_t *) malloc(sizeof(*ne));
      ne->time    = e_time + cost;
      ne->is_pc   = 1;
      ne->npc_idx = -1;
      heap_insert(&world.cur_map->char_q, ne);

    } else {
      /* NPC turn */
      int32_t e_time = e->time;
      int     cost   = move_npc(e->npc_idx);
      int     idx    = e->npc_idx;
      free(e);

      char_queue_entry_t *ne = (char_queue_entry_t *) malloc(sizeof(*ne));
      ne->time    = e_time + cost;
      ne->is_pc   = 0;
      ne->npc_idx = idx;
      heap_insert(&world.cur_map->char_q, ne);
    }
  }

  endwin();
  delete_world();
  return 0;
}