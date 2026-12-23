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
#ifndef _ARMOR_H_
#define _ARMOR_H_

#include "item.h"

class Armor : public Item {
private:

static const int CGoldPerDefense = 10;

int m_maxDef; ///< defense provided at max health

int def();
void logStats();
void calcValue();

public:
  Armor(Logger *log);
  ~Armor();

  void repair(int mod);
  void improve(int mod);
  int damage(int mod);

  int Defense();

  int use();
  char* represent();
};

#endif // _ARMOR_H_
