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
 *              |_| v0.2
 *****************************************************************************/
#ifndef _STACKABLE_H_
#define _STACKABLE_H_

#include "roomExplorer.h"
#include "being.h"

#define MAX_STACKABLE_NAME 50
#define MAX_STACKABLE_REPR 60

class Stackable {

public:
  typedef enum {
    ENone = 0,
    EHealthSmall,
    EHealthLarge,
    EArmorRepair,
    EArmorImprove,
    EStackableMax
  } stackableType_e;

  Stackable(Logger *log, const char* name);
  virtual ~Stackable();

  int add();
  int add(int cnt);
  int sub();
  int set(int cnt);

  int getCnt();
  char* getName();
  stackableType_e getType();
  int getMod();

  // initial idea: have impl define use action (i.e. food->use shall replenish health)
  // BUT: how can this be implemented? stackable class should not have access to player.
  // thus, player class would have to know impl in order to use it correctly
  // update 2026: tbh, if we have Being as the owner, we can just call the respective functions...
  virtual void use() = 0;

  virtual char* represent() = 0;

  friend bool operator== (const Stackable &lhs, const Stackable &rhs);

protected:
  Logger *m_log;
  int     m_cnt;
  stackableType_e m_type;
  char    m_name[MAX_STACKABLE_NAME];
  char    m_repr[MAX_STACKABLE_REPR];
  Being  *m_owner;
  int     m_mod;
};

#endif // _STACKABLE_H_
