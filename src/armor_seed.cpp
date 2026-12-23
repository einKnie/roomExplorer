/******************************************************************************
 *   _____
 *  |  __ \
 *  | |__) |___   ___  _ __ ___
 *  |  _  // _ \ / _ \| '_ ` _ \
 *  | | \ \ (_) | (_) | | | | | |
 *  |_|__\_\___/ \___/|_| |_| |_|
 *  |  ____|          | |
 *  | |__  __  ___ __ | | ___  _ __ ___ _ __
 *  |  __| \ \/ / '_ \| |/ _ \| '__/ _ \ '__|
 *  | |____ >  <| |_) | | (_) | | |  __/ |
 *  |______/_/\_\ .__/|_|\___/|_|  \___|_|
 *              | | <einKnie@gmx.at>
 *              |_| v0.1
 *****************************************************************************/
#ifndef _ARMOR_SEED_C_
#define _ARMOR_SEED_C_

#include "item.h"

// this file only contains data for armor

#ifdef DEBUG
# define ARMOR_DEBUG
#endif

#ifdef ARMOR_DEBUG

  static const int CMaxRand           = 100;
  static const int CModLikelyhoodBase = 100;
  static const int CModLikelyhoodInc  = 5;
  static const int CMaxMods           = 10;

#else

  static const int CMaxRand           = 100;
  static const int CModLikelyhoodBase = 80;
  static const int CModLikelyhoodInc  = 30;
  static const int CMaxMods           = 3;

#endif

static const int CDefaultHealth       = 100;
static const int CDefaultMood         = 0;

static const int CMaxMoodThresh       = 40;
static const int CMinMoodThresh       = -35;

typedef struct modifier {
  const char name[MAX_ITEM_NAME];
  const int  defense_mod;
  const int  mood_mod;
} modifier_t;

typedef struct armorClass {
  const char name[MAX_ITEM_NAME];
  const int  defense;
  const int  mood;
  const bool plural;
} armorclass_t;

const modifier_t modifiers[] = {
  {"striped",             1,   2  },
  {"glowing",             5,   -1 },
  {"bright green",        -1,  -5  },
  {"shabby",              -3,  -5  },
  {"Connie's",            0,   -50 },
  {"rotten",              -3,  -5  },
  {"shiny",               2,   5  },
  {"paprika-drenched",    5,   5  },
  {"extra thin",          -5,  0  },
  {"boring",              0,   0  },
  {"glove-branded",      2,   -10 },
  {"desert-rated ",      3,   2  },
  {"light",              -4,  1 },
  {"heavy",              4,   -1 },
  {"irregularly shaped", 1,   0  },
  {"actively burning",   -5,  -15 },
  {"wet",                -5,  -5  },
  {"padded",             10,  5  },
  {"smelly",             0,   -5  }
};

// materials modifier; try to symbolize spawnchance by amount of entries
const modifier_t materials[] {
   {"rat-fur",                1,    0  },
   {"rat-fur",                1,    0  },
   {"rat-fur",                1,    0  },
   {"rat-fur",                1,    0  },
   {"rat-fur",                1,    0  },
   {"fur(?)",                 2,    -2  },
   {"fur(?)",                 2,    -2  },
   {"fur(?)",                 2,    -2  },
   {"fur(?)",                 2,    -2  },
   {"fur(?)",                 2,    -2  },
   {"flannel",                2,    0  },
   {"flannel",                2,    0  },
   {"flannel",                2,    0  },
   {"flannel",                2,    0  },
   {"hemp",                   2,    0  },
   {"hemp",                   2,    0  },
   {"hemp",                   2,    0  },
   {"hemp",                   2,    0  },
   {"cashmere",               1,    10  },
   {"cashmere",               1,    10  },
   {"cashmere",               1,    10  },
   {"nylon",                  1,    2  },
   {"nylon",                  1,    2  },
   {"nylon",                  1,    2  },
   {"magic thread",           10,   20  },
   {"flimsily held-together pot lids", 7,    -3  },
   {"flimsily held-together pot lids", 7,    -3  },
   {"flimsily held-together pot lids", 7,    -3  },
   {"flimsily held-together pot lids", 7,    -3  },
   {"chain-mail",               10,    0  },
   {"chain-mail",               10,    0  }
};

const armorclass_t armorclasses[] = {
  {"poncho",           2,  CDefaultMood, false},
  {"raincoat",            7, CDefaultMood, false},
  {"west",            2,  CDefaultMood, false},
  {"disco blouse",            7,  CDefaultMood, false},
  {"bottom half of a horse costume", 4, CDefaultMood, false},
  {"button-up posershirt",       8,  CDefaultMood, false},
  {"t-shirt",   5,  CDefaultMood, false},
  {"baker's uniform",         8,  CDefaultMood, false},
  {"top half of a horse costume", 5,  CDefaultMood, false},
  {"masterhaxxor hoodie",    6,  CDefaultMood, false},
  {"tube top",               1,  CDefaultMood, false},
  {"pajamas",           4,  CDefaultMood, true},
  {"rash-guard",1,  CDefaultMood, false},
  {"janitor disguise",       6,  CDefaultMood, false},
  {"safety jacket",   15, CDefaultMood, false}
};

static int modSize() {
  return (sizeof(modifiers) / sizeof(modifier_t)) - 1;
}

static int matSize() {
  return (sizeof(materials) / sizeof(modifier_t)) - 1;
}

static int classSize() {
  return (sizeof(armorclasses) / sizeof(armorclass_t)) - 1;
}

#endif
